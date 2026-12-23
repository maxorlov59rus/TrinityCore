#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "PlayerChoice.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "Unit.h"

namespace
{
constexpr uint32 NpcGladiusSlaurna = 246621;
constexpr uint32 NpcReplicatingVenomborne = 270824;
constexpr uint32 NpcVindicatorXayann = 253452;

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
        instance_parhelion_plaza_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetBossNumber(PARHELION_PLAZA_ENCOUNTER_COUNT);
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
                    break;
                case NpcReplicatingVenomborne:
                    SetBossState(DATA_REPLICATING_VENOMBORNE, DONE);
                    break;
                default:
                    break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            if (!creature)
                return;

            switch (creature->GetEntry())
            {
                case 248290:
                case 253344:
                case 253350:
                case NpcVindicatorXayann:
                case 253453:
                case 253472:
                case 256299:
                case 256405:
                case 259559:
                case 259561:
                case 259562:
                case 259586:
                case 265977:
                case 267005:
                case 267011:
                case 267044:
                case 270592:
                case 270788:
                case NpcGladiusSlaurna:
                case NpcReplicatingVenomborne:
                {
                    float groundZ = instance->GetHeight(creature->GetPhaseShift(), creature->GetPositionX(), creature->GetPositionY(), 5000.0f, true, 5000.0f);
                    if (groundZ > -100000.0f)
                        creature->NearTeleportTo(creature->GetPositionX(), creature->GetPositionY(), groundZ, creature->GetOrientation());
                    break;
                }
                default:
                    break;
            }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_parhelion_plaza_InstanceMapScript(map);
    }
};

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

void AddSC_instance_parhelion_plaza()
{
    new instance_parhelion_plaza();
    new playerchoice_lights_arsenal();
    new quest_lights_arsenal();
}
