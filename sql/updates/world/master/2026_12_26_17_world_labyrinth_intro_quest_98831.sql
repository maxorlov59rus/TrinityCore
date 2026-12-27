-- Недостающий вводный квест Лабиринта Киндо'джана (AdventureJournal 922 -> QuestID 98831).
-- Цель: встретиться с Валирой Сангвинар (274915) у входа в Лабиринт.
-- После завершения открывает существующий квест 98832 у того же NPC.

DROP TEMPORARY TABLE IF EXISTS `tmp_quest_98831`;
CREATE TEMPORARY TABLE `tmp_quest_98831` AS SELECT * FROM `quest_template` WHERE `ID` = 98832;

UPDATE `tmp_quest_98831` SET
    `ID` = 98831,
    `LogTitle` = 'Лабиринт',
    `LogDescription` = 'Встретьтесь с Валирой Сангвинар у входа в Лабиринт Киндо''джана.',
    `QuestDescription` = 'Встретьтесь с Валирой Сангвинар у входа в Лабиринт Киндо''джана в лесах Вечной Песни.',
    `QuestCompletionLog` = 'Встретьтесь с Валирой Сангвинар у входа в Лабиринт Киндо''джана.',
    `RewardNextQuest` = 0,
    `RewardCurrencyID1` = 0,
    `RewardCurrencyQty1` = 0,
    `RewardCurrencyID2` = 0,
    `RewardCurrencyQty2` = 0,
    `RewardXPDifficulty` = 0,
    `RewardMoneyDifficulty` = 0,
    `VerifiedBuild` = 71586;

DELETE FROM `quest_template` WHERE `ID` = 98831;
INSERT IGNORE INTO `quest_template` SELECT * FROM `tmp_quest_98831`;
DROP TEMPORARY TABLE `tmp_quest_98831`;

DELETE FROM `quest_objectives` WHERE `QuestID` = 98831;
SET @obj := (SELECT COALESCE(MAX(`ID`), 0) + 1 FROM `quest_objectives`);
INSERT IGNORE INTO `quest_objectives`
(`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `ConditionalAmount`, `Flags`, `Flags2`, `ProgressBarWeight`, `ParentObjectiveID`, `Visible`, `Description`, `VerifiedBuild`)
VALUES
(@obj, 98831, 3, 0, 0, 274915, 1, 0, 0, 0, 0, 0, 1, 'Valira Sanguinar met', 71586);

DELETE FROM `quest_template_addon` WHERE `ID` IN (98831, 98832);
INSERT IGNORE INTO `quest_template_addon` (`ID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`) VALUES
(98831, 0,     98832, 0),
(98832, 98831, 0,     0);

DELETE FROM `creature_questender` WHERE `quest` = 98831;
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES (274915, 98831, 71586);
