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
#include "emerald_nightmare.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"

static constexpr DoorData doorData[] =
{
    { GOB_NYTHENDRA_ENTRANCE_1,     DATA_NYTHENDRA,     EncounterDoorBehavior::OpenWhenNotInProgress },
    { GOB_NYTHENDRA_ENTRANCE_2,     DATA_NYTHENDRA,     EncounterDoorBehavior::OpenWhenNotInProgress },
};

class instance_emerald_nightmare : public InstanceMapScript
{
public:
    instance_emerald_nightmare() : InstanceMapScript("instance_emerald_nightmare", 1520) { }

    struct instance_emerald_nightmare_InstanceMapScript : public InstanceScript
    {
        instance_emerald_nightmare_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetBossNumber(DATA_MAX_ENCOUNTERS);
            LoadDoorData(doorData);

            if (GetBossState(DATA_XAVIUS) != DONE)
                SetBossState(DATA_PRE_EVENT_XAVIUS, NOT_STARTED); // Reset event
        }

        void OnPlayerEnter(Player* player) override
        {
            if (GetBossState(DATA_XAVIUS) == IN_PROGRESS)
                player->CastSpell(player, 189960, true); //Alter power
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            if (instance->IsHeroic())
            {
                creature->SetMaxHealth(creature->GetMaxHealth() * 2.f);
                creature->SetHealth(creature->GetMaxHealth());
            }
            if (instance->IsMythic())
            {
                creature->SetMaxHealth(creature->GetMaxHealth() * 1.33f);
                creature->SetHealth(creature->GetMaxHealth());
            }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_emerald_nightmare_InstanceMapScript(map);
    }
};

void AddSC_instance_emerald_nightmare()
{
    new instance_emerald_nightmare();
}