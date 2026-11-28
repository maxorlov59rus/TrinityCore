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

#include "raid_port_helpers.h"

// This is where scripts' loading functions should be declared:
void AddSC_covenant_spell_scripts();
void AddSC_torghast_spell_scripts();

void AddSC_boss_sylvanas_windrunner();
void AddSC_instance_sanctum_of_domination();

void AddSC_boss_anduin_wrynn();
void AddSC_instance_sepulcher_of_the_first_ones();

// Plaguefall
void AddSC_boss_globgrog();
void AddSC_boss_doctor_ickus();
void AddSC_boss_domina_venomblade();
void AddSC_boss_margrave_stradama();
void AddSC_instance_plaguefall();

// Ny'alotha
void AddSC_wrathion();
void AddSC_maut();
void AddSC_prophet_skitra();
void AddSC_xanesh();
void AddSC_hivemind();
void AddSC_shadhar();
void AddSC_drestagath();
void AddSC_ilgynoth_n();
void AddSC_vexiona();
void AddSC_raden();
void AddSC_carapace();
void AddSC_nzoth();
void AddSC_instance_nyalotha();

// Castle Nathria
void AddSC_boss_shriekwing();
void AddSC_boss_huntsman_altimor();
void AddSC_boss_hungering_destroyer();
void AddSC_boss_lady_inerva_darkvein();
void AddSC_boss_artificer_xymox();
void AddSC_boss_sun_kings_salvation();
void AddSC_boss_council_of_blood();
void AddSC_boss_sludgefist();
void AddSC_boss_stone_legion_generals();
void AddSC_boss_sire_denathrius();
void AddSC_instance_castle_nathria();

// The name of this function should match:
// void Add${NameOfDirectory}Scripts()
void AddShadowlandsScripts()
{
    AddSC_covenant_spell_scripts();
    AddSC_torghast_spell_scripts();

    // Sanctum of Domination
    AddSC_boss_sylvanas_windrunner();
    AddSC_instance_sanctum_of_domination();

    // Sepulcher of The First Ones
    AddSC_boss_anduin_wrynn();
    AddSC_instance_sepulcher_of_the_first_ones();

    // Plaguefall
    AddSC_boss_globgrog();
    AddSC_boss_doctor_ickus();
    AddSC_boss_domina_venomblade();
    AddSC_boss_margrave_stradama();
    AddSC_instance_plaguefall();

    // Ny'alotha
    AddSC_wrathion();
    AddSC_maut();
    AddSC_prophet_skitra();
    AddSC_xanesh();
    AddSC_hivemind();
    AddSC_shadhar();
    AddSC_drestagath();
    AddSC_ilgynoth_n();
    AddSC_vexiona();
    AddSC_raden();
    AddSC_carapace();
    AddSC_nzoth();
    AddSC_instance_nyalotha();

    // Shared compatibility scheduler for ported 9.x raid scripts
    new RaidPortSchedulerWorldScript();

    // Castle Nathria
    AddSC_boss_shriekwing();
    AddSC_boss_huntsman_altimor();
    AddSC_boss_hungering_destroyer();
    AddSC_boss_lady_inerva_darkvein();
    AddSC_boss_artificer_xymox();
    AddSC_boss_sun_kings_salvation();
    AddSC_boss_council_of_blood();
    AddSC_boss_sludgefist();
    AddSC_boss_stone_legion_generals();
    AddSC_boss_sire_denathrius();
    AddSC_instance_castle_nathria();
}
