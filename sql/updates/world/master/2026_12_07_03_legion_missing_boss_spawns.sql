-- Missing boss spawns for ported Legion dungeons (from UWOW/LegionCore 7.3.5 dump, verified vs Wowhead zones)
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curHealthPct`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`) VALUES
(3530000000012000, 96028, 1456, 8040, 8040, '1,2,8,23,24', 0, 0, 0, -1, 0, 0, -3485.11, 4386.22, -5.58251, 1.41257, 86400, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(3530000000012001, 96759, 1492, 7812, 7811, '1,2,8,23', 0, 0, 0, -1, 0, 0, 2933.5, 1055.94, 512.463, 4.79965, 86400, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(3530000000012002, 98208, 1516, 7855, 7855, '8,23,2', 0, 0, 0, -1, 0, 0, 3369.45, 4805.58, 587.88, 3.13789, 86400, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(3530000000012003, 122316, 1753, 8910, 8905, '2,8,23', 0, 0, 0, -1, 0, 0, 5914.43, 10696.1, 13.7471, 3.98588, 86400, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(3530000000012004, 102387, 1544, 7996, 7996, '1,2,8,23', 0, 0, 0, -1, 0, 0, 4708.36, 4014.38, 91.8078, 3.07713, 86400, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(3530000000012005, 102446, 1544, 7996, 7996, '1,2,8,23', 0, 0, 0, -1, 0, 0, 4692, 4006.37, 115.68, 2.99538, 86400, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 0);
-- ScriptName on the actual spawned entries (code uses NPC_NEZHAR=122056, NPC_LURA=124729)
UPDATE `creature_template` SET `ScriptName` = 'boss_viceroy_nezhar' WHERE `entry` = 122056;
UPDATE `creature_template` SET `ScriptName` = 'boss_lura'           WHERE `entry` = 124729;
UPDATE `creature_template` SET `ScriptName` = ''                    WHERE `entry` IN (124309, 122314);
