/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */
#include "Creature.h"
#include "GameObject.h"
#include "delve_mode.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerChoice.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "Unit.h"

namespace
{
constexpr uint32 ParhelionEntranceSafeLocId = 100211;
constexpr float ParhelionEntranceX = 10930.000f;
constexpr float ParhelionEntranceY = -4155.000f;
constexpr float ParhelionEntranceZ = 53.899f;
constexpr uint32 NpcGladiusSlaurna = 246621;
constexpr uint32 NpcReplicatingVenomborne = 270824;
constexpr uint32 NpcVindicatorXayann = 253452;
constexpr uint32 GoSturdyChest1 = 618275;
constexpr uint32 GoSturdyChest2 = 618113;
constexpr uint32 GoSturdyChest3 = 618287;
constexpr uint8 DelveVariantBombingRun = 4; // reserved Bombing Run branch; core DelveMode enum currently uses old 1/2/3 IDs
constexpr int32 ParhelionVariantWorldState = 26345;
constexpr uint32 GameEventParhelionVariant = 91886;
constexpr uint32 ParhelionDiscoveryQuests[] = { 94015, 94019, 94033 };

inline int32 RevivesForTier(uint32 tier)
{
    if (tier <= 3) return -1;
    if (tier <= 8) return 5;
    if (tier == 9) return 4;
    return 3;
}

inline uint32 NemesisSquadsForTier(uint32 tier)
{
    return tier < 4 ? 0u : std::min<uint32>(tier - 3, 4u);
}
enum ParhelionPlazaEncounters : uint32
{
    DATA_GLADIUS_SLAURNA = 0,
    DATA_ESURITUS,
    DATA_REPLICATING_VENOMBORNE,
    DATA_DISCIPLE_OF_VASHNIK,
    DATA_RITUAL_PILLAR,
    PARHELION_PLAZA_ENCOUNTER_COUNT
};

static constexpr DungeonEncounterData const parhelionPlazaEncounters[] =
{
    { DATA_GLADIUS_SLAURNA, {{ 3307 }} },
    { DATA_ESURITUS, {{ 3398 }} },
    { DATA_REPLICATING_VENOMBORNE, {{ 3461 }} },
    { DATA_DISCIPLE_OF_VASHNIK, {{ 3537 }} },
    { DATA_RITUAL_PILLAR, {{ 3551 }} }
};
}

class instance_parhelion_plaza : public InstanceMapScript
{
public:
    instance_parhelion_plaza() : InstanceMapScript("instance_parhelion_plaza", 2953) { }

