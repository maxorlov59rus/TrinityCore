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

// Silvermoon
void AddSC_silvermoon_city_midnight();

// Harandar
void AddSC_harandar_chapter_1_of_caves_and_cradles();
void AddSC_harandar_gossip();

// Murder Row
void AddSC_boss_kystia_manaheart();
void AddSC_instance_murder_row();

// Labyrinth of Kindojan
void AddSC_boss_kindojan();
void AddSC_boss_denzara();
void AddSC_labyrinth_of_kindojan_trash();
void AddSC_labyrinth_of_kindojan_content();
void AddSC_labyrinth_of_kindojan_bosses();
void AddSC_labyrinth_of_kindojan_npcs();
void AddSC_npc_zuljarra_den();
void AddSC_instance_labyrinth_of_kindojan();

// Maisara Caverns
void AddSC_maisara_caverns();
void AddSC_boss_murojin_and_nekraxx();

// Parhelion Plaza
void AddSC_instance_parhelion_plaza();
void AddSC_hold_the_line();
void AddSC_boss_gladius_slaurna();
void AddSC_parhelion_plaza_spells();
void AddSC_boss_replicating_venomborne();
void AddSC_boss_imperatus();
void AddSC_delve_checkpoint();
void AddSC_delve_entrance();

// The Dreamrift
void AddSC_instance_the_dreamrift();
void AddSC_boss_chimaerus();

void AddSC_full_content_QuelThalas();

// The name of this function should match:
// void Add${NameOfDirectory}Scripts()
void AddQuelThalasScripts()
{
            AddSC_full_content_QuelThalas();
// Silvermoon
    AddSC_silvermoon_city_midnight();

    // Harandar
    AddSC_harandar_chapter_1_of_caves_and_cradles();
    AddSC_harandar_gossip();

    // Murder Row
    AddSC_boss_kystia_manaheart();
    AddSC_instance_murder_row();

    // Labyrinth of Kindojan
    AddSC_boss_kindojan();
    AddSC_boss_denzara();
    AddSC_labyrinth_of_kindojan_trash();
    AddSC_labyrinth_of_kindojan_content();
    AddSC_labyrinth_of_kindojan_bosses();
    AddSC_labyrinth_of_kindojan_npcs();
    AddSC_npc_zuljarra_den();
    AddSC_instance_labyrinth_of_kindojan();

    // Parhelion Plaza
    AddSC_instance_parhelion_plaza();
    AddSC_hold_the_line();
    AddSC_boss_gladius_slaurna();
    AddSC_parhelion_plaza_spells();
    AddSC_boss_replicating_venomborne();
    AddSC_boss_imperatus();
    AddSC_delve_checkpoint();
    AddSC_delve_entrance();

    // Maisara Caverns
    AddSC_boss_murojin_and_nekraxx();
    AddSC_maisara_caverns();

    // The Dreamrift
    AddSC_instance_the_dreamrift();
    AddSC_boss_chimaerus();
}
