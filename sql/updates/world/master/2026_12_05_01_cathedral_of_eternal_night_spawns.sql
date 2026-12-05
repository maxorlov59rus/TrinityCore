-- Cathedral of Eternal Night (map 1677): boss spawns from KyrianCORE 9.2 repack
-- Coordinates taken from devovh/Shadowlands_DB world.sql (creature table).

DELETE FROM `creature` WHERE `guid` IN (400387084, 400387216, 400387297, 400387308, 400387319, 400387356, 400387107);
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`,
 `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`,
 `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
(400387084, 117193, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -523.396, 2468.08, 389.233, 1.52392, 86400, 0, 0, 100, 0, '', NULL, 0),
(400387216, 118723, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -532.721, 2559.65, 439.568, 2.53013, 7200, 0, 0, 100, 0, '', NULL, 0),
(400387297, 117194, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -532.349, 2527.38, 439.781, 2.79075, 86400, 0, 0, 100, 0, '', NULL, 0),
(400387308, 118705, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -552.226, 2525.87, 489.945, 6.2694, 7200, 0, 0, 100, 0, '', NULL, 0),
(400387319, 118804, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -518.55, 2525.01, 534.026, 3.25493, 86400, 0, 0, 100, 0, '', NULL, 0),
(400387356, 116944, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -518.029, 2525.43, 534.655, 3.23503, 86400, 0, 0, 100, 0, '', NULL, 0),
(400387107, 120793, 1677, 8527, 8527, '0', 0, NULL, NULL, -1, 0, 0,
 -558.073, 2525.43, 321.779, 3.09341, 7200, 0, 0, 100, 0, '', NULL, 0);
