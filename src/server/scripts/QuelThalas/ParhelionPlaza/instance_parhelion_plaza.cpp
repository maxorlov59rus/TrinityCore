#include "Creature.h"
#include "InstanceScript.h"
#include "Map.h"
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

void AddSC_instance_parhelion_plaza()
{
    new instance_parhelion_plaza();
}
