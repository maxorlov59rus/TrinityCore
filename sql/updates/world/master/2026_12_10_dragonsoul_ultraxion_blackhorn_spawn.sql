-- Dragon Soul: Ultraxion (55294) and Warmaster Blackhorn (56427) spawns and script bindings.
-- Positions are first estimates; refine in game with .gps.
UPDATE `creature_template` SET `ScriptName` = 'boss_ultraxion' WHERE `entry` = 55294;
UPDATE `creature_template` SET `ScriptName` = 'boss_warmaster_blackhorn' WHERE `entry` = 56427;

DELETE FROM `creature` WHERE `guid` IN (370903, 370904);
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
(370903, 55294, 967, 0, 0, '3,4,5,6,7', 0, 0, 0, -1, 0, 0, -2160.0, -2250.0, 90.0, 3.14, 7200, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(370904, 56427, 967, 0, 0, '3,4,5,6,7', 0, 0, 0, -1, 0, 0, -1793.59, -2388.05, 341.4, 3.14, 7200, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0);
