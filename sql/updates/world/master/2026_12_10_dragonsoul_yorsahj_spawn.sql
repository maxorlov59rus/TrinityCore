-- Dragon Soul: Yor'sahj the Unsleeping (55312) spawn and script binding.
-- Position is a first estimate inside the Maw of Shu'ma, north of Warlord Zon'ozz;
-- refine in game with .gps if the boss is not standing on the platform.
UPDATE `creature_template` SET `ScriptName` = 'boss_yorsahj' WHERE `entry` = 55312;

DELETE FROM `creature` WHERE `guid` = 370902;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
(370902, 55312, 967, 0, 0, '3,4,5,6,7', 0, 0, 0, -1, 0, 0, -2160.0, -2300.0, 82.0, 3.14, 7200, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0);
