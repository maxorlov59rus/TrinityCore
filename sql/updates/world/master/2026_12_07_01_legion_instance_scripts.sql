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

-- Script bindings for the ported Legion instances (Midnight 12.x API)
-- Instance scripts are registered in InstanceMapScript("...", map) in the sources.
-- INSERT ... ON DUPLICATE KEY UPDATE covers maps that had no instance_template row yet.

INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1456, 0, 'instance_eye_of_azshara'),
(1458, 0, 'instance_neltharions_lair'),
(1492, 0, 'instance_maw_of_souls'),
(1466, 0, 'instance_darkheart_thicket'),
(1477, 0, 'instance_halls_of_valor'),
(1520, 0, 'instance_emerald_nightmare'),
(1530, 0, 'instance_the_nighthold'),
(1676, 0, 'instance_tomb_of_sargeras'),
(1516, 0, 'instance_the_arcway'),
(1753, 0, 'instance_seat_of_the_triumvirate'),
(1493, 0, 'instance_vault_of_the_wardens'),
(1544, 0, 'instance_violet_hold_legion'),
(1648, 0, 'instance_trial_of_valor')
ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);

-- Darkheart Thicket
UPDATE `creature_template` SET `ScriptName` = 'boss_archdruid_glaidalis' WHERE `entry` = 96512;
UPDATE `creature_template` SET `ScriptName` = 'boss_oakheart'            WHERE `entry` = 103344;
UPDATE `creature_template` SET `ScriptName` = 'boss_dresaron'            WHERE `entry` = 99200;
UPDATE `creature_template` SET `ScriptName` = 'boss_shade_of_xavius'     WHERE `entry` = 99192;
UPDATE `creature_template` SET `ScriptName` = 'npc_dt_malfurion_stormrage' WHERE `entry` = 100652;

-- Halls of Valor
UPDATE `creature_template` SET `ScriptName` = 'boss_hymdall'       WHERE `entry` = 94960;
UPDATE `creature_template` SET `ScriptName` = 'boss_hyrja'         WHERE `entry` = 95833;
UPDATE `creature_template` SET `ScriptName` = 'boss_fenryr'        WHERE `entry` = 95674;
UPDATE `creature_template` SET `ScriptName` = 'boss_god_king_kovald' WHERE `entry` = 91141;
UPDATE `creature_template` SET `ScriptName` = 'boss_odyn_hov'      WHERE `entry` = 95676;
UPDATE `creature_template` SET `ScriptName` = 'boss_king_bjorn'    WHERE `entry` = 97081;
UPDATE `creature_template` SET `ScriptName` = 'boss_king_ranulf'   WHERE `entry` = 97083;
UPDATE `creature_template` SET `ScriptName` = 'boss_king_haldor'   WHERE `entry` = 95843;
UPDATE `creature_template` SET `ScriptName` = 'boss_king_tor'      WHERE `entry` = 97084;

-- Emerald Nightmare
UPDATE `creature_template` SET `ScriptName` = 'boss_nythendra'         WHERE `entry` = 102672;
UPDATE `creature_template` SET `ScriptName` = 'boss_ilgynoth'          WHERE `entry` = 105393;
UPDATE `creature_template` SET `ScriptName` = 'boss_elerethe_renferal' WHERE `entry` = 106087;
UPDATE `creature_template` SET `ScriptName` = 'boss_ursoc'             WHERE `entry` = 100497;
UPDATE `creature_template` SET `ScriptName` = 'boss_cenarius'          WHERE `entry` = 104636;
UPDATE `creature_template` SET `ScriptName` = 'boss_xavius'            WHERE `entry` = 103769;

-- Tomb of Sargeras
UPDATE `creature_template` SET `ScriptName` = 'boss_goroth' WHERE `entry` = 115844;

-- The Arcway
UPDATE `creature_template` SET `ScriptName` = 'boss_advisor_vandros' WHERE `entry` = 98208;
UPDATE `creature_template` SET `ScriptName` = 'boss_general_xakal'   WHERE `entry` = 98206;
UPDATE `creature_template` SET `ScriptName` = 'boss_ivanyr'          WHERE `entry` = 98203;
UPDATE `creature_template` SET `ScriptName` = 'boss_naltira'         WHERE `entry` = 98207;
UPDATE `creature_template` SET `ScriptName` = 'boss_corstilax'       WHERE `entry` = 98205;

