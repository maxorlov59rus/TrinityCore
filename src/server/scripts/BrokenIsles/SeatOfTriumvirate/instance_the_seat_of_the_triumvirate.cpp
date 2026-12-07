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

#include "ScriptMgr.h"
#include "Player.h"
#include "InstanceScript.h"
#include "Conversation.h"
#include "the_seat_of_the_triumvirate.h"

static constexpr DoorData doorData[] =
{
    { GO_WALL_AE,       DATA_ALLERIA1,  EncounterDoorBehavior::OpenWhenDone          },
    { GO_DOOR_LURA_1,   DATA_ALLERIA2,  EncounterDoorBehavior::OpenWhenDone          },
    { GO_DOOR_LURA_2,   DATA_LURA,      EncounterDoorBehavior::OpenWhenNotInProgress },
};

static constexpr ObjectData creatureData[] =
{
    { NPC_ZURAAL,              NPC_ZURAAL              },
    { NPC_SAPRISH,             NPC_SAPRISH             },
    { NPC_NEZHAR,              NPC_NEZHAR              },
    { NPC_LURA,                NPC_LURA                },
    { NPC_SAPRISH_CONV_CONTROL, NPC_SAPRISH_CONV_CONTROL },
    { NPC_SAPRISH_SHADEWING,   NPC_SAPRISH_SHADEWING   },
    { NPC_SAPRISH_DARKFANG,    NPC_SAPRISH_DARKFANG    },
};

class instance_seat_of_the_triumvirate : public InstanceMapScript
{
public:
    instance_seat_of_the_triumvirate() : InstanceMapScript("instance_seat_of_the_triumvirate", 1753) { }

    struct instance_seat_of_the_triumvirate_InstanceMapScript : public InstanceScript
    {
        instance_seat_of_the_triumvirate_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetBossNumber(MAX_ENCOUNTER);
            LoadObjectData(creatureData, {});
            LoadDoorData(doorData);
        }

        uint32 luraIntro{};
        uint32 saprishPortals{};

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case LURA_INTRO_ADDS:
                    return luraIntro;
                case SAPRISH_PORTALS:
                    return saprishPortals;
                default:
                    return 0;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case LURA_INTRO_ADDS:
                    luraIntro = data;
                    break;
                case SAPRISH_PORTALS:
                    saprishPortals = data;
                    break;
                default:
                    break;
            }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_seat_of_the_triumvirate_InstanceMapScript(map);
    }
};

void AddSC_instance_seat_of_the_triumvirate()
{
    new instance_seat_of_the_triumvirate();
}