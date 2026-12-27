-- Suramar / Dalaran Khadgar chain 39985-39987: scripts and missing NPC spawns
-- Sources: world 12.1.7 (creature_template) and LegionCore_world_2020_04_25.sql (positions)
UPDATE `creature_template` SET `ScriptName`='npc_archmage_khadgar_90417' WHERE `entry`=90417 AND `ScriptName`='';
UPDATE `creature_template` SET `ScriptName`='npc_arcane_anomaly_98266' WHERE `entry`=98266 AND `ScriptName`='';

SET @suramar_guid1 := (SELECT COALESCE(MAX(`guid`), 0) + 1 FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`)
SELECT @suramar_guid1, 90417, 1220, 7502, 7502, '0', 0, NULL, NULL, -1, 0, 0, -848.462, 4638.85, 749.63, 4.53523, 300, 0.0, 0, 0, 0, 0, 0, '', NULL, 69497
FROM DUAL WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=90417);

SET @suramar_guid2 := (SELECT COALESCE(MAX(`guid`), 0) + 1 FROM `creature`);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`)
SELECT @suramar_guid2, 98266, 1220, 7502, 7502, '0', 0, NULL, NULL, -1, 0, 0, -851.243, 4631.83, 749.722, 1.47577, 300, 0.0, 0, 0, 0, 0, 0, '', NULL, 69497
FROM DUAL WHERE NOT EXISTS (SELECT 1 FROM `creature` WHERE `id`=98266);