    struct instance_parhelion_plaza_InstanceMapScript : public InstanceScript
    {
        instance_parhelion_plaza_InstanceMapScript(InstanceMap* map)
            : InstanceScript(map),
              _delveTier(*this, "delveTier", 0u),
              _delveRevivesLeft(*this, "delveRevivesLeft", -1),
              _delveNoRevivesLeft(*this, "delveNoRevivesLeft", 0u),
              _delveCheckpointActive(*this, "delveCheckpointActive", 0u),
              _delveBeaconUsed(*this, "delveBeaconUsed", 0u),
              _delveNemesisKilled(*this, "delveNemesisKilled", 0u),
              _delveRunCompleted(*this, "delveRunCompleted", 0u)
        {
            SetBossNumber(PARHELION_PLAZA_ENCOUNTER_COUNT);
            SetEntranceLocation(ParhelionEntranceSafeLocId);
            LoadDungeonEncounterData(parhelionPlazaEncounters);
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (!unit)
                return;

            switch (unit->GetEntry())
            {
                case NpcGladiusSlaurna:
                    SetBossState(DATA_GLADIUS_SLAURNA, DONE);
                    CompleteRun(true, GladiusVariantWorldState());
                    break;
                case NpcReplicatingVenomborne:
                    SetBossState(DATA_REPLICATING_VENOMBORNE, DONE);
                    CompleteRun(true, 4); // Caustic Crush
                    break;
                default:
                    break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            if (!creature)
                return;

            float const groundZ = instance->GetHeight(creature->GetPhaseShift(), creature->GetPositionX(), creature->GetPositionY(), 5000.0f, true, 5000.0f);
            if (groundZ > -100000.0f)
                creature->NearTeleportTo(creature->GetPositionX(), creature->GetPositionY(), groundZ, creature->GetOrientation());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            if (!go)
                return;

            float const groundZ = instance->GetHeight(go->GetPhaseShift(), go->GetPositionX(), go->GetPositionY(), 5000.0f, true, 5000.0f);
            if (groundZ > -100000.0f)
                go->Relocate(go->GetPositionX(), go->GetPositionY(), groundZ, go->GetOrientation());
        }

        void OnPlayerEnter(Player* player) override
        {
            if (!player)
                return;

            float x = player->GetPositionX();
            float y = player->GetPositionY();
            float groundZ = instance->GetHeight(player->GetPhaseShift(), x, y, 5000.0f, true, 5000.0f);
            if (groundZ <= -100000.0f)
            {
                x = ParhelionEntranceX;
                y = ParhelionEntranceY;
                groundZ = ParhelionEntranceZ;
            }
            player->NearTeleportTo(x, y, groundZ, player->GetOrientation());
        }

        // --- Delve framework state (merged from instance framework) ----------
        uint8 GetDelveVariant() const { return DelveMode_GetVariant(instance); }
        uint32 GetDelveTier() const { return _delveTier; }
        int32 GetRevivesLeft() const { return _delveRevivesLeft; }
        bool IsCheckpointActive() const { return _delveCheckpointActive != 0; }
        bool HasNoRevivesLeft() const { return _delveNoRevivesLeft != 0; }
        bool IsBeaconUsed() const { return _delveBeaconUsed != 0; }
        uint32 GetNemesisSquadsTotal() const { return NemesisSquadsForTier(_delveTier); }
        uint32 GetNemesisKilled() const { return _delveNemesisKilled; }

        void SetDelveTier(uint32 tier)
        {
            _delveTier = tier;
            _delveRevivesLeft = RevivesForTier(tier);
            _delveNoRevivesLeft = 0;
            _delveRunCompleted = 0;
        }

        bool ConsumeRevive()
        {
            if (_delveRevivesLeft < 0)
                return true;
            if (_delveRevivesLeft == 0)
            {
                _delveNoRevivesLeft = 1; // DB-DECISION: Bountiful chest rule pending; state recorded for death branch
                return false;
            }
            _delveRevivesLeft = int32(_delveRevivesLeft) - 1;
            return true;
        }

        void OnRestorationStoneActivated()
        {
            _delveCheckpointActive = 1;
            if (_delveTier >= 4 && _delveRevivesLeft >= 0)
                _delveRevivesLeft = int32(_delveRevivesLeft) + 1;
            _delveNoRevivesLeft = 0;
        }

        bool OnBeaconOfHope()
        {
            if (_delveCheckpointActive == 0 || _delveBeaconUsed != 0)
                return false;
            _delveBeaconUsed = 1;
            return true;
        }

        void OnNemesisSquadSlain()
        {
            _delveNemesisKilled = uint32(_delveNemesisKilled) + 1;
        }

        int32 GladiusVariantWorldState() const
        {
            switch (GetDelveVariant())
            {
                case DELVE_VARIANT_HOLD_LINE: return 1;
                case DELVE_VARIANT_MARCH:     return 2;
                case DELVE_VARIANT_BRIGADE:   return 3;
                case DelveVariantBombingRun:  return 3;
                default:                      return 0;
            }
        }

        void CompleteRun(bool success, int32 variantWorldState = 0)
        {
            if (_delveTier == 0 || _delveRunCompleted != 0)
                return;
            _delveRunCompleted = 1;
            if (!success)
                return;

            if (variantWorldState)
                instance->SetWorldStateValue(ParhelionVariantWorldState, variantWorldState, false);

            instance->DoOnPlayers([](Player* player)
            {
                if (!player)
                    return;

                player->UpdateCriteria(CriteriaType::PlayerTriggerGameEvent, GameEventParhelionVariant);
                for (uint32 questId : ParhelionDiscoveryQuests)
                    player->UpdateCriteria(CriteriaType::CompleteQuest, questId);
            });

            SpawnChestForVariant();
        }

    private:
        void SpawnChestForVariant()
        {
            struct ChestSpawn { uint32 Entry; float X; float Y; float Z; };
            ChestSpawn entries[2] = { { 0, 0.0f, 0.0f, 0.0f }, { 0, 0.0f, 0.0f, 0.0f } };
            uint32 count = 0;
            switch (GetDelveVariant())
            {
                case DelveVariantBombingRun:
                    entries[count++] = { GoSturdyChest1, 11020.3f, -4502.82f, 372.785f };
                    entries[count++] = { GoSturdyChest2, 11062.8f, -4426.02f, 156.619f };
                    break;
                case DELVE_VARIANT_HOLD_LINE:
                    entries[count++] = { GoSturdyChest1, 11020.3f, -4502.82f, 372.785f };
                    break;
                case DELVE_VARIANT_MARCH:
                    entries[count++] = { GoSturdyChest3, 11166.5f, -4317.72f, 58.07f };
                    break;
                default:
                    return;
            }

            if (!instance->HavePlayers())
                return;

            Player* summoner = instance->GetPlayers().begin()->GetSource();
            if (!summoner)
                return;

            for (uint32 i = 0; i < count; ++i)
                if (entries[i].Entry)
                    summoner->SummonGameObject(entries[i].Entry, entries[i].X, entries[i].Y, entries[i].Z, 0.0f, QuaternionData(), Seconds(86400));
        }

        PersistentInstanceScriptValue<uint32> _delveTier;
        PersistentInstanceScriptValue<int32>  _delveRevivesLeft;
        PersistentInstanceScriptValue<uint32> _delveNoRevivesLeft;
        PersistentInstanceScriptValue<uint32> _delveCheckpointActive;
        PersistentInstanceScriptValue<uint32> _delveBeaconUsed;
        PersistentInstanceScriptValue<uint32> _delveNemesisKilled;
        PersistentInstanceScriptValue<uint32> _delveRunCompleted;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_parhelion_plaza_InstanceMapScript(map);
    }
};

// Parhelion delve bridges used by World/delve_resurrection.cpp.
namespace
{
    instance_parhelion_plaza::instance_parhelion_plaza_InstanceMapScript* GetDelveScript(Map* map)
    {
        if (!map)
            return nullptr;
        InstanceMap* instanceMap = map->ToInstanceMap();
        return instanceMap ? dynamic_cast<instance_parhelion_plaza::instance_parhelion_plaza_InstanceMapScript*>(instanceMap->GetInstanceScript()) : nullptr;
    }
}

void ParhelionDelve_SetTier(Map* map, uint32 tier)
{
    if (auto* script = GetDelveScript(map))
        script->SetDelveTier(tier);
}

bool ParhelionDelve_IsActive(Map* map)
{
    auto* script = GetDelveScript(map);
    return script && script->GetDelveTier() > 0;
}

int32 ParhelionDelve_ConsumeRevive(Map* map)
{
    auto* script = GetDelveScript(map);
    if (!script)
        return -1;
    script->ConsumeRevive();
    return script->GetRevivesLeft();
}

void ParhelionDelve_OnRestorationStoneActivated(Map* map)
{
    if (auto* script = GetDelveScript(map))
        script->OnRestorationStoneActivated();
}

bool ParhelionDelve_OnBeaconOfHope(Map* map)
{
    auto* script = GetDelveScript(map);
    return script && script->OnBeaconOfHope();
}
namespace
{
constexpr uint32 QuestLightsArsenal = 86848;
constexpr int32 PlayerChoiceLightsArsenal = 86848;

struct LightsArsenalReward
{
    int32 ResponseId;
    uint32 ItemId;
    uint32 ClassMask;
};

constexpr LightsArsenalReward lightsArsenalRewards[] =
{
    { 251250, 251250, CLASS_ROGUE | CLASS_SHAMAN | CLASS_MONK | CLASS_DEMON_HUNTER },
    { 251251, 251251, CLASS_PALADIN | CLASS_SHAMAN | CLASS_MONK | CLASS_EVOKER | CLASS_DEMON_HUNTER },
    { 251252, 251252, CLASS_WARRIOR | CLASS_PALADIN | CLASS_DEATH_KNIGHT },
    { 251253, 251253, CLASS_WARRIOR | CLASS_PALADIN | CLASS_DEATH_KNIGHT },
    { 251254, 251254, CLASS_ROGUE | CLASS_MONK | CLASS_DEMON_HUNTER },
    { 251255, 251255, CLASS_WARRIOR | CLASS_PALADIN | CLASS_DEATH_KNIGHT },
    { 251256, 251256, 0 },
    { 251257, 251257, CLASS_MAGE | CLASS_PRIEST | CLASS_WARLOCK },
    { 251258, 251258, CLASS_DRUID | CLASS_HUNTER | CLASS_MONK },
    { 251259, 251259, CLASS_HUNTER },
    { 251260, 251260, CLASS_ROGUE }
};
}

// 86848 - Light's Arsenal
class playerchoice_lights_arsenal : public PlayerChoiceScript
{
public:
    playerchoice_lights_arsenal() : PlayerChoiceScript("playerchoice_lights_arsenal") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* choice, PlayerChoiceResponse const* response, uint16 /*clientIdentifier*/) override
    {
        if (!player || !choice || !response || choice->ChoiceId != PlayerChoiceLightsArsenal)
            return;

        for (LightsArsenalReward const& reward : lightsArsenalRewards)
        {
            if (reward.ResponseId != response->ResponseId)
                continue;

            if (reward.ClassMask && !(player->GetClassMask() & reward.ClassMask))
                return;

            if (!player->AddItem(reward.ItemId, 1))
                player->SendEquipError(EQUIP_ERR_INV_FULL, nullptr, nullptr);
            return;
        }
    }
};

