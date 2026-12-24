#include "Chat.h"
#include "ChatCommand.h"
#include "DB2Stores.h"
#include "GameObjectAI.h"
#include "Group.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerChoice.h"
#include "RBAC.h"
#include "ScriptMgr.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include "delve_mode.h"
#include <unordered_map>
#include <unordered_set>

using namespace Trinity::ChatCommands;

// Parhelion Plaza delve instance bridges (instance_parhelion_plaza.cpp)
void ParhelionDelve_SetTier(Map* map, uint32 tier);
bool ParhelionDelve_IsActive(Map* map);
int32 ParhelionDelve_ConsumeRevive(Map* map);
void ParhelionDelve_OnRestorationStoneActivated(Map* map);
bool ParhelionDelve_OnBeaconOfHope(Map* map);
namespace
{
    constexpr int32 DelveVariantChoiceId = 86849;
}

namespace DelveRes
{
    constexpr uint32 SoulstoneStoredSoulSpell = 95750;
    constexpr uint32 DeterminationSpell = 950001;
    constexpr uint32 CrimsonBlessingSpell = 1272710;
    constexpr uint8 UnlimitedLives = UINT8_MAX;

    struct InstanceState
    {
        uint32 Tier = 1;
        uint8 Lives = UnlimitedLives;
        bool FinalBossPhase = false;
        Position Checkpoint;
        bool HasCheckpoint = false;
        std::unordered_set<ObjectGuid> UsedCheckpoints;
    };

    class Manager
    {
    public:
        static Manager* Instance()
        {
            static Manager manager;
            return &manager;
        }

        void StartDelve(Map* map, uint32 tier, Player* leader, bool hasCrimsonBlessing = false)
        {
            if (!map || _instances.find(GetKey(map)) != _instances.end())
                return;

            InstanceState& state = _instances[GetKey(map)];
            state.Tier = tier;
            state.Lives = GetBaseLivesForTier(tier);
            state.FinalBossPhase = false;

            if (hasCrimsonBlessing && state.Lives != UnlimitedLives && state.Lives > 0 && CrimsonBlessingSpell)
                ++state.Lives;

            if (leader)
                NotifyLives(leader, state.Lives);
        }

        void EndDelve(Map* map)
        {
            if (map)
                _instances.erase(GetKey(map));
        }

        void SetFinalBossPhase(Map* map, bool active)
        {
            if (!map)
                return;

            if (InstanceState* state = FindState(map))
                state->FinalBossPhase = active;
        }

        void SetLives(Map* map, int32 lives)
        {
            InstanceState* state = FindState(map);
            if (!state)
                return;

            if (lives < 0)
                state->Lives = UnlimitedLives;
            else if (lives > 254)
                state->Lives = 254;
            else
                state->Lives = uint8(lives);
        }

        uint8 GetLives(Player const* player) const
        {
            if (!player)
                return UnlimitedLives;

            std::unordered_map<uint64, InstanceState>::const_iterator itr = _instances.find(GetKey(player->GetMap()));
            return itr != _instances.end() ? itr->second.Lives : UnlimitedLives;
        }

        bool ConsumeLife(Player* player)
        {
            InstanceState* state = FindState(player ? player->GetMap() : nullptr);
            if (!state || state->Lives == UnlimitedLives || state->Lives == 0)
                return false;

            --state->Lives;
            NotifyLives(player, state->Lives);
            return true;
        }

        bool CanOpenBountifulCoffer(Player const* player) const
        {
            return GetLives(player) > 0;
        }

        bool CanAwardGildedStash(Player const* player, uint32 tier) const
        {
            return tier >= 11 && GetLives(player) > 0;
        }

        bool ShouldBlockResurrect(Player const* player) const
        {
            if (!player || !IsInDelve(player))
                return false;

            std::unordered_map<uint64, InstanceState>::const_iterator itr = _instances.find(GetKey(player->GetMap()));
            return itr != _instances.end() && itr->second.Lives == 0;
        }

        void OnJustDied(Player* player)
        {
            if (!player || !IsInDelve(player))
                return;

            InstanceState* state = FindState(player->GetMap());
            if (!state)
                return;

            if (sSpellMgr->GetSpellInfo(SoulstoneStoredSoulSpell, DIFFICULTY_NONE) && player->HasAura(SoulstoneStoredSoulSpell))
                _soulstoneArmed[player->GetGUID()] = true;

            if (state->FinalBossPhase)
                ApplyDetermination(player->GetMap());
        }

