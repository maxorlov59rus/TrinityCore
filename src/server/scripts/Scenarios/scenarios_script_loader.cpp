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

// This is where scripts' loading functions should be declared:

// Pursuing the Black Harvest
void AddSC_scenario_pursuing_the_black_harvest();

// Snowblossom Village
void AddSC_scenario_snowblossom_village();

// The Stormwind Extraction
void AddSC_scenario_stormwind_extraction();
void AddSC_stormwind_extraction();

// Uncharted Island
void AddSC_scenario_uncharted_island_tutorial();
void AddSC_uncharted_island_tutorial();

// Whispering Reef
void AddSC_scenario_whispering_reef_island();
void AddSC_whispering_reef_island();

// Zandalar Forever
void AddSC_instance_scenario_zuldazar();
void AddSC_scenario_zuldazar();

// The name of this function should match:
// void Add${NameOfDirectory}Scripts()
void AddScenariosScripts()
{
    // Pursuing the Black Harvest
    AddSC_scenario_pursuing_the_black_harvest();

    // Snowblossom Village
    AddSC_scenario_snowblossom_village();

    // The Stormwind Extraction
    AddSC_scenario_stormwind_extraction();
    AddSC_stormwind_extraction();

    // Uncharted Island
    AddSC_scenario_uncharted_island_tutorial();
    AddSC_uncharted_island_tutorial();

    // Whispering Reef
    AddSC_scenario_whispering_reef_island();
    AddSC_whispering_reef_island();

    // Zandalar Forever
    AddSC_instance_scenario_zuldazar();
    AddSC_scenario_zuldazar();
}
