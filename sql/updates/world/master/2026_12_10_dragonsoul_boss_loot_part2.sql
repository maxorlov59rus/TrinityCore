-- Dragon Soul: loot for Hagara (55689), Yor'sahj (55312), Ultraxion (55294), Warmaster Blackhorn (56427).
-- Raid Finder item ids taken from Wowhead NPC pages.

UPDATE `creature_template_difficulty` SET `LootID` = 55689 WHERE `Entry` = 55689;
UPDATE `creature_template_difficulty` SET `LootID` = 55312 WHERE `Entry` = 55312;
UPDATE `creature_template_difficulty` SET `LootID` = 55294 WHERE `Entry` = 55294;
UPDATE `creature_template_difficulty` SET `LootID` = 56427 WHERE `Entry` = 56427;

DELETE FROM `creature_loot_template` WHERE `Entry` IN (55689, 55312, 55294, 56427);

INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(55689, 0, 78421, 0, 0, 1, 1, 1, 1, 'Hagara - Ring of the Grasping Maw'),
(55689, 0, 78422, 0, 0, 1, 1, 1, 1, 'Hagara - Charged Wing Dagger'),
(55689, 0, 78423, 0, 0, 1, 1, 1, 1, 'Hagara - Boots of Sleeping Dreams'),
(55689, 0, 78424, 0, 0, 1, 1, 1, 1, 'Hagara - Runescribed Demon Collar'),
(55689, 0, 78425, 0, 0, 1, 1, 1, 1, 'Hagara - Bracers of the Exiles'),
(55689, 0, 78426, 0, 0, 1, 1, 1, 1, 'Hagara - Storm Rift'),
(55689, 0, 78427, 0, 0, 1, 1, 1, 1, 'Hagara - Ring of the Shattered'),
(55689, 0, 78428, 0, 0, 1, 1, 1, 1, 'Hagara - Girdle of the Grotesque'),
(55312, 0, 77970, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Soulshifter Vortex'),
(55312, 0, 77971, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Insignia of the Corrupted Mind'),
(55312, 0, 78407, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Spire of Coagulated Globules'),
(55312, 0, 78408, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Interrogator''s Bloody Footpads'),
(55312, 0, 78409, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Experimental Specimen Slicer'),
(55312, 0, 78411, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Mindstrainer Treads'),
(55312, 0, 78412, 0, 0, 1, 1, 1, 1, 'Yor''sahj - Heartblood Wristplates'),
(55294, 0, 77972, 0, 0, 1, 1, 1, 1, 'Ultraxion - Cradle of the Last Dragon'),
(55294, 0, 78437, 0, 0, 1, 1, 1, 1, 'Ultraxion - Morningstar of Heroic Will'),
(55294, 0, 78438, 0, 0, 1, 1, 1, 1, 'Ultraxion - Bracers of Looming Darkness'),
(55294, 0, 78439, 0, 0, 1, 1, 1, 1, 'Ultraxion - Starcatcher Boots'),
(55294, 0, 78440, 0, 0, 1, 1, 1, 1, 'Ultraxion - Curled Twilight Claw'),
(55294, 0, 78441, 0, 0, 1, 1, 1, 1, 'Ultraxion - Grimoire of Hideous Rituals'),
(55294, 0, 78442, 0, 0, 1, 1, 1, 1, 'Ultraxion - Boots of the Squeamish'),
(55294, 0, 78443, 0, 0, 1, 1, 1, 1, 'Ultraxion - Defective Specimens 27 and 28'),
(55294, 0, 78444, 0, 0, 1, 1, 1, 1, 'Ultraxion - Belt of the Dragon''s Spine'),
(56427, 0, 77973, 0, 0, 1, 1, 1, 1, 'Blackhorn - Starcatcher Compass'),
(56427, 0, 78453, 0, 0, 1, 1, 1, 1, 'Blackhorn - Ataraxis, Warmaster''s Cudgel'),
(56427, 0, 78454, 0, 0, 1, 1, 1, 1, 'Blackhorn - Shadow Wing Bracers'),
(56427, 0, 78455, 0, 0, 1, 1, 1, 1, 'Blackhorn - Belt of the Beloved Pet'),
(56427, 0, 78456, 0, 0, 1, 1, 1, 1, 'Blackhorn - Blackhorn''s Mighty Bulwark'),
(56427, 0, 78457, 0, 0, 1, 1, 1, 1, 'Blackhorn - Instigator''s Boots'),
(56427, 0, 78458, 0, 0, 1, 1, 1, 1, 'Blackhorn - Chrono-Bronze Watch'),
(56427, 0, 78459, 0, 0, 1, 1, 1, 1, 'Blackhorn - Faceguard of the Destroyer'),
(56427, 0, 78460, 0, 0, 1, 1, 1, 1, 'Blackhorn - Goriona''s Collar');

INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT boss.Entry, 0, token.Item, 0, 0, 1, 2, 1, 1, CONCAT('Dragon Soul shared token ', token.Item)
FROM (SELECT 55689 AS Entry UNION ALL SELECT 55312 UNION ALL SELECT 55294 UNION ALL SELECT 56427) AS boss
CROSS JOIN (SELECT 78862 AS Item UNION ALL SELECT 78863 UNION ALL SELECT 78864 UNION ALL SELECT 78865
    UNION ALL SELECT 78866 UNION ALL SELECT 78867 UNION ALL SELECT 78868 UNION ALL SELECT 78869
    UNION ALL SELECT 78870 UNION ALL SELECT 78871 UNION ALL SELECT 78872 UNION ALL SELECT 78873
    UNION ALL SELECT 78874 UNION ALL SELECT 78875 UNION ALL SELECT 78876) AS token;

INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT boss.Entry, 0, ring.Item, 0, 0, 1, 3, 1, 1, CONCAT('Dragon Soul shared ring ', ring.Item)
FROM (SELECT 55689 AS Entry UNION ALL SELECT 55312 UNION ALL SELECT 55294 UNION ALL SELECT 56427) AS boss
CROSS JOIN (SELECT 78494 AS Item UNION ALL SELECT 78495 UNION ALL SELECT 78496 UNION ALL SELECT 78497
    UNION ALL SELECT 78498) AS ring;

INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT boss.Entry, 0, trinket.Item, 0, 0, 1, 4, 1, 1, CONCAT('Dragon Soul shared trinket ', trinket.Item)
FROM (SELECT 55689 AS Entry UNION ALL SELECT 55312 UNION ALL SELECT 55294 UNION ALL SELECT 56427) AS boss
CROSS JOIN (SELECT 77979 AS Item UNION ALL SELECT 77980 UNION ALL SELECT 77981 UNION ALL SELECT 77982
    UNION ALL SELECT 77983) AS trinket;
