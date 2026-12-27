-- Exile's Reach: restore campaign presentation with missing tutorial tracking quests (#32197)
-- Tracking quests completed by intro spells; quest query data unavailable, titles left empty.

DELETE FROM `quest_template` WHERE `ID` IN (54927,54937,58418);
INSERT INTO `quest_template` (`ID`, `QuestType`, `Flags`, `LogTitle`, `VerifiedBuild`) VALUES
(54927, 2, 1024, '', -1), -- Spell 290903, effect 2
(54937, 2, 1024, '', -1), -- Spell 290903, effect 5
(58418, 2, 1024, '', -1); -- Spell 295600, effect 2