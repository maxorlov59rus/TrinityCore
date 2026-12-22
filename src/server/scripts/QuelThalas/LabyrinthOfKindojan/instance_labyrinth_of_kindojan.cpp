#include "Creature.h"
#include "GameEventSender.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Unit.h"

namespace
{
constexpr uint32 NpcDenzara = 266742;
constexpr uint32 NpcKindojan = 266500;

constexpr uint32 GameEventDenzaraDefeated = 106672;
constexpr uint32 GameEventKindojanDefeated = 105425;

constexpr uint32 LabyrinthEntranceSafeLocId = 100210;

constexpr float KindojanSpawnX = 527.639f;
constexpr float KindojanSpawnY = 893.29f;

enum LabyrinthEncounters : uint32
{
    DATA_JUNALA = 0,
    DATA_SULLIED_REVENANT,
    DATA_SHAKURO,
    DATA_DENZARA,
    DATA_DRILL_SERGEANT,
    DATA_UNDEAD_TROLLBUNAL,
    DATA_GRUKK,
    DATA_TREASURE_HUNTER_TALTROIS,
    DATA_SHADOWHUNTER_JODIN,
    DATA_KING_OF_SOULS,
    DATA_CYNTHRA_BUTTONSMASHER,
    DATA_KINDOJAN,
    ENCOUNTER_COUNT
};

static constexpr DungeonEncounterData const labyrinthEncounters[] =
{
    { DATA_JUNALA, {{ 3526 }} },
    { DATA_SULLIED_REVENANT, {{ 3527 }} },
    { DATA_SHAKURO, {{ 3528 }} },
    { DATA_DENZARA, {{ 3556 }} },
    { DATA_DRILL_SERGEANT, {{ 3622 }} },
    { DATA_UNDEAD_TROLLBUNAL, {{ 3632 }} },
    { DATA_GRUKK, {{ 3636 }} },
    { DATA_TREASURE_HUNTER_TALTROIS, {{ 3642 }} },
    { DATA_SHADOWHUNTER_JODIN, {{ 3646 }} },
    { DATA_KING_OF_SOULS, {{ 3648 }} },
    { DATA_CYNTHRA_BUTTONSMASHER, {{ 3653 }} },
    { DATA_KINDOJAN, {{ 3548 }} }
};

void TriggerScenarioEventForPlayers(Map* map, uint32 gameEventId)
{
    map->DoOnPlayers([gameEventId](Player* player)
    {
        GameEvents::TriggerForPlayer(gameEventId, player);
    });
}
}

class instance_labyrinth_of_kindojan : public InstanceMapScript
{
public:
    instance_labyrinth_of_kindojan() : InstanceMapScript("instance_labyrinth_of_kindojan", 3043) { }

    struct instance_labyrinth_of_kindojan_InstanceMapScript : public InstanceScript
    {
        instance_labyrinth_of_kindojan_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _kindojanSpawned(false)
        {
            SetBossNumber(ENCOUNTER_COUNT);
            LoadDungeonEncounterData(labyrinthEncounters);
            SetEntranceLocation(LabyrinthEntranceSafeLocId);
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (!unit)
                return;

            switch (unit->GetEntry())
            {
                case 264183:
                    SetBossState(DATA_JUNALA, DONE);
                    break;
                case 264203:
                    SetBossState(DATA_SULLIED_REVENANT, DONE);
                    break;
                case 262930:
                    SetBossState(DATA_SHAKURO, DONE);
                    break;
                case NpcDenzara:
                    SetBossState(DATA_DENZARA, DONE);
                    TriggerScenarioEventForPlayers(instance, GameEventDenzaraDefeated);
                    SpawnKindojan(unit);
                    break;
                case 273713:
                    SetBossState(DATA_DRILL_SERGEANT, DONE);
                    break;
                case 272655:
                    SetBossState(DATA_UNDEAD_TROLLBUNAL, DONE);
                    break;
                case 274331:
                    SetBossState(DATA_GRUKK, DONE);
                    break;
                case 274554:
                    SetBossState(DATA_TREASURE_HUNTER_TALTROIS, DONE);
                    break;
                case 275050:
                    SetBossState(DATA_SHADOWHUNTER_JODIN, DONE);
                    break;
                case 269822:
                    SetBossState(DATA_KING_OF_SOULS, DONE);
                    break;
                case 275274:
                    SetBossState(DATA_CYNTHRA_BUTTONSMASHER, DONE);
                    break;
                case NpcKindojan:
                    SetBossState(DATA_KINDOJAN, DONE);
                    TriggerScenarioEventForPlayers(instance, GameEventKindojanDefeated);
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
                case 266500:
                case 266742:
                case 267443:
                case 267520:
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

        void SpawnKindojan(Unit* denzara)
        {
            if (_kindojanSpawned || !denzara)
                return;

            float groundZ = instance->GetHeight(denzara->GetPhaseShift(), KindojanSpawnX, KindojanSpawnY, 5000.0f, true, 5000.0f);
            if (groundZ <= -100000.0f)
                groundZ = denzara->GetPositionZ();

            if (instance->SummonCreature(NpcKindojan, Position(KindojanSpawnX, KindojanSpawnY, groundZ, denzara->GetOrientation())))
                _kindojanSpawned = true;
        }

    private:
        bool _kindojanSpawned;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_labyrinth_of_kindojan_InstanceMapScript(map);
    }
};

void AddSC_instance_labyrinth_of_kindojan()
{
    new instance_labyrinth_of_kindojan();
}
