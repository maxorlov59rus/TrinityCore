-- Dragon Soul: Warlord Zon'ozz (55308) spawn and script binding.
-- Position estimated from Wowhead zone coordinates (50.9, 53.0) by linear fit
-- against the known Morchok spawn (-1981.03, -2409.3, 69.1363) and the trash pack
-- centroid around (-2174.7, -2360.0), which shares the same terrain level.
UPDATE `creature_template` SET `ScriptName` = 'boss_warlord_zonozz' WHERE `entry` = 55308;

DELETE FROM `creature` WHERE `guid` = 370900;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
(370900, 55308, 967, 0, 0, '3,4,5,6,7', 0, 0, 0, -1, 0, 0, -2160.0, -2360.0, 81.3, 3.14, 7200, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0);
