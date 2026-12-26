-- Quest 86852 Light's Last Stand: hostile Imperatus and Lady Liadrin ritual starter.
SET NAMES utf8mb4;

UPDATE `creature_template` SET `faction`=16 WHERE `entry`=244088;

UPDATE `creature_template` SET `npcflag`=3, `ScriptName`='npc_lady_liadrin_sunwell' WHERE `entry`=241068;

DELETE FROM `creature` WHERE `guid`=3532000000016346;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curHealthPct`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`) VALUES
(3532000000016346,241068,2858,0,0,'0',0,0,0,-1,0,0,10899,-4621,38,0,120,0,0,100,0,NULL,NULL,NULL,NULL,'',NULL,69497);

DELETE FROM `creature_questender` WHERE `id`=241068 AND `quest`=86852;
INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (241068,86852,69497);
