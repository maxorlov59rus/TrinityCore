SET NAMES utf8mb4;

-- Labyrinth of Kindojan: assign C++ AI scripts introduced with the content implementation

UPDATE `creature_template` SET `ScriptName` = 'npc_labyrinth_of_kindojan_boss'
WHERE `entry` IN (264183, 262930, 264203, 273713, 272655, 274331, 274554, 275050, 269822, 275274);

UPDATE `creature_template` SET `ScriptName` = 'npc_labyrinth_of_kindojan_npc'
WHERE `entry` IN (263876, 263877, 263898, 268094, 268152, 268157, 268237, 269188, 270594, 273788, 271605, 271711, 271714, 262907, 262908, 262923, 262933, 264919, 265703, 265738, 265826);

UPDATE `creature_template` SET `ScriptName` = 'npc_labyrinth_of_kindojan_quest'
WHERE `entry` IN (274915, 273571, 273203, 277031, 265173, 248567, 264886);

DELETE FROM `creature_template_spell` WHERE `CreatureID` = 266500;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(266500, 0, 1303494, 69497),
(266500, 1, 1298444, 69497),
(266500, 2, 1298656, 69497),
(266500, 3, 1299117, 69497),
(266500, 4, 1301203, 69497),
(266500, 5, 1300374, 69497),
(266500, 6, 1304837, 69497),
(266500, 7, 1304641, 69497);
