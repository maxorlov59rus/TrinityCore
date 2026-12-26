-- Labyrinth of Kindojan: locked room door, key keeper and unlock event.
SET NAMES utf8mb4;
UPDATE `creature_template` SET `ScriptName`='npc_labyrinth_of_kindojan_keykeeper' WHERE `entry`=273788;
DELETE FROM `gameobject_template` WHERE `entry`=900100;
CREATE TABLE `tmp_lab_door` LIKE `gameobject_template`;
INSERT INTO `tmp_lab_door` SELECT * FROM `gameobject_template` WHERE `entry`=150137;
UPDATE `tmp_lab_door` SET `entry`=900100, `name`='Запертая дверь аманийского хранилища', `ScriptName`='go_labyrinth_of_kindojan_locked_door' WHERE `entry`=150137;
INSERT INTO `gameobject_template` SELECT * FROM `tmp_lab_door`;
DROP TABLE `tmp_lab_door`;
DELETE FROM `gameobject` WHERE `guid`=4000000030001102;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`StringId`,`VerifiedBuild`) VALUES
(4000000030001102,900100,3043,16913,16913,'208',0,0,0,-1,758.6,818.0,790.3,0,0,0,0,1,120,100,0,'',NULL,69497);
