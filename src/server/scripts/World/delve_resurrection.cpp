#include "DB2Stores.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include <unordered_map>

namespace DelveRes
{
    constexpr uint32 SoulstoneStoredSoulSpell = 95750;
    constexpr uint32 DeterminationSpell = 950001;
    constexpr uint32 CrimsonBlessingSpell = 0; // ID сверять по Spell.db2
    constexpr uint8 UnlimitedLives = UINT8_MAX;

    struct InstanceState
    {
        uint32 Tier = 1;
        uint8 Lives = UnlimitedLives;
        bool FinalBossPhase = false;
    };

    class Manager
    {
    public:
        static Manager* Instance()
        {
            static Manager manager;
            return &manager;
        }

        void StartDelve(Map* map, uint32 tier, Player* leader)
        {
            if (!map || _instances.find(GetKey(map)) != _instances.end())
                return;

            InstanceState& state = _instances[GetKey(map)];
            state.Tier = tier;
            state.Lives = GetBaseLivesForTier(tier);
            state.FinalBossPhase = false;

            if (leader)
                NotifyLives(leader, state.Lives);
        }

        void StartDelve(Map* map, uint32 tier, Player* leader, bool hasCrimsonBlessing)
        {
            StartDelve(map, tier, leader);

            if (!hasCrimsonBlessing)
                return;

            InstanceState* state = FindState(map);
            if (state && state->Lives != UnlimitedLives && state->Lives > 0 && CrimsonBlessingSpell)
                ++state->Lives;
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

void DelveRes_OnDelveStarted(Player* player, uint32 tier)
{
    if (player)
        DelveRes::Manager::Instance()->StartDelve(player->GetMap(), tier, player);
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

void AddSC_delve_resurrection()
{
    new DelveResPlayerScript();
    new go_bountiful_coffer();
}
