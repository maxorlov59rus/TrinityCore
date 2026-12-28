-- Dragonflight remaining instances: script bindings
-- Maps: Neltharus, Uldaman: Legacy of Tyr, Algeth'ar Academy, The Nokhud Offensive,
-- Dawn of the Infinite, Vault of the Incarnates, Amirdrassil, the Dream's Hope
SET NAMES utf8mb4;

-- Neltharus (map 2519)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2519, 0, 'instance_neltharus') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_magmatusk' WHERE `entry` = 181861;
UPDATE `creature_template` SET `ScriptName` = 'boss_forgemaster_gorek' WHERE `entry` = 189478;
UPDATE `creature_template` SET `ScriptName` = 'boss_chargath_bane_of_scales' WHERE `entry` = 189340;
UPDATE `creature_template` SET `ScriptName` = 'boss_warlord_sargha' WHERE `entry` = 189901;

-- Uldaman: Legacy of Tyr (map 2451)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2451, 0, 'instance_uldaman_legacy_of_tyr') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_bromach' WHERE `entry` = 184018;
UPDATE `creature_template` SET `ScriptName` = 'boss_emberon' WHERE `entry` = 184422;
UPDATE `creature_template` SET `ScriptName` = 'boss_chrono_lord_deios' WHERE `entry` = 184125;

-- Algeth'ar Academy (map 2526)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2526, 0, 'instance_algethar_academy') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_vexamus' WHERE `entry` = 194181;
UPDATE `creature_template` SET `ScriptName` = 'boss_overgrown_ancient' WHERE `entry` = 196482;
UPDATE `creature_template` SET `ScriptName` = 'boss_crawth' WHERE `entry` = 191736;
UPDATE `creature_template` SET `ScriptName` = 'boss_echo_of_doragosa' WHERE `entry` = 190609;

-- The Nokhud Offensive (map 2516)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2516, 0, 'instance_nokhud_offensive') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_granyth' WHERE `entry` = 186616;
UPDATE `creature_template` SET `ScriptName` = 'boss_raging_tempest' WHERE `entry` = 186615;
UPDATE `creature_template` SET `ScriptName` = 'boss_teera' WHERE `entry` = 186339;
UPDATE `creature_template` SET `ScriptName` = 'boss_maruuk' WHERE `entry` = 186338;
UPDATE `creature_template` SET `ScriptName` = 'boss_balakar_khan' WHERE `entry` = 186151;

-- Dawn of the Infinite (map 2579)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2579, 0, 'instance_dawn_of_the_infinite') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_chronikar' WHERE `entry` = 198995;
UPDATE `creature_template` SET `ScriptName` = 'boss_manifested_timeways' WHERE `entry` = 198996;
UPDATE `creature_template` SET `ScriptName` = 'boss_blight_of_galakrond' WHERE `entry` = 198997;
UPDATE `creature_template` SET `ScriptName` = 'boss_tyr_the_infinite_keeper' WHERE `entry` = 198998;
UPDATE `creature_template` SET `ScriptName` = 'boss_morchie' WHERE `entry` = 198999;
UPDATE `creature_template` SET `ScriptName` = 'boss_time_lost_battlefield' WHERE `entry` = 199001;
UPDATE `creature_template` SET `ScriptName` = 'boss_iridikron' WHERE `entry` = 204459;
UPDATE `creature_template` SET `ScriptName` = 'boss_murozond' WHERE `entry` = 54432;

-- Vault of the Incarnates (map 2522)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2522, 0, 'instance_vault_of_the_incarnates') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_eranog' WHERE `entry` = 184972;
UPDATE `creature_template` SET `ScriptName` = 'boss_terros' WHERE `entry` = 190496;
UPDATE `creature_template` SET `ScriptName` = 'boss_primal_council' WHERE `entry` = 184982;
UPDATE `creature_template` SET `ScriptName` = 'boss_sennarth' WHERE `entry` = 187967;
UPDATE `creature_template` SET `ScriptName` = 'boss_kurog_grimtotem' WHERE `entry` = 184986;
UPDATE `creature_template` SET `ScriptName` = 'boss_dathea_ascended' WHERE `entry` = 189813;
UPDATE `creature_template` SET `ScriptName` = 'boss_broodkeeper_diurna' WHERE `entry` = 190245;
UPDATE `creature_template` SET `ScriptName` = 'boss_raszageth' WHERE `entry` = 182492;

-- Amirdrassil, the Dream's Hope (map 2549)
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2549, 0, 'instance_amirdrassil_the_dreams_hope') ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);
UPDATE `creature_template` SET `ScriptName` = 'boss_gnarlroot' WHERE `entry` = 210756;
UPDATE `creature_template` SET `ScriptName` = 'boss_igira_the_cruel' WHERE `entry` = 200926;
UPDATE `creature_template` SET `ScriptName` = 'boss_volcoross' WHERE `entry` = 208478;
UPDATE `creature_template` SET `ScriptName` = 'boss_larodar' WHERE `entry` = 205136;
UPDATE `creature_template` SET `ScriptName` = 'boss_nymue' WHERE `entry` = 206172;
UPDATE `creature_template` SET `ScriptName` = 'boss_smolderon' WHERE `entry` = 200927;
UPDATE `creature_template` SET `ScriptName` = 'boss_tindral_sageswift' WHERE `entry` = 209090;
UPDATE `creature_template` SET `ScriptName` = 'boss_fyrakk' WHERE `entry` = 200846;

-- Lost Dwarves encounter (Uldaman: Legacy of Tyr)
UPDATE `creature_template` SET `ScriptName` = 'boss_the_lost_dwarves' WHERE `entry` IN (184580, 184581, 184582);
-- Council of Dreams encounter (Amirdrassil, the Dream's Hope)
UPDATE `creature_template` SET `ScriptName` = 'boss_council_of_dreams' WHERE `entry` IN (208363, 208365, 208367);
