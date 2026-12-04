-- Cathedral of Eternal Night (map 1677)
-- Registers the dungeon instance script and wires the encounter NPCs to their AI scripts.

-- Instance script for map 1677
DELETE FROM `instance_template` WHERE `map` = 1677;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1677, 1220, 'instance_cathedral_of_eternal_night');

-- Encounter creatures
UPDATE `creature_template` SET `ScriptName` = 'boss_agronox' WHERE `entry` = 117193;
UPDATE `creature_template` SET `ScriptName` = 'boss_thrashbite_the_scornful' WHERE `entry` = 117194;
UPDATE `creature_template` SET `ScriptName` = 'npc_gazerax' WHERE `entry` = 118723;
UPDATE `creature_template` SET `ScriptName` = 'npc_nalasha' WHERE `entry` = 118705;
UPDATE `creature_template` SET `ScriptName` = 'boss_domatrax' WHERE `entry` = 118804;
UPDATE `creature_template` SET `ScriptName` = 'boss_mephistroth' WHERE `entry` IN (116944, 120793);
