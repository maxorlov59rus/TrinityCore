-- Dragon Soul: Hagara the Stormbinder (55689) spawn and script binding.
-- Position estimated from Wowhead zone coordinates (52.7, 52.0) via linear fit against
-- the Morchok spawn (-1981.03, -2409.3) and the trash pack centroid (-2174.7, -2360.0).
UPDATE `creature_template` SET `ScriptName` = 'boss_hagara' WHERE `entry` = 55689;

DELETE FROM `creature` WHERE `guid` = 370901;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
(370901, 55689, 967, 0, 0, '3,4,5,6,7', 0, 0, 0, -1, 0, 0, -2400.0, -2356.5, 80.0, 3.14, 7200, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0);
