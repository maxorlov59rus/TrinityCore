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
void AddSC_northshire_brawl();          // Custom/Northshire/npc_blackrock_battle_worg.cpp
void AddSC_quest_25839_launcher();      // Custom/DunMorogh/npc_ultrasafe_personnel_launcher.cpp
void AddSC_quest_42269_soultakers();    // Custom/BrokenIsles/quest_42269_soultakers.cpp
void AddSC_spell_monkey_wisdom_text();  // Custom/Pandaria/spell_monkey_wisdom_text.cpp

// The name of this function should match:
// void Add${NameOfDirectory}Scripts()
void AddCustomScripts()
{
    AddSC_northshire_brawl();
    AddSC_quest_25839_launcher();
    AddSC_quest_42269_soultakers();
    AddSC_spell_monkey_wisdom_text();
}
