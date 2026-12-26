-- Labyrinth of Kindojan: hexmask objects and lore objects.
SET NAMES utf8mb4;
UPDATE `gameobject_template` SET `ScriptName`='go_labyrinth_of_kindojan_hexmask' WHERE `entry`=693662;
UPDATE `gameobject_template` SET `ScriptName`='go_labyrinth_of_kindojan_lore_object' WHERE `entry` IN (649469,667550,693668);
DELETE FROM `gameobject` WHERE `guid`=4000000030000909;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`StringId`,`VerifiedBuild`) VALUES
(4000000030000909,693662,3043,16913,16913,'208',0,0,0,-1,773.657,850.416,791.059,0,0,0,0,1,120,100,1,'',NULL,69497);
