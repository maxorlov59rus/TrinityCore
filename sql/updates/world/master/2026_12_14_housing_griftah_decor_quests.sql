-- Griftah (Unquestionably Griftah, entry 267870) — hidden vendor of the Amani endeavour.
-- Sells three decor pieces as repeatable quest rewards:
--   HouseDecor 25128 Griftah's Torch of Rotation      (item 276312)
--   HouseDecor 15285 Griftah's Resizing Hex-Skull     (item 263875)
--   HouseDecor  1427 Griftah's Mystical Polter-Urn    (item 244344)
-- Spawn: Razorwind Shores (map 2736), next to the neighbourhood hub steward.

DELETE FROM `quest_template` WHERE `ID` IN (901001, 901002, 901003);
INSERT INTO `quest_template`
    (`ID`, `QuestType`, `ContentTuningID`, `QuestSortID`, `LogTitle`, `QuestDescription`, `QuestCompletionLog`,
     `RewardItem1`, `RewardAmount1`, `VerifiedBuild`)
VALUES
    (901001, 2, 4240, -655,
     'Griftah''s Torch of Rotation',
     'A torch that turns on its own, slowly, as if it is looking for something. Griftah insists it has never set anything important on fire.',
     'Griftah pockets the coin without counting it.',
     276312, 1, 70961),
    (901002, 2, 4240, -655,
     'Griftah''s Resizing Hex-Skull',
     'A skull that changes size whenever nobody is looking directly at it. Griftah firmly declines to name its previous owner.',
     'Griftah pockets the coin without counting it.',
     263875, 1, 70961),
    (901003, 2, 4240, -655,
     'Griftah''s Mystical Polter-Urn',
     'An urn that rattles politely when spoken to. Griftah promises, with both hands behind his back, that the contents are not missed.',
     'Griftah pockets the coin without counting it.',
     244344, 1, 70961);

DELETE FROM `quest_template_addon` WHERE `ID` IN (901001, 901002, 901003);
INSERT INTO `quest_template_addon` (`ID`, `SpecialFlags`) VALUES
    (901001, 1),
    (901002, 1),
    (901003, 1);

DELETE FROM `quest_reward_house_decor` WHERE `QuestID` IN (901001, 901002, 901003);
INSERT INTO `quest_reward_house_decor` (`QuestID`, `OrderIndex`, `HouseDecorID`, `VerifiedBuild`) VALUES
    (901001, 0, 25128, 70961),
    (901002, 0, 15285, 70961),
    (901003, 0, 1427, 70961);

DELETE FROM `creature_queststarter` WHERE `id` = 267870 AND `quest` IN (901001, 901002, 901003);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
    (267870, 901001, 70961),
    (267870, 901002, 70961),
    (267870, 901003, 70961);

DELETE FROM `creature_questender` WHERE `id` = 267870 AND `quest` IN (901001, 901002, 901003);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
    (267870, 901001, 70961),
    (267870, 901002, 70961),
    (267870, 901003, 70961);

UPDATE `creature_template` SET `npcflag` = 3 WHERE `entry` = 267870;

DELETE FROM `creature` WHERE `guid` = 90101401;
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`
    , `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`
    , `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`
    , `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
    (90101401, 267870, 2736, 0, 0, 0, 0, 0, 0,
     -1, 0, 0, 1723.0, 101.0, 102.283, 0.483991,
     120, 0, 0, NULL, 0, NULL,
     NULL, NULL, NULL, '', NULL, 70961);