-- Seat of the Triumvirate
UPDATE `creature_template` SET `ScriptName` = 'boss_zuraal_the_ascended' WHERE `entry` = 122313;
UPDATE `creature_template` SET `ScriptName` = 'boss_saprish'             WHERE `entry` = 122316;
UPDATE `creature_template` SET `ScriptName` = 'boss_viceroy_nezhar'      WHERE `entry` = 124309;
UPDATE `creature_template` SET `ScriptName` = 'boss_lura'                WHERE `entry` = 122314;

-- Vault of the Wardens
UPDATE `creature_template` SET `ScriptName` = 'boss_tirathon_saltheril' WHERE `entry` = 95885;
UPDATE `creature_template` SET `ScriptName` = 'boss_glazer'             WHERE `entry` = 95887;
UPDATE `creature_template` SET `ScriptName` = 'boss_cordana'            WHERE `entry` = 95888;

-- Eye of Azshara
UPDATE `creature_template` SET `ScriptName` = 'boss_warlord_parjesh' WHERE `entry` = 91784;
UPDATE `creature_template` SET `ScriptName` = 'boss_lady_hatecoil'   WHERE `entry` = 91789;
UPDATE `creature_template` SET `ScriptName` = 'boss_king_deepbeard'  WHERE `entry` = 91797;
UPDATE `creature_template` SET `ScriptName` = 'boss_serpentrix'      WHERE `entry` = 91808;
UPDATE `creature_template` SET `ScriptName` = 'boss_wrath_of_azshara' WHERE `entry` = 96028;

-- Maw of Souls
UPDATE `creature_template` SET `ScriptName` = 'boss_ymiron_the_fallen_king' WHERE `entry` = 96756;
UPDATE `creature_template` SET `ScriptName` = 'boss_harbaron'               WHERE `entry` = 96754;
UPDATE `creature_template` SET `ScriptName` = 'boss_helya'                  WHERE `entry` = 96759;

-- Neltharion's Lair
UPDATE `creature_template` SET `ScriptName` = 'boss_rokmora'              WHERE `entry` = 91003;
UPDATE `creature_template` SET `ScriptName` = 'boss_ularogg_cragshaper'   WHERE `entry` = 91004;
UPDATE `creature_template` SET `ScriptName` = 'boss_naraxas'              WHERE `entry` = 91005;
UPDATE `creature_template` SET `ScriptName` = 'boss_dargrul_the_underking' WHERE `entry` = 91007;

-- The Nighthold
UPDATE `creature_template` SET `ScriptName` = 'boss_skorpyron'              WHERE `entry` = 102263;
UPDATE `creature_template` SET `ScriptName` = 'boss_chronomatic_anomaly'    WHERE `entry` = 104415;
UPDATE `creature_template` SET `ScriptName` = 'boss_aluriel'                WHERE `entry` = 104881;
UPDATE `creature_template` SET `ScriptName` = 'boss_krosus'                 WHERE `entry` = 103999;
UPDATE `creature_template` SET `ScriptName` = 'boss_high_botanist_telarn'   WHERE `entry` = 104528;
UPDATE `creature_template` SET `ScriptName` = 'boss_star_augur_etraeus'     WHERE `entry` = 103758;
UPDATE `creature_template` SET `ScriptName` = 'boss_tichonrius'             WHERE `entry` = 103685;
UPDATE `creature_template` SET `ScriptName` = 'boss_elisande'               WHERE `entry` = 106643;
UPDATE `creature_template` SET `ScriptName` = 'boss_guldan'                 WHERE `entry` = 104154;
UPDATE `creature_template` SET `ScriptName` = 'boss_trilliax'               WHERE `entry` = 104288;

-- Trial of Valor
UPDATE `creature_template` SET `ScriptName` = 'boss_tov_odyn'   WHERE `entry` = 114263;
UPDATE `creature_template` SET `ScriptName` = 'boss_guarm'      WHERE `entry` = 114323;
UPDATE `creature_template` SET `ScriptName` = 'boss_helya_tov'  WHERE `entry` = 114537;