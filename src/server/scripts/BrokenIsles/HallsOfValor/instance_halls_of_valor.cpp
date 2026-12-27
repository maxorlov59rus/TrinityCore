/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "GameObject.h"
#include "halls_of_valor.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"

static constexpr ObjectData creatureData[] =
{
    { BOSS_HYMDALL,                 DATA_HYMDALL                },
    { BOSS_HYRJA,                   DATA_HYRJA                  },
    { BOSS_FENRYR,                  DATA_FENRYR                 },
    { BOSS_GOD_KING_SKOVALD,        DATA_GODKING_SKOVALD        },
    { BOSS_ODYN,                    DATA_ODYN                   },
    { NPC_KING_RANULF,              DATA_KING_RANULF            },
    { NPC_KING_HALDOR,              DATA_KING_HALDOR            },
    { NPC_KING_BJORN,               DATA_KING_BJORN             },
    { NPC_KING_TOR,                 DATA_KING_TOR               },
    { NPC_SOLSTEN,                  DATA_SOLSTEN                },
    { NPC_OLMYR_THE_ENLIGHTENED,    DATA_OLMYR                  },
};

static constexpr DoorData doorData[] =
{
    { GOB_DOOR_HYMDALL_ENTRANCE,    DATA_HYMDALL,           EncounterDoorBehavior::OpenWhenNotInProgress },
    { GOB_DOOR_HYMDALL_EXIT,        DATA_HYMDALL,           EncounterDoorBehavior::OpenWhenDone          },

    { GOB_DOOR_HYRJA_ROOM,          DATA_HYRJA,             EncounterDoorBehavior::OpenWhenNotInProgress },

    { GOB_DOOR_ODYN_PASSAGE,        DATA_HYRJA,             EncounterDoorBehavior::OpenWhenDone          },
    { GOB_DOOR_ODYN_BRIDGE,         DATA_HYRJA,             EncounterDoorBehavior::OpenWhenDone          },

    { GOB_DOOR_ODYN_ROOM,           DATA_GODKING_SKOVALD,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GOB_DOOR_ODYN_ROOM,           DATA_ODYN,              EncounterDoorBehavior::OpenWhenNotInProgress },
};

class instance_halls_of_valor : public InstanceMapScript
{
    public:
        instance_halls_of_valor() : InstanceMapScript("instance_halls_of_valor", 1477) { }

        struct instance_halls_of_valor_InstanceMapScript : public InstanceScript
        {
            instance_halls_of_valor_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(DATA_MAX_ENCOUNTERS);
                LoadObjectData(creatureData, {});
                LoadDoorData(doorData);
            }

            void OnGameObjectCreate(GameObject* gob) override
            {
                InstanceScript::OnGameObjectCreate(gob);

                switch (gob->GetEntry())
                {
                    case GOB_DOOR_ODYN_BRIDGE:
                        gob->setActive(true);
                        break;
                    default:
                        break;
                }
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_halls_of_valor_InstanceMapScript(map);
        }
};

void AddSC_instance_halls_of_valor()
{
    new instance_halls_of_valor();
}