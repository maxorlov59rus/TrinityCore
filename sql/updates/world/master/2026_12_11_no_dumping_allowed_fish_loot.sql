-- Issue 29021: quest 26556 "No Dumping Allowed" - Toxic Puddlefish (58945) could not be fished up
-- and the quest reward Bag of Shiny Things (67414) had no loot.
-- Ported from the SQL in the issue, rewritten with explicit column names (item_loot_template has no Reference column).

DELETE FROM `reference_loot_template` WHERE `Entry` = 11002 AND `Item` = 58945;
INSERT INTO `reference_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(11002, 0, 58945, 50, 1, 1, 1, 1, 1, 'Toxic Puddlefish');

DELETE FROM `item_loot_template` WHERE `Entry` = 67414;
INSERT INTO `item_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(67414, 0, 6532, 41, 0, 1, 1, 1, 1, ''),
(67414, 0, 8827, 14, 0, 1, 1, 1, 1, ''),
(67414, 0, 3820, 14, 0, 1, 1, 1, 1, ''),
(67414, 0, 2459, 14, 0, 1, 1, 1, 1, ''),
(67414, 0, 6372, 14, 0, 1, 1, 1, 1, ''),
(67414, 0, 67408, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67406, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67397, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67398, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67405, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67411, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67409, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67404, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67402, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67412, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67403, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67400, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67391, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67385, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67388, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67399, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67401, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67407, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67386, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 67410, 5, 0, 1, 1, 1, 1, ''),
(67414, 0, 929, 2, 0, 1, 1, 1, 1, ''),
(67414, 0, 34109, 1.1, 0, 1, 1, 1, 1, ''),
(67414, 0, 34834, 1.1, 0, 1, 1, 1, 1, ''),
(67414, 0, 44983, 1.1, 0, 1, 1, 1, 1, ''),
(67414, 0, 33820, 1.1, 0, 1, 1, 1, 1, ''),
(67414, 0, 45991, 0.5, 0, 1, 1, 1, 1, ''),
(67414, 0, 45992, 0.5, 0, 1, 1, 1, 1, '');
