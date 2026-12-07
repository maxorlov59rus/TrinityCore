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
#include "darkheart_thicket.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"

static constexpr DoorData doorData[] =
{
    { GO_DOOR_ROOM_GLAIDALIS_1,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_2,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_3,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_4,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_5,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_6,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_7,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_8,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_9,        DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_10,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_11,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_12,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_13,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_14,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_15,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_GLAIDALIS_16,       DATA_ARCHDRUID_GLAIDALIS,   EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_DRESARON_1,         DATA_DRESARON,              EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_DRESARON_2,         DATA_DRESARON,              EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_DOOR_ROOM_XAVIUS,             DATA_SHADE_OF_XAVIUS,       EncounterDoorBehavior::OpenWhenNotInProgress }
};

static constexpr ObjectData creatureData[] =
{
    { NPC_ARCHDRUID_GLAIDALIS,  NPC_ARCHDRUID_GLAIDALIS },
    { NPC_TRIGGER_SHIELD,       NPC_TRIGGER_SHIELD },
    { NPC_MALFURION_STORMRAGE,  NPC_MALFURION_STORMRAGE }
};

static constexpr ObjectData gameObjectData[] =
{
    { GO_GLAIDALIS_EVENT,       GO_GLAIDALIS_EVENT }
};

class instance_darkheart_thicket : public InstanceMapScript
{
public:
    instance_darkheart_thicket() : InstanceMapScript("instance_darkheart_thicket", 1466) { }

    struct instance_darkheart_thicket_InstanceMapScript : public InstanceScript
    {
        instance_darkheart_thicket_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _introDone(false)
        {
            SetHeaders("DARKHEART_THICKET");
            SetBossNumber(DATA_MAX_ENCOUNTERS);
            LoadDoorData(doorData);
            LoadObjectData(creatureData, gameObjectData);
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
                case DATA_ARCHDRUID_GLAIDALIS:
                {
                    if (state == IN_PROGRESS && !_introDone)
                    {
                        DoCastSpellOnPlayers(SPELL_CONVERSATION_INTRO);
                        _introDone = true;
                    }
                    else if (state == DONE)
                        DoCastSpellOnPlayers(SPELL_CONVERSATION_AFTER_FIRST_BOSS);

                    break;
                }
                case DATA_SHADE_OF_XAVIUS:
                {
                    if (state == DONE)
                        if (Creature* malfurion = GetCreature(NPC_MALFURION_STORMRAGE))
                            malfurion->AI()->DoAction(ACTION_MALFURION_OUTRO);
                    break;
                }
                default:
                    break;
            }

            return true;
        }

    private:
        bool _introDone;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_darkheart_thicket_InstanceMapScript(map);
    }
};

void AddSC_instance_darkheart_thicket()
{
    new instance_darkheart_thicket();
}
