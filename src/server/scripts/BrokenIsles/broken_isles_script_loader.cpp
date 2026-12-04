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

void AddSC_zone_dalaran_broken_isle();
void AddSC_azsuna();
void AddSC_stormheim();
void AddSC_highmountain();
void AddSC_suramar();
void AddSC_valsharah();
void AddSC_zone_argus();
void AddSC_zone_argus_krokuun();
void AddSC_zone_argus_macaree();
void AddSC_zone_argus_antoran_wastes();
void AddSC_broken_shore();
void AddSC_zone_invasion_point();
void AddSC_legion_profession_jewelcrafting();
void AddSC_zone_mardum();

// Cathedral of Eternal Night
void AddSC_boss_agronox();
void AddSC_boss_thrashbite_the_scornful();
void AddSC_boss_domatrax();
void AddSC_boss_mephistroth();
void AddSC_cathedral_of_eternal_night();
void AddSC_instance_cathedral_of_eternal_night();

// Maw of Souls
void AddSC_boss_ymiron_the_fallen_king();
void AddSC_instance_maw_of_souls();

// Trial of Valor
void AddSC_boss_guarm();
void AddSC_instance_trial_of_valor();

// Black Rook Hold
void AddSC_boss_amalgam_of_souls();
void AddSC_instance_black_rook_hold();

// Neltharion's Lair
void AddSC_boss_rokmora();
void AddSC_instance_neltharions_lair();

// Eye of Azshara
void AddSC_boss_king_deepbeard();
void AddSC_instance_eye_of_azshara();

// Orderhalls
void AddSC_orderhall_warrior();
void AddSC_orderhall_rogue();

// The name of this function should match:
// void Add${NameOfDirectory}Scripts()
void AddBrokenIslesScripts()
{
    AddSC_zone_dalaran_broken_isle();
    AddSC_azsuna();
    AddSC_stormheim();
    AddSC_highmountain();
    AddSC_suramar();
    AddSC_valsharah();
    AddSC_zone_argus();
    AddSC_zone_argus_krokuun();
    AddSC_zone_argus_macaree();
    AddSC_zone_argus_antoran_wastes();
    AddSC_broken_shore();
    AddSC_zone_invasion_point();
    AddSC_legion_profession_jewelcrafting();
    AddSC_zone_mardum();

    // Cathedral of Eternal Night
    AddSC_boss_agronox();
    AddSC_boss_thrashbite_the_scornful();
    AddSC_boss_domatrax();
    AddSC_boss_mephistroth();
    AddSC_cathedral_of_eternal_night();
    AddSC_instance_cathedral_of_eternal_night();

    // Maw of Souls
    AddSC_boss_ymiron_the_fallen_king();
    AddSC_instance_maw_of_souls();

    // Trial of Valor
    AddSC_boss_guarm();
    AddSC_instance_trial_of_valor();

    // Black Rook Hold
    AddSC_boss_amalgam_of_souls();
    AddSC_instance_black_rook_hold();

    // Neltharion's Lair
    AddSC_boss_rokmora();
    AddSC_instance_neltharions_lair();

    // Eye of Azshara
    AddSC_boss_king_deepbeard();
    AddSC_instance_eye_of_azshara();

    // Orderhalls
    AddSC_orderhall_warrior();
    AddSC_orderhall_rogue();
}
