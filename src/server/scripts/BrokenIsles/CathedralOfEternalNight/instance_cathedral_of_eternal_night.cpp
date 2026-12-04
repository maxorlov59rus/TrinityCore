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

#include "Creature.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"
#include "cathedral_of_eternal_night.h"

DoorData const doorData[] =
{
    { GO_BOSS1_DOOR_1,         DATA_AGRONOX,                 DOOR_TYPE_ROOM },
    { GO_BOSS1_DOOR_2,         DATA_AGRONOX,                 DOOR_TYPE_ROOM },
    { GO_BOSS1_DOOR_3,         DATA_AGRONOX,                 DOOR_TYPE_ROOM },
    { GO_BOSS1_DOOR_4,         DATA_AGRONOX,                 DOOR_TYPE_ROOM },
    { GO_BOSS1_POST_BOSS_DOOR, DATA_AGRONOX,                 DOOR_TYPE_ROOM },
    { GO_PORTCULLIS_001,       DATA_AGRONOX,                 DOOR_TYPE_ROOM },
    { GO_PORTCULLIS_002,       DATA_THRASHBITE_THE_SCORNFUL, DOOR_TYPE_ROOM },
    { GO_PORTCULLIS_003,       DATA_THRASHBITE_THE_SCORNFUL, DOOR_TYPE_ROOM },
    { GO_KOBOLD_SACKSMALL_001, DATA_THRASHBITE_THE_SCORNFUL, DOOR_TYPE_ROOM },
    { GO_BOSS2_DOOR_1,         DATA_THRASHBITE_THE_SCORNFUL, DOOR_TYPE_ROOM },
    { GO_BOSS2_DOOR_2,         DATA_THRASHBITE_THE_SCORNFUL, DOOR_TYPE_ROOM },
    { GO_BOSS2_DOOR_3,         DATA_THRASHBITE_THE_SCORNFUL, DOOR_TYPE_ROOM },
    { GO_BOSS3_POST_BOSS_DOOR, DATA_DOMATRAX,                DOOR_TYPE_ROOM },
    { GO_BOSS3_DOOR,           DATA_DOMATRAX,                DOOR_TYPE_ROOM },
    { GO_BOSS4_DOOR,           DATA_MEPHISTROTH,             DOOR_TYPE_ROOM }
};

struct instance_cathedral_of_eternal_night : public InstanceScript
{
    instance_cathedral_of_eternal_night(InstanceMap* map) : InstanceScript(map) { }

    void Initialize() override
    {
        SetBossNumber(DATA_MAX_ENCOUNTERS);
        LoadDoorData(doorData);
    }

    void OnGameObjectCreate(GameObject* go) override
    {
        switch (go->GetEntry())
        {
            case GO_BOSS1_DOOR_4:
                _boss1Door4GUID = go->GetGUID();
                break;
            default:
                break;
        }

        InstanceScript::OnGameObjectCreate(go);
    }

    ObjectGuid GetGuidData(uint32 type) const override
    {
        if (type == GO_BOSS1_DOOR_4)
            return _boss1Door4GUID;

        return InstanceScript::GetGuidData(type);
    }

private:
    ObjectGuid _boss1Door4GUID;
};

void AddSC_instance_cathedral_of_eternal_night()
{
    RegisterInstanceScript(instance_cathedral_of_eternal_night, 1677);
}
