-- Issue 31134: quest 25724 "Frostmane Aggression" had no objectives at all,
-- so the kill credit never completed and the quest could not be turned in.
-- Objectives per Wowhead: kill 5 Frostmane Seers and 7 Frostmane Snowstriders on Shimmer Ridge.
-- Creature entries confirmed as spawned in Dun Morogh: 41121 (Frostmane Seer), 41122 (Frostmane Snowstrider).

DELETE FROM `quest_objectives` WHERE `QuestID` = 25724;

INSERT INTO `quest_objectives` (`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `ConditionalAmount`, `Flags`, `Flags2`, `ProgressBarWeight`, `ParentObjectiveID`, `Visible`, `Description`, `VerifiedBuild`)
SELECT MAX(`ID`) + 1, 25724, 0, 0, 0, 41121, 5, 0, 0, 0, 0, 0, 1, 'Frostmane Seer slain', 69814 FROM `quest_objectives`;

INSERT INTO `quest_objectives` (`ID`, `QuestID`, `Type`, `Order`, `StorageIndex`, `ObjectID`, `Amount`, `ConditionalAmount`, `Flags`, `Flags2`, `ProgressBarWeight`, `ParentObjectiveID`, `Visible`, `Description`, `VerifiedBuild`)
SELECT MAX(`ID`) + 1, 25724, 0, 1, 1, 41122, 7, 0, 0, 0, 0, 0, 1, 'Frostmane Snowstrider slain', 69814 FROM `quest_objectives`;
