/*
 * Copyright 2021 KyrianCore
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

//Missing scripts

#include "ScriptMgr.h"
#include "CombatAI.h"
#include "Creature.h"
#include "CreatureGroups.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Scenario.h"
#include "pursuing_the_black_harvest.h"


class scenario_pursuing_the_black_harvest : public InstanceMapScript
{
public:
    scenario_pursuing_the_black_harvest() : InstanceMapScript("scenario_pursuing_the_black_harvest", 1112) { }

    struct scenario_pursuing_the_black_harvest_InstanceMapScript : public InstanceScript
    {
            scenario_pursuing_the_black_harvest_InstanceMapScript(InstanceMap* map) : InstanceScript(map) { }

            void OnPlayerEnter(Player* player) override
            {
                if (!player->GetScenario())
                    return;

            }


        protected:
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new scenario_pursuing_the_black_harvest_InstanceMapScript(map);
    }
};

void AddSC_scenario_pursuing_the_black_harvest()
{
    new scenario_pursuing_the_black_harvest();
}