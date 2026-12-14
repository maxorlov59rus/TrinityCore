-- Amani endeavour chain: "One Neighbor's Junk is Another Troll's Treasure" (95387)
-- and the eleven item turn-in quests (95576..95597).
-- Quest data itself comes from DB2; this file only wires NPCs, spawns and repeatability.

DELETE FROM `creature_questender` WHERE `quest` IN (95576,95583,95584,95585,95587,95589,95590,95592,95593,95595,95597);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
    (254687, 95590, 70961), (255104, 95590, 70961),
    (255520, 95589, 70961), (232363, 95589, 70961), (255519, 95589, 70961), (232360, 95589, 70961),
    (255222, 95584, 70961), (255325, 95584, 70961),
    (233708, 95585, 70961), (233062, 95585, 70961), (249848, 95585, 70961), (254688, 95585, 70961),
    (233063, 95585, 70961), (249850, 95585, 70961), (256078, 95585, 70961), (247985, 95585, 70961),
    (248854, 95587, 70961), (249305, 95587, 70961), (253596, 95587, 70961),
    (262021, 95597, 70961), (261942, 95597, 70961),
    (255297, 95576, 70961), (255213, 95576, 70961),
    (240345, 95592, 70961), (255644, 95592, 70961),
    (255301, 95583, 70961), (255221, 95583, 70961),
    (240465, 95595, 70961), (256750, 95595, 70961),
    (257168, 95593, 70961);

DELETE FROM `creature_queststarter` WHERE `id` = 267870 AND `quest` = 95387;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
    (267870, 95387, 70961);

DELETE FROM `creature_questender` WHERE `id` = 267870 AND `quest` = 95387;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
    (267870, 95387, 70961);

DELETE FROM `quest_template_addon` WHERE `ID` = 95387;
INSERT INTO `quest_template_addon` (`ID`, `SpecialFlags`) VALUES
    (95387, 1);

-- Missing endeavour NPCs in Razorwind Shores (map 2736)
DELETE FROM `creature` WHERE `guid` IN (90101402,90101403,90101404,90101405);
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`
    , `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`
    , `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`
    , `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
    (90101402, 262021, 2736, 0, 0, 0, 0, 0, 0, -1, 0, 0, 1710.0, 190.0, 100.5, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101403, 240345, 2736, 0, 0, 0, 0, 0, 0, -1, 0, 0, 1735.0, 222.0, 101.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101404, 257168, 2736, 0, 0, 0, 0, 0, 0, -1, 0, 0, 1755.0, 199.0, 104.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101405, 255222, 2736, 0, 0, 0, 0, 0, 0, -1, 0, 0, 1700.0, 148.0, 102.5, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961);

-- Missing endeavour NPCs in Founder's Point (map 2735) and Griftah's Alliance copy
DELETE FROM `creature` WHERE `guid` IN (90101406,90101407,90101408,90101409,90101410,90101411,90101412);
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`
    , `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`
    , `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`
    , `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
    (90101406, 255222, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3350.0, 60.0, 101.5, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101407, 261942, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3390.0, 70.0, 100.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101408, 255213, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3360.0, 85.0, 100.5, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101409, 255644, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3305.0, 40.0, 102.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101410, 256750, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3395.0, 110.0, 99.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101411, 257168, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3310.0, 95.0, 101.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961),
    (90101412, 267870, 2735, 0, 0, 0, 0, 0, 0, -1, 0, 0, 3355.0, 30.0, 99.0, 0.0, 120, 0, 0, NULL, 0, NULL, NULL, NULL, NULL, '', NULL, 70961);
