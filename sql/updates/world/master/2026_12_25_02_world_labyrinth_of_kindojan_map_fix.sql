SET NAMES utf8mb4;

-- Labyrinth of Kindojan (map 3043): corrected entrance/safe location from vmap ground check
UPDATE `world_safe_locs`
SET `LocX` = 790.900, `LocY` = 1024.200, `LocZ` = 790.565, `Facing` = 0.000,
    `Comment` = '12.x Dungeon - Labyrinth of Kindojan - Entrance (vmap ground)'
WHERE `ID` = 100210;

DELETE FROM `world_safe_locs` WHERE `ID` = 100210 AND NOT EXISTS (SELECT 1 FROM (SELECT `ID` FROM `world_safe_locs` WHERE `ID` = 100210) AS x);
INSERT INTO `world_safe_locs` (`ID`, `MapID`, `LocX`, `LocY`, `LocZ`, `Facing`, `TransportSpawnId`, `Comment`)
SELECT 100210, 3043, 790.900, 1024.200, 790.565, 0.000, NULL, '12.x Dungeon - Labyrinth of Kindojan - Entrance (vmap ground)'
WHERE NOT EXISTS (SELECT 1 FROM (SELECT `ID` FROM `world_safe_locs` WHERE `ID` = 100210) AS x);

UPDATE `lfg_dungeon_template`
SET `position_x` = 790.900, `position_y` = 1024.200, `position_z` = 790.565, `orientation` = 0.000
WHERE `dungeonId` = 3242;

INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `requiredItemLevel`, `VerifiedBuild`)
SELECT 3242, 'Labyrinth of Kindojan', 790.900, 1024.200, 790.565, 0.000, 0, 69497
WHERE NOT EXISTS (SELECT 1 FROM (SELECT `dungeonId` FROM `lfg_dungeon_template` WHERE `dungeonId` = 3242) AS x);
