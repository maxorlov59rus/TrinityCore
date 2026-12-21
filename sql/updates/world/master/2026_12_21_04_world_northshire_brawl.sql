-- Northshire brawl: Stormwind Infantry (49869) vs Blackrock Battle Worg (49871), Brother Paxton (951)

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` = 951;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` = 49869;
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '', `faction` = 14 WHERE `entry` = 49871;

UPDATE `creature_template_difficulty` SET `StaticFlags3` = `StaticFlags3` | 0x00040000 WHERE `Entry` = 951;

DELETE FROM `creature_template_sparring` WHERE `Entry` IN (49869, 49871);
INSERT INTO `creature_template_sparring` (`Entry`, `NoNPCDamageBelowHealthPct`) VALUES
(49869, 85),
(49871, 85);

UPDATE `creature` SET `movementType` = 2 WHERE `guid` = 279895;
DELETE FROM `creature_addon` WHERE `guid` = 279895;
INSERT INTO `creature_addon` (`guid`, `PathId`) VALUES
(279895, 951001);

DELETE FROM `waypoint_path_node` WHERE `PathId` = 951001;
DELETE FROM `waypoint_path` WHERE `PathId` = 951001;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(951001, 0, 0, NULL, 'Brother Paxton - Northshire patrol');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(951001, 1, -8807.43, -163.302, 81.7143, NULL, 0),
(951001, 2, -8811.47, -151.259, 82.6853, NULL, 0),
(951001, 3, -8821.14, -143.156, 81.0599, NULL, 0),
(951001, 4, -8814.29, -157.297, 81.6672, NULL, 0);
