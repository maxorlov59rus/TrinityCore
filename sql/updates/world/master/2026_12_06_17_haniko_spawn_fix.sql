/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 */

-- Fix Haniko (196264) zero-coordinate spawn on the Waking Shores (map 2022)
-- and add the quest kill-credit target (196292) used by quest 70851.

SET @HANIKO_GUID := 91890014;
SET @CREDIT_GUID := 91890015;
SET @HX := 1979.8;
SET @HY := -1213.2;

-- Existing placeholder spawn of Haniko sits at (0,0,0) - move it to a real position.
UPDATE `creature`
SET `zoneId` = 13644, `areaId` = 13644,
    `position_x` = @HX, `position_y` = @HY, `position_z` = 71.66,
    `orientation` = 0.0,
    `spawntimesecs` = 120, `curHealthPct` = 100
WHERE `guid` = 91890011;

-- Kill credit target "Get Haniko's Advice" (196292) next to Haniko.
DELETE FROM `creature` WHERE `guid` = @CREDIT_GUID;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`,
 `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`,
 `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
(@CREDIT_GUID, 196292, 2022, 13644, 13644, '0', 0, 0, 0,
 0, 0, 0, @HX + 1.5, @HY, 71.66, 0.0,
 120, 0, 0, 100, 0, 0,
 2, 0, 0, '', 0, 0);
