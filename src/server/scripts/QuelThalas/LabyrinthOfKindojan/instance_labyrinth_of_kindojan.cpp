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

constexpr float KindojanSpawnX = 527.639f;
constexpr float KindojanSpawnY = 893.29f;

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
        instance_labyrinth_of_kindojan_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _kindojanSpawned(false) { }

        void OnUnitDeath(Unit* unit) override
        {
            if (!unit)
                return;

            switch (unit->GetEntry())
            {
                case NpcDenzara:
                    TriggerScenarioEventForPlayers(instance, GameEventDenzaraDefeated);
                    SpawnKindojan(unit);
                    break;
                case NpcKindojan:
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