        void OnResurrect(Player* player)
        {
            if (!player || !IsInDelve(player))
                return;

            if (PopSoulstone(player->GetGUID()))
            {
                ConsumeLife(player);
                player->GetSession()->SendNotification("Soulstone: использована жизнь дельвы");
            }

            if (InstanceState* state = FindState(player->GetMap()))
                if (state->HasCheckpoint)
                    player->NearTeleportTo(state->Checkpoint.GetPositionX(), state->Checkpoint.GetPositionY(),
                        state->Checkpoint.GetPositionZ(), state->Checkpoint.GetOrientation());
        }

        bool SetCheckpoint(Player* player, Position const& pos)
        {
            if (!player)
                return false;

            InstanceState* state = FindState(player->GetMap());
            if (!state)
                return false;

            state->Checkpoint = pos;
            state->HasCheckpoint = true;
            return true;
        }

        bool OnCheckpointReached(Player* player, ObjectGuid checkpointGuid)
        {
            InstanceState* state = FindState(player ? player->GetMap() : nullptr);
            if (!state || !player || state->Lives == UnlimitedLives)
                return false;

            if (!state->UsedCheckpoints.insert(checkpointGuid).second)
                return false;

            ++state->Lives;
            NotifyLives(player, state->Lives);
            return true;
        }

    private:
        static uint64 GetKey(Map const* map)
        {
            return (uint64(map->GetId()) << 32) | map->GetInstanceId();
        }

        InstanceState* FindState(Map* map)
        {
            if (!map)
                return nullptr;

            std::unordered_map<uint64, InstanceState>::iterator itr = _instances.find(GetKey(map));
            return itr != _instances.end() ? &itr->second : nullptr;
        }

        static uint8 GetBaseLivesForTier(uint32 tier)
        {
            if (tier >= 10)
                return 3;
            if (tier == 9)
                return 4;
            if (tier >= 4)
                return 5;
            return UnlimitedLives;
        }

        static bool IsInDelve(Player const* player)
        {
            if (!player)
                return false;

            if (MapEntry const* entry = sMapStore.LookupEntry(player->GetMapId()))
                return entry->GetFlags3().HasFlag(MapFlags3::IsDelve);

            return false;
        }

        void ApplyDetermination(Map* map)
        {
            if (!map || !sSpellMgr->GetSpellInfo(DeterminationSpell, DIFFICULTY_NONE))
                return;

            for (MapReference const& ref : map->GetPlayers())
            {
                if (Player* player = ref.GetSource())
                    player->CastSpell(player, DeterminationSpell, true);
            }
        }

        bool PopSoulstone(ObjectGuid guid)
        {
            std::unordered_map<ObjectGuid, bool>::iterator itr = _soulstoneArmed.find(guid);
            if (itr == _soulstoneArmed.end())
                return false;

            bool armed = itr->second;
            _soulstoneArmed.erase(itr);
            return armed;
        }

        void NotifyLives(Player* player, uint8 lives) const
        {
            if (!player || lives == UnlimitedLives)
                return;

            player->GetSession()->SendNotification("Жизни дельвы: %u", uint32(lives));
        }

        std::unordered_map<uint64, InstanceState> _instances;
        std::unordered_map<ObjectGuid, bool> _soulstoneArmed;
    };
}

class DelveResPlayerScript : public PlayerScript
{
public:
    DelveResPlayerScript() : PlayerScript("DelveResPlayerScript") { }

    void OnPlayerJustDied(Player* player) override
    {
        DelveRes::Manager::Instance()->OnJustDied(player);
        if (!player)
            return;

        Map* map = player->GetMap();
        if (!ParhelionDelve_IsActive(map))
            return;

        int32 const remaining = ParhelionDelve_ConsumeRevive(map);
        if (remaining >= 0)
            DelveRes::Manager::Instance()->SetLives(map, remaining);
    }

    void OnPlayerResurrect(Player* player) override
    {
        DelveRes::Manager::Instance()->OnResurrect(player);
    }
};

class go_bountiful_cofferAI : public GameObjectAI
{
public:
    explicit go_bountiful_cofferAI(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (!player)
            return false;

        if (!DelveRes::Manager::Instance()->CanOpenBountifulCoffer(player))
        {
            player->GetSession()->SendNotification("Недостаточно жизней дельвы для открытия Bountiful Coffer");
            return true;
        }

        return false;
    }
};

class go_bountiful_coffer : public GameObjectScript
{
public:
    go_bountiful_coffer() : GameObjectScript("go_bountiful_coffer") { }

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_bountiful_cofferAI(go);
    }
};

bool DelveRes_SetCheckpoint(Player* player, float x, float y, float z)
{
    if (!player)
        return false;

    Position pos(x, y, z, player->GetOrientation());
    bool const ok = DelveRes::Manager::Instance()->SetCheckpoint(player, pos);
    if (ok)
        ParhelionDelve_OnRestorationStoneActivated(player->GetMap());
    return ok;
}

