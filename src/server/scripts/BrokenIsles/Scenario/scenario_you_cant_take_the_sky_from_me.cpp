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

 /*scenario_you_cant_take_the_sky_from_me*/
class scenario_you_cant_take_the_sky_from_me : public InstanceMapScript
{
public:
    scenario_you_cant_take_the_sky_from_me() : InstanceMapScript("scenario_you_cant_take_the_sky_from_me", 1731) { }

    struct scenario_you_cant_take_the_sky_from_me_InstanceMapScript : public InstanceScript
    {
        scenario_you_cant_take_the_sky_from_me_InstanceMapScript(InstanceMap* map) : InstanceScript(map) { }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new scenario_you_cant_take_the_sky_from_me_InstanceMapScript(map);
    }
};

void AddSC_scenario_you_cant_take_the_sky_from_me()
{
    new scenario_you_cant_take_the_sky_from_me();
}
