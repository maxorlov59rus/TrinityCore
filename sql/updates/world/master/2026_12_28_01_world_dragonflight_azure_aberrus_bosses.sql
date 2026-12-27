-- Dragonflight Azure Vault and Aberrus remaining boss scripts
SET NAMES utf8mb4;

UPDATE `creature_template` SET `ScriptName` = 'boss_the_amalgamation_chamber' WHERE `entry` = 201934;
UPDATE `creature_template` SET `ScriptName` = 'boss_the_forgotten_experiments' WHERE `entry` = 200912;
UPDATE `creature_template` SET `ScriptName` = 'boss_the_forgotten_experiments' WHERE `entry` = 200913;
UPDATE `creature_template` SET `ScriptName` = 'boss_the_forgotten_experiments' WHERE `entry` = 200918;
UPDATE `creature_template` SET `ScriptName` = 'boss_assault_of_the_zaqali' WHERE `entry` = 199659;
UPDATE `creature_template` SET `ScriptName` = 'boss_rashok_the_elder' WHERE `entry` = 201320;
UPDATE `creature_template` SET `ScriptName` = 'boss_zskarn_the_vigilant_steward' WHERE `entry` = 202637;
UPDATE `creature_template` SET `ScriptName` = 'boss_magmorax' WHERE `entry` = 201579;
UPDATE `creature_template` SET `ScriptName` = 'boss_echo_of_neltharion' WHERE `entry` = 204223;
UPDATE `creature_template` SET `ScriptName` = 'boss_scalecommander_sarkareth' WHERE `entry` = 205319;
UPDATE `creature_template` SET `ScriptName` = 'boss_azureblade' WHERE `entry` = 186739;
UPDATE `creature_template` SET `ScriptName` = 'boss_umbrelskul' WHERE `entry` = 186738;
-- The Amalgamation Chamber: Eternal Blaze and Essence of Shadow
UPDATE `creature_template` SET `ScriptName` = 'boss_the_amalgamation_chamber' WHERE `entry` IN (201773, 201774);
