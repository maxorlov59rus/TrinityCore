-- Morchok (55265) loot, Raid Finder item versions with IDs confirmed by the client.
UPDATE `creature_template_difficulty` SET `LootID` = 55265 WHERE `Entry` = 55265;

DELETE FROM `creature_loot_template` WHERE `Entry` = 55265;

-- Boss-specific drops: one piece per kill
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(55265, 0, 78382, 0, 0, 1, 1, 1, 1, 'Morchok - Petrified Fungal Heart'),
(55265, 0, 78376, 0, 0, 1, 1, 1, 1, 'Morchok - Sporebeard Gauntlets'),
(55265, 0, 78375, 0, 0, 1, 1, 1, 1, 'Morchok - Underdweller''s Spaulders'),
(55265, 0, 78377, 0, 0, 1, 1, 1, 1, 'Morchok - Rockhide Bracers'),
(55265, 0, 78381, 0, 0, 1, 1, 1, 1, 'Morchok - Mosswrought Shoulderguards'),
(55265, 0, 78378, 0, 0, 1, 1, 1, 1, 'Morchok - Brackenshell Shoulderplates'),
(55265, 0, 78384, 0, 0, 1, 1, 1, 1, 'Morchok - Mycosynth Wristguards'),
(55265, 0, 78380, 0, 0, 1, 1, 1, 1, 'Morchok - Robe of Glowing Stone'),
(55265, 0, 78385, 0, 0, 1, 1, 1, 1, 'Morchok - Girdle of Shattered Stone'),
(55265, 0, 78386, 0, 0, 1, 1, 1, 1, 'Morchok - Pillarfoot Greaves'),
(55265, 0, 78379, 0, 0, 1, 1, 1, 1, 'Morchok - Hand of Morchok');

-- Shared armor tokens
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(55265, 0, 78869, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Crown of the Corrupted Vanquisher'),
(55265, 0, 78868, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Crown of the Corrupted Conqueror'),
(55265, 0, 78862, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Chest of the Corrupted Conqueror'),
(55265, 0, 78875, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Shoulders of the Corrupted Vanquisher'),
(55265, 0, 78874, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Shoulders of the Corrupted Conqueror'),
(55265, 0, 78872, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Leggings of the Corrupted Vanquisher'),
(55265, 0, 78871, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Leggings of the Corrupted Conqueror'),
(55265, 0, 78865, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Gauntlets of the Corrupted Conqueror'),
(55265, 0, 78870, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Crown of the Corrupted Protector'),
(55265, 0, 78863, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Chest of the Corrupted Vanquisher'),
(55265, 0, 78864, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Chest of the Corrupted Protector'),
(55265, 0, 78876, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Shoulders of the Corrupted Protector'),
(55265, 0, 78873, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Leggings of the Corrupted Protector'),
(55265, 0, 78866, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Gauntlets of the Corrupted Vanquisher'),
(55265, 0, 78867, 0, 0, 1, 2, 1, 1, 'Dragon Soul - Gauntlets of the Corrupted Protector');

-- Shared rings
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(55265, 0, 78498, 0, 0, 1, 3, 1, 1, 'Dragon Soul - Hardheart Ring'),
(55265, 0, 78496, 0, 0, 1, 3, 1, 1, 'Dragon Soul - Signet of Suturing'),
(55265, 0, 78497, 0, 0, 1, 3, 1, 1, 'Dragon Soul - Breathstealer Band'),
(55265, 0, 78495, 0, 0, 1, 3, 1, 1, 'Dragon Soul - Infinite Loop'),
(55265, 0, 78494, 0, 0, 1, 3, 1, 1, 'Dragon Soul - Seal of Primordial Shadow');

-- Shared trinkets
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(55265, 0, 77982, 0, 0, 1, 4, 1, 1, 'Dragon Soul - Bone-Link Fetish'),
(55265, 0, 77983, 0, 0, 1, 4, 1, 1, 'Dragon Soul - Indomitable Pride'),
(55265, 0, 77980, 0, 0, 1, 4, 1, 1, 'Dragon Soul - Cunning of the Cruel'),
(55265, 0, 77981, 0, 0, 1, 4, 1, 1, 'Dragon Soul - Windward Heart'),
(55265, 0, 77979, 0, 0, 1, 4, 1, 1, 'Dragon Soul - Vial of Shadows');
