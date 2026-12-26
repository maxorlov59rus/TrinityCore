-- Labyrinth of Kindojan: inner chests and loot in the locked room.
SET NAMES utf8mb4;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 4000000030001103 AND 4000000030001106;
INSERT INTO `gameobject` (guid,id,map,zoneId,areaId,spawnDifficulties,phaseUseFlags,PhaseId,PhaseGroup,terrainSwapMap,position_x,position_y,position_z,orientation,rotation0,rotation1,rotation2,rotation3,spawntimesecs,animprogress,state,ScriptName,StringId,VerifiedBuild) VALUES
(4000000030001103,584518,3043,16913,16913,'208',0,0,0,-1,761.0,816.0,790.3,0,0,0,0,1,86400,100,1,'',NULL,69497),
(4000000030001104,673144,3043,16913,16913,'208',0,0,0,-1,761.0,820.0,790.3,0,0,0,0,1,86400,100,1,'',NULL,69497),
(4000000030001105,654950,3043,16913,16913,'208',0,0,0,-1,763.0,818.0,790.3,0,0,0,0,1,86400,100,1,'',NULL,69497),
(4000000030001106,696116,3043,16913,16913,'208',0,0,0,-1,763.0,820.5,790.3,0,0,0,0,1,86400,100,1,'',NULL,69497);
