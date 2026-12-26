-- Labyrinth of Kindo'jan: restore quest chain links and remove duplicate Den'zara spawns.
SET NAMES utf8mb4;

UPDATE `quest_template` SET `RewardNextQuest` = 98833 WHERE `ID` = 98832;
UPDATE `quest_template` SET `RewardNextQuest` = 98834 WHERE `ID` = 98833;
UPDATE `quest_template` SET `RewardNextQuest` = 98836 WHERE `ID` = 98834;

INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(274915, 98832, 71586),
(248567, 98833, 71586),
(248567, 98834, 71586),
(248567, 98836, 71586)
ON DUPLICATE KEY UPDATE `VerifiedBuild` = VALUES(`VerifiedBuild`);

INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(248567, 98832, 71586),
(248567, 98833, 71586),
(248567, 98834, 71586),
(265173, 98836, 71586),
(277031, 98836, 71586)
ON DUPLICATE KEY UPDATE `VerifiedBuild` = VALUES(`VerifiedBuild`);

DELETE FROM `creature`
WHERE `id` = 266742 AND `map` = 3043
  AND `guid` IN (3532000000010478, 3532000000010479, 3532000000010480);
