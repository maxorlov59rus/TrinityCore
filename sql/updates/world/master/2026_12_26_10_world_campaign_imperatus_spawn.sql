-- Campaign quest 86852: spawn Imperatus 244088 at confirmed quest_poi point (map 2858).
SET NAMES utf8mb4;
DELETE FROM `creature` WHERE `guid`=3532000000016345;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curHealthPct`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`) VALUES
(3532000000016345,244088,2858,0,0,'0',0,0,0,-1,0,0,11085,-4619,34,0,120,0,0,100,0,NULL,NULL,NULL,NULL,'',NULL,69497);
