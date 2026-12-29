-- The Dreamrift (map 2939) — Химерий Неприснившийся Бог (JournalEncounter 2795 / DungeonEncounter 3306)
-- Пилотная реализация механик: InstanceScript, скрипты босса и порождений, список способностей.
SET NAMES utf8mb4;

-- InstanceScript
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (2939, 0, 'instance_the_dreamrift')
ON DUPLICATE KEY UPDATE `script` = VALUES(`script`);

-- Скрипты существ
UPDATE `creature_template` SET `ScriptName` = 'boss_chimaerus' WHERE `entry` = 256116;
UPDATE `creature_template` SET `ScriptName` = 'npc_dreamrift_swarming_shade' WHERE `entry` = 257689;
UPDATE `creature_template` SET `ScriptName` = 'npc_dreamrift_haunting_essence' WHERE `entry` = 257690;
UPDATE `creature_template` SET `ScriptName` = 'npc_dreamrift_colossal_horror' WHERE `entry` = 257691;

-- Способности существ (creature_template_spell, не более 8 записей на существо)
DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (256116, 257689, 257690, 257691);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(256116, 0, 1282001, 69497),
(256116, 1, 1258610, 69497),
(256116, 2, 1245396, 69497),
(256116, 3, 1245486, 69497),
(256116, 4, 1245406, 69497),
(256116, 5, 1246132, 69497),
(256116, 6, 1246621, 69497),
(256116, 7, 1272726, 69497),
(257689, 0, 1245727, 69497),
(257690, 0, 1245727, 69497),
(257690, 1, 1249017, 69497),
(257690, 2, 1261997, 69497),
(257691, 0, 1245727, 69497),
(257691, 1, 1249207, 69497),
(257691, 2, 1262020, 69497);

-- spell_script_names
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'spell_chimaerus_caustic_phlegm';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1246621, 'spell_chimaerus_caustic_phlegm');
