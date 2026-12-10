-- Morchok (55265) drops nothing because LootID was never set for Dragon Soul.
-- Wire the loot table so the boss at least drops the Fungal Heart item the client knows.
UPDATE `creature_template_difficulty` SET `LootID` = 55265 WHERE `Entry` = 55265;

DELETE FROM `creature_loot_template` WHERE `Entry` = 55265;
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(55265, 0, 78382, 100, 0, 1, 0, 1, 1, 'Morchok - Petrified Fungal Heart');