bool DelveRes_OnCheckpointReached(Player* player, ObjectGuid checkpointGuid)
{
    return DelveRes::Manager::Instance()->OnCheckpointReached(player, checkpointGuid);
}

bool HasCrimsonBlessing(Player* player)
{
    if (!player)
        return false;

    if (player->HasAura(DelveRes::CrimsonBlessingSpell))
        return true;

    if (Group* group = player->GetGroup())
    {
        for (GroupReference const& itr : group->GetMembers())
        {
            if (Player* member = itr.GetSource())
            {
                if (member->HasAura(DelveRes::CrimsonBlessingSpell))
                    return true;
            }
        }
    }

    return false;
}

void DelveRes_OnDelveStarted(Player* player, uint32 tier)
{
    if (!player)
        return;

    Map* map = player->GetMap();
    DelveRes::Manager::Instance()->StartDelve(map, tier, player, HasCrimsonBlessing(player));
    ParhelionDelve_SetTier(map, tier);

    if (!map || DelveMode_GetVariant(map) != DELVE_VARIANT_NONE)
        return;

    Player* leader = player;
    if (Group* group = player->GetGroup())
    {
        if (group->GetLeaderGUID() != player->GetGUID())
        {
            leader = ObjectAccessor::FindPlayer(group->GetLeaderGUID());
            if (!leader)
                return;
        }
    }

    leader->SendPlayerChoice(leader->GetGUID(), DelveVariantChoiceId);
}

void DelveRes_OnDelveEnded(Player* player)
{
    if (player)
        DelveRes::Manager::Instance()->EndDelve(player->GetMap());
}

void DelveRes_SetFinalBossPhase(Map* map, bool active)
{
    DelveRes::Manager::Instance()->SetFinalBossPhase(map, active);
}

bool DelveRes_ShouldBlockResurrect(Player* player)
{
    return DelveRes::Manager::Instance()->ShouldBlockResurrect(player);
}

class playerchoice_delve_variant : public PlayerChoiceScript
{
public:
    playerchoice_delve_variant() : PlayerChoiceScript("playerchoice_delve_variant") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* choice, PlayerChoiceResponse const* response, uint16 /*clientIdentifier*/) override
    {
        if (!player || !choice || !response || choice->ChoiceId != DelveVariantChoiceId)
            return;

        if (Group* group = player->GetGroup())
            if (group->GetLeaderGUID() != player->GetGUID())
                return;

        Map* map = player->GetMap();
        if (!map)
            return;

        if (!DelveMode_SetVariant(map, static_cast<uint8>(response->ResponseId)))
        {
            ChatHandler(player->GetSession()).SendSysMessage("Этот вариант пока недоступен.");
            return;
        }

        HTL_Reset(map);
        March_Reset(map);
        ChatHandler(player->GetSession()).SendSysMessage("Вариант испытания выбран.");
    }
};

class delve_commandscript : public CommandScript
{
public:
    delve_commandscript() : CommandScript("delve_commandscript") { }

    std::span<ChatCommandBuilder const> GetCommands() const override
    {
        static ChatCommandTable delveCommandTable =
        {
            { "start",   HandleDelveStartCommand,   rbac::RBAC_PERM_COMMAND_QUEST_ADD, Console::No },
            { "variant", HandleDelveVariantCommand, rbac::RBAC_PERM_COMMAND_QUEST_ADD, Console::No },
        };
        static ChatCommandTable commandTable =
        {
            { "delve", delveCommandTable },
        };
        return commandTable;
    }

    static bool HandleDelveStartCommand(ChatHandler* handler, uint32 tier)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        if (!player)
            return false;

        if (tier < 1 || tier > 11)
        {
            handler->SendSysMessage("Тир дельвы: 1..11.");
            return false;
        }

        DelveRes_OnDelveStarted(player, tier);
        handler->PSendSysMessage("Дельва запущена (тир %u).", tier);
        return true;
    }

    static bool HandleDelveVariantCommand(ChatHandler* handler, uint32 variant)
    {
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        if (!player)
            return false;

        Map* map = player->GetMap();
        if (!map || !DelveMode_SetVariant(map, static_cast<uint8>(variant)))
        {
            handler->SendSysMessage("Недопустимый вариант (1 = Держать строй, 2 = Марш).");
            return false;
        }

        HTL_Reset(map);
        March_Reset(map);
        handler->SendSysMessage("Вариант установлен.");
        return true;
    }
};

void AddSC_delve_resurrection()
{
    new DelveResPlayerScript();
    new go_bountiful_coffer();
    new playerchoice_delve_variant();
    new delve_commandscript();
}
