/*
 * Copyright 2021 ShadowCore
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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "castle_nathria.h"

static constexpr DoorData const doorData[] =
{
    { GO_DOOR_SHRIEKWING_LEFT,       DATA_SHRIEKWING,           EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_SHRIEKWING_LEFT2,      DATA_SHRIEKWING,           EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_SHRIEKWING_RIGHT,      DATA_SHRIEKWING,           EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_SHRIEKWING_RIGHT2,     DATA_SHRIEKWING,           EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_ALTIMOR_EXIT_LEFT,     DATA_HUNTSMAN_ALTIMOR,     EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_ALTIMOR_EXIT_RIGHT,    DATA_HUNTSMAN_ALTIMOR,     EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_HUNGERING_LEFT,        DATA_HUNGERING_DESTROYER,  EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_HUNGERING_RIGHT,       DATA_HUNGERING_DESTROYER,  EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_LADY_ONE,              DATA_LADY_INERVA_DARKVEIN, EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_LADY_TWO,              DATA_LADY_INERVA_DARKVEIN, EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_COUNCIL_OF_BLOOD_LEFT, DATA_LADY_INERVA_DARKVEIN, EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_COUNCIL_OF_BLOOD_RIGHT,DATA_LADY_INERVA_DARKVEIN, EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_SLUDGEFIST_LEFT,       DATA_COUNCIL_OF_BLOOD,     EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_SLUDGEFIST_RIGHT,      DATA_COUNCIL_OF_BLOOD,     EncounterDoorBehavior::OpenWhenDone },
    { GO_DOOR_SIRE_DENATHRIUS,       DATA_STONE_LEGION_GENERALS,EncounterDoorBehavior::OpenWhenDone }
};

static constexpr ObjectData creatureData[] =
{
    { NPC_SHRIEKWING,           DATA_SHRIEKWING           },
    { NPC_HUNTSMAN_ALTIMOR,     DATA_HUNTSMAN_ALTIMOR     },
    { NPC_HUNGERING_DESTROYER,  DATA_HUNGERING_DESTROYER  },
    { NPC_LADY_INERVA_DARKVEIN, DATA_LADY_INERVA_DARKVEIN },
    { NPC_ARTIFICER_XYMOX,      DATA_ARTIFICER_XYMOX      },
    { NPC_SUN_KING_SALVATION,   DATA_SUN_KINGS_SALVATION  },
    { NPC_BARONESS_FRIEDA,      DATA_COUNCIL_OF_BLOOD     },
    { NPC_CASTELLAN_NIKLAUS,    DATA_COUNCIL_OF_BLOOD     },
    { NPC_LORD_STAVROS,         DATA_COUNCIL_OF_BLOOD     },
    { NPC_SLUDGEFIST,           DATA_SLUDGEFIST           },
    { NPC_GENERAL_KAAL,         DATA_STONE_LEGION_GENERALS },
    { NPC_GENERAL_GRASHAAL,     DATA_STONE_LEGION_GENERALS },
    { NPC_SIRE_DENATHRIUS,      DATA_SIRE_DENATHRIUS      }
};

// Encounter IDs from client DungeonEncounter.csv 12.1.5.70961 (map 2296).
static constexpr DungeonEncounterData encounters[] =
{
    { DATA_SHRIEKWING,           {{ 1159 }} },
    { DATA_HUNTSMAN_ALTIMOR,     {{ 1177 }} },
    { DATA_HUNGERING_DESTROYER,  {{ 1144 }} },
    { DATA_LADY_INERVA_DARKVEIN, {{ 1167 }} },
    { DATA_ARTIFICER_XYMOX,      {{ 1166 }} },
    { DATA_SUN_KINGS_SALVATION,  {{ 1163 }} },
    { DATA_COUNCIL_OF_BLOOD,     {{ 1173 }} },
    { DATA_SLUDGEFIST,           {{ 1160 }} },
    { DATA_STONE_LEGION_GENERALS,{{ 1176 }} },
    { DATA_SIRE_DENATHRIUS,      {{ 1168 }} }
};

class instance_castle_nathria : public InstanceMapScript
{
    public:
        instance_castle_nathria() : InstanceMapScript("instance_castle_nathria", 2296) { }

        struct instance_castle_nathria_InstanceMapScript : public InstanceScript
        {
            instance_castle_nathria_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
                LoadObjectData(creatureData, {});
                LoadDungeonEncounterData(encounters);
            }

            ObjectGuid shriekwingDoorLeft;
            ObjectGuid shriekwingDoorLeftSecond;
            ObjectGuid shriekwingDoorRight;
            ObjectGuid shriekwingDoorRightSecond;
            ObjectGuid altimorDoorLeft;
            ObjectGuid altimorDoorRight;
            ObjectGuid altimorTunnel;
            ObjectGuid hungeringDoorLeft;
            ObjectGuid hungeringDoorRight;
            ObjectGuid ladyInervaDarkveinDoor;
            ObjectGuid ladyInervaDarkveinDoorTwo;
            ObjectGuid councilOfBloodTopDoorLeft;
            ObjectGuid councilOfBloodTopDoorRight;
            ObjectGuid sludgefistDoorLeft;
            ObjectGuid sludgefistDoorRight;
            ObjectGuid sireDenathriusDoor;
            ObjectGuid sludgefist;
            ObjectGuid brickDoorLeft;

            void OnCreatureCreate(Creature* creature) override
            {
                if (creature->GetEntry() == NPC_SLUDGEFIST)
                    sludgefist = creature->GetGUID();
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                case GO_BRICKDOOR_LEFT:          brickDoorLeft = go->GetGUID();              break;
                case GO_DOOR_SHRIEKWING_LEFT:    shriekwingDoorLeft = go->GetGUID();         break;
                case GO_DOOR_SHRIEKWING_LEFT2:   shriekwingDoorLeftSecond = go->GetGUID();   break;
                case GO_DOOR_SHRIEKWING_RIGHT:   shriekwingDoorRight = go->GetGUID();        break;
                case GO_DOOR_SHRIEKWING_RIGHT2:  shriekwingDoorRightSecond = go->GetGUID();  break;
                case GO_DOOR_ALTIMOR_EXIT_LEFT:  altimorDoorLeft = go->GetGUID();            break;
                case GO_DOOR_ALTIMOR_EXIT_RIGHT: altimorDoorRight = go->GetGUID();           break;
                case GO_DOOR_ALTIMOR_TUNNEL:     altimorTunnel = go->GetGUID();              break;
                case GO_DOOR_HUNGERING_LEFT:     hungeringDoorLeft = go->GetGUID();          break;
                case GO_DOOR_HUNGERING_RIGHT:    hungeringDoorRight = go->GetGUID();         break;
                case GO_DOOR_LADY_ONE:           ladyInervaDarkveinDoor = go->GetGUID();     break;
                case GO_DOOR_LADY_TWO:           ladyInervaDarkveinDoorTwo = go->GetGUID();  break;
                case GO_DOOR_COUNCIL_OF_BLOOD_LEFT:  councilOfBloodTopDoorLeft = go->GetGUID();  break;
                case GO_DOOR_COUNCIL_OF_BLOOD_RIGHT: councilOfBloodTopDoorRight = go->GetGUID(); break;
                case GO_DOOR_SLUDGEFIST_LEFT:    sludgefistDoorLeft = go->GetGUID();         break;
                case GO_DOOR_SLUDGEFIST_RIGHT:   sludgefistDoorRight = go->GetGUID();        break;
                case GO_DOOR_SIRE_DENATHRIUS:    sireDenathriusDoor = go->GetGUID();         break;
                default: break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                case DATA_HUNGERING_DESTROYER:
                    if (state == DONE)
                        HandleGameObject(brickDoorLeft, true);
                    break;
                case DATA_COUNCIL_OF_BLOOD:
                    if (state == DONE)
                    {
                        if (Creature* sludgefistCreature = instance->GetCreature(sludgefist))
                        {
                            sludgefistCreature->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                            sludgefistCreature->UpdatePosition(-1865.940f, 6721.381f, 4319.212f, 1.600f, true);
                        }
                    }
                    break;
                default:
                    break;
                }
                return true;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_castle_nathria_InstanceMapScript(map);
        }
};

// 100007 - server-side areatrigger of the Nightcloak shortcut.
struct at_nathria_nightcloak : public AreaTriggerAI
{
    at_nathria_nightcloak(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnUnitEnter(Unit* target) override
    {
        if (!target->IsPlayer())
            return;

        if (InstanceScript* instance = target->GetInstanceScript())
            if (instance->GetBossState(DATA_SLUDGEFIST) == DONE)
                target->NearTeleportTo(-1840.733f, -9408.963f, 4644.256f, 0.948f, false);
    }
};

void AddSC_instance_castle_nathria()
{
    new instance_castle_nathria();
    RegisterAreaTriggerAI(at_nathria_nightcloak);
}
