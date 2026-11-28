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

#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "nyalotha.h"

static constexpr ObjectData creatureData[] =
{
    { NPC_WRATHION,         DATA_WRATHION     },
    { NPC_MAUT,             DATA_MAUT         },
    { NPC_PROPHET_SKITRA,   DATA_SKITRA       },
    { NPC_XANESH,           DATA_XANESH       },
    { NPC_KAZIR,            DATA_HIVEMIND     },
    { NPC_TEKRIS,           DATA_HIVEMIND     },
    { NPC_SHADHAR,          DATA_SHADHAR      },
    { NPC_DRESTAGATH,       DATA_DRESTAGATH   },
    { NPC_ILGYNOTH,         DATA_ILGYNOTH     },
    { NPC_VEXIONA,          DATA_VEXIONA      },
    { NPC_RADEN,            DATA_RADEN        },
    { NPC_FURY_OF_NZOTH,    DATA_CARAPACE     },
    { NPC_NZOTH,            DATA_NZOTH        }
};

// Encounter IDs from client DungeonEncounter.csv 12.1.5.70961 (map 2217).
// 1110 is the remaining encounter of that map and is assigned to Wrathion.
static constexpr DungeonEncounterData encounters[] =
{
    { DATA_WRATHION,     {{ 1110 }} },
    { DATA_MAUT,         {{ 1105 }} },
    { DATA_SKITRA,       {{ 1111 }} },
    { DATA_XANESH,       {{ 1106 }} },
    { DATA_HIVEMIND,     {{ 1107 }} },
    { DATA_SHADHAR,      {{ 1112 }} },
    { DATA_DRESTAGATH,   {{ 1116 }} },
    { DATA_ILGYNOTH,     {{ 1118 }} },
    { DATA_VEXIONA,      {{ 1113 }} },
    { DATA_RADEN,        {{ 1108 }} },
    { DATA_CARAPACE,     {{ 1114 }} },
    { DATA_NZOTH,        {{ 1117 }} }
};

class instance_nyalotha : public InstanceMapScript
{
    public:
        instance_nyalotha() : InstanceMapScript("instance_nyalotha", 2217) { }

        struct instance_nyalotha_InstanceMapScript : public InstanceScript
        {
            instance_nyalotha_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadObjectData(creatureData, {});
                LoadDungeonEncounterData(encounters);
            }

            void OnPlayerEnter(Player* player) override
            {
                if (GetBossState(DATA_WRATHION) == DONE)
                    player->TeleportTo(2217, -1760.0f, -43.0f, -518.0f, 6.26f);
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_nyalotha_InstanceMapScript(map);
        }
};

void AddSC_instance_nyalotha()
{
    new instance_nyalotha();
}
