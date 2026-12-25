SET NAMES utf8mb4;

-- Parhelion Plaza (map 2953, zone 16542): respawn point and entrance grounds
DELETE FROM `world_safe_locs` WHERE `ID` = 100211;
INSERT INTO `world_safe_locs` (`ID`, `MapID`, `LocX`, `LocY`, `LocZ`, `Facing`, `TransportSpawnId`, `Comment`) VALUES
(100211, 2953, 10930.000, -4155.000, 53.899, 0.000, NULL, '12.x Dungeon - Parhelion Plaza - Entrance (vmap ground)');

DELETE FROM `graveyard_zone` WHERE `ID` = 100211;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(100211, 16542, 'Parhelion Plaza (delve)');

UPDATE `lfg_dungeon_template`
SET `position_x` = 10930.000, `position_y` = -4155.000, `position_z` = 53.899, `orientation` = 0.000
WHERE `dungeonId` = 3018;

INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `requiredItemLevel`, `VerifiedBuild`)
SELECT 3018, 'Площадь Паргелия', 10930.000, -4155.000, 53.899, 0.000, 0, 69497
WHERE NOT EXISTS (SELECT 1 FROM (SELECT `dungeonId` FROM `lfg_dungeon_template` WHERE `dungeonId` = 3018) AS x);

-- Gladius Slaurna is spawned dynamically by hold_the_line; attach its C++ AI template
UPDATE `creature_template`
SET `ScriptName` = 'boss_gladius_slaurna'
WHERE `entry` = 246621;