// 86848 - Light's Arsenal
class quest_lights_arsenal : public QuestScript
{
public:
    quest_lights_arsenal() : QuestScript("quest_lights_arsenal") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (!player || !quest || quest->GetQuestId() != QuestLightsArsenal)
            return;

        if (newStatus == QUEST_STATUS_REWARDED && oldStatus != QUEST_STATUS_REWARDED)
            player->SendPlayerChoice(player->GetGUID(), PlayerChoiceLightsArsenal);
    }
};

class achievement_parhelion_complete_run : public AchievementCriteriaScript
{
public:
    achievement_parhelion_complete_run() : AchievementCriteriaScript("achievement_parhelion_complete_run") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(424254);
    }
};

class achievement_parhelion_hold_the_line : public AchievementCriteriaScript
{
public:
    achievement_parhelion_hold_the_line() : AchievementCriteriaScript("achievement_parhelion_hold_the_line") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(424899);
    }
};

class achievement_parhelion_march : public AchievementCriteriaScript
{
public:
    achievement_parhelion_march() : AchievementCriteriaScript("achievement_parhelion_march") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(424929);
    }
};

class achievement_parhelion_bombing_run : public AchievementCriteriaScript
{
public:
    achievement_parhelion_bombing_run() : AchievementCriteriaScript("achievement_parhelion_bombing_run") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(424959);
    }
};

class achievement_parhelion_caustic_crush : public AchievementCriteriaScript
{
public:
    achievement_parhelion_caustic_crush() : AchievementCriteriaScript("achievement_parhelion_caustic_crush") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(455098);
    }
};

void AddSC_instance_parhelion_plaza()
{
    new instance_parhelion_plaza();
    new playerchoice_lights_arsenal();
    new quest_lights_arsenal();
    new achievement_parhelion_complete_run();
    new achievement_parhelion_hold_the_line();
    new achievement_parhelion_march();
    new achievement_parhelion_bombing_run();
    new achievement_parhelion_caustic_crush();
}
