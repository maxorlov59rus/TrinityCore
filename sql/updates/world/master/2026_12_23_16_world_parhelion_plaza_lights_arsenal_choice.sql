-- Light's Arsenal (86848): class-specific reward choice through PlayerChoice
-- Clears the 6-slot standard quest reward so the choice is granted by the quest script.

DELETE FROM `playerchoice_response_reward_item` WHERE `ChoiceId` = 86848;
DELETE FROM `playerchoice_response_reward` WHERE `ChoiceId` = 86848;
DELETE FROM `playerchoice_response` WHERE `ChoiceId` = 86848;
DELETE FROM `playerchoice_locale` WHERE `ChoiceId` = 86848;
DELETE FROM `playerchoice_response_locale` WHERE `ChoiceId` = 86848;
DELETE FROM `playerchoice` WHERE `ChoiceId` = 86848;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 36 AND `SourceGroup` = 86848;

UPDATE `quest_template`
SET `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0,
    `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0,
    `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0,
    `RewardChoiceItemID4` = 0, `RewardChoiceItemQuantity4` = 0,
    `RewardChoiceItemID5` = 0, `RewardChoiceItemQuantity5` = 0,
    `RewardChoiceItemID6` = 0, `RewardChoiceItemQuantity6` = 0
WHERE `ID` = 86848;

INSERT INTO `quest_template_addon` (`ID`, `ScriptName`) VALUES (86848, 'quest_lights_arsenal')
ON DUPLICATE KEY UPDATE `ScriptName` = 'quest_lights_arsenal';

INSERT INTO `playerchoice`
(`ChoiceId`, `UiTextureKitId`, `SoundKitId`, `CloseSoundKitId`, `Duration`, `PendingChoiceText`, `Question`,
 `HideWarboardHeader`, `KeepOpenAfterChoice`, `ShowChoicesAsList`, `RequiresSelection`, `ShowChoicesAsGrid`,
 `HideAnswerArt`, `ShowChoicesAsColumns`, `MaxResponses`, `ScriptName`, `InfiniteRange`, `VerifiedBuild`)
VALUES
(86848, 0, 0, 0, NULL, '', 'Арсенал Света: выберите награду', 0, 0, 1, 1, 0, 0, 0, NULL, 'playerchoice_lights_arsenal', 0, 69497);

INSERT INTO `playerchoice_response`
(`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Flags`, `WidgetSetID`, `UiTextureAtlasElementID`,
 `SoundKitID`, `GroupID`, `UiTextureKitID`, `Header`, `SubHeader`, `ButtonTooltip`, `Answer`, `Description`,
 `Confirmation`, `RewardQuestID`, `VerifiedBuild`)
VALUES
(86848, 251250, 0, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Hacker', '', '', 'Выбрать', 'Recovered Sanctum Hacker', '', NULL, 69497),
(86848, 251251, 1, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Hatchet', '', '', 'Выбрать', 'Recovered Sanctum Hatchet', '', NULL, 69497),
(86848, 251252, 2, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Axe', '', '', 'Выбрать', 'Recovered Sanctum Axe', '', NULL, 69497),
(86848, 251253, 3, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Rapier', '', '', 'Выбрать', 'Recovered Sanctum Rapier', '', NULL, 69497),
(86848, 251254, 4, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Sword', '', '', 'Выбрать', 'Recovered Sanctum Sword', '', NULL, 69497),
(86848, 251255, 5, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Greatsword', '', '', 'Выбрать', 'Recovered Sanctum Greatsword', '', NULL, 69497),
(86848, 251256, 6, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Blade', '', '', 'Выбрать', 'Recovered Sanctum Blade', '', NULL, 69497),
(86848, 251257, 7, 0, 0, 0, 0, 0, 0, 0, 'Sanctum Stave', '', '', 'Выбрать', 'Sanctum Stave', '', NULL, 69497),
(86848, 251258, 8, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Pole', '', '', 'Выбрать', 'Recovered Sanctum Pole', '', NULL, 69497),
(86848, 251259, 9, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Bow', '', '', 'Выбрать', 'Recovered Sanctum Bow', '', NULL, 69497),
(86848, 251260, 10, 0, 0, 0, 0, 0, 0, 0, 'Recovered Sanctum Dirk', '', '', 'Выбрать', 'Recovered Sanctum Dirk', '', NULL, 69497);

INSERT INTO `playerchoice_response_reward`
(`ChoiceId`, `ResponseId`, `TitleId`, `PackageId`, `SkillLineId`, `SkillPointCount`, `ArenaPointCount`,
 `HonorPointCount`, `Money`, `Xp`, `VerifiedBuild`)
SELECT 86848, ResponseId, 0, 0, 0, 0, 0, 0, 0, 0, 69497
FROM `playerchoice_response` WHERE `ChoiceId` = 86848;

INSERT INTO `playerchoice_response_reward_item`
(`ChoiceId`, `ResponseId`, `Index`, `ItemId`, `BonusListIDs`, `Quantity`, `VerifiedBuild`)
SELECT 86848, ResponseId, 0, ResponseId, NULL, 1, 69497
FROM `playerchoice_response` WHERE `ChoiceId` = 86848;

-- Class visibility for the choice UI (ConditionType 15 = CONDITION_CLASS)
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
 `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`,
 `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(36, 86848, 251250, 0, 0, 15, 0, 8, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Rogue'),
(36, 86848, 251250, 0, 1, 15, 0, 64, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Shaman'),
(36, 86848, 251250, 0, 2, 15, 0, 512, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Monk'),
(36, 86848, 251250, 0, 3, 15, 0, 2048, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Demon Hunter'),
(36, 86848, 251251, 0, 0, 15, 0, 2, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Paladin'),
(36, 86848, 251251, 0, 1, 15, 0, 64, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Shaman'),
(36, 86848, 251251, 0, 2, 15, 0, 512, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Monk'),
(36, 86848, 251251, 0, 3, 15, 0, 4096, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Evoker'),
(36, 86848, 251251, 0, 4, 15, 0, 2048, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Demon Hunter'),
(36, 86848, 251252, 0, 0, 15, 0, 1, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Warrior'),
(36, 86848, 251252, 0, 1, 15, 0, 2, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Paladin'),
(36, 86848, 251252, 0, 2, 15, 0, 32, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Death Knight'),
(36, 86848, 251253, 0, 0, 15, 0, 1, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Warrior'),
(36, 86848, 251253, 0, 1, 15, 0, 2, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Paladin'),
(36, 86848, 251253, 0, 2, 15, 0, 32, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Death Knight'),
(36, 86848, 251254, 0, 0, 15, 0, 8, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Rogue'),
(36, 86848, 251254, 0, 1, 15, 0, 512, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Monk'),
(36, 86848, 251254, 0, 2, 15, 0, 2048, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Demon Hunter'),
(36, 86848, 251255, 0, 0, 15, 0, 1, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Warrior'),
(36, 86848, 251255, 0, 1, 15, 0, 2, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Paladin'),
(36, 86848, 251255, 0, 2, 15, 0, 32, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Death Knight'),
(36, 86848, 251257, 0, 0, 15, 0, 128, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Mage'),
(36, 86848, 251257, 0, 1, 15, 0, 16, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Priest'),
(36, 86848, 251257, 0, 2, 15, 0, 256, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Warlock'),
(36, 86848, 251258, 0, 0, 15, 0, 1024, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Druid'),
(36, 86848, 251258, 0, 1, 15, 0, 4, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Hunter'),
(36, 86848, 251258, 0, 2, 15, 0, 512, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Monk'),
(36, 86848, 251259, 0, 0, 15, 0, 4, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Hunter'),
(36, 86848, 251260, 0, 0, 15, 0, 8, 0, 0, '', 0, 0, 0, '', 'Light\'s Arsenal - Rogue');
