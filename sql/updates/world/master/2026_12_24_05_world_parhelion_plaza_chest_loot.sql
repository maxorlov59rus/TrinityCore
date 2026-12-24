SET NAMES utf8mb4;

-- 2026_12_24_05_world_parhelion_plaza_chest_loot.sql
-- Loot for Parhelion Plaza Sturdy Chests (templates created in
-- 2026_12_23_10_world_parhelion_plaza_chest_templates.sql, Data1 = lootId).
--
-- Actual chest mapping from 2026_12_23_09_world_parhelion_plaza_chests_fix.sql:
--   618275 (west, 9.6 / 48.9)  -> lootId 1430003 (Chest 1)
--   618113 (east, 22.8 / 60.4) -> lootId 1430002 (Chest 2)
--   618287 (south, 40.5 / 86.9) -> lootId 1430004 (Chest 3)
--
-- Retail data (Warcraft Wiki, Parhelion Plaza (delve)):
--   Chest 1 [9.6, 48.9]:  Ancient Text, Broken Soulstealing Mirror,
--                         Cosmic Ritual Bowl, Expensive-Looking Find, Snake Oil
--   Chest 2 [22.8, 60.4]: Death's Hope (100% drop, gravestone cosmetic)
--   Chest 3 [40.5, 86.9]: retail loot not documented (wiki lists no items)
--                         -> kept empty until client session verification.
-- Chest 1 item chances are an estimate (equal shares, one group);
-- verify against client data if available.

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (1430002, 1430003, 1430004);

INSERT INTO `gameobject_loot_template`
  (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
-- Chest 2 (618113 / 1430002): Death's Hope, 100%
(1430002, 0, 262964, 100, 0, 1, 0, 1, 1, 'Death''s Hope - Parhelion Plaza (Chest 2, Wowhead 100%)'),
-- Chest 1 (618275 / 1430003): five grey items, equal shares in one group (estimate)
(1430003, 0, 263515, 100, 0, 1, 1, 1, 1, 'Broken Soulstealing Mirror - Parhelion Plaza (Chest 1, equal share estimate)'),
(1430003, 0, 263516, 100, 0, 1, 1, 1, 1, 'Cosmic Ritual Bowl - Parhelion Plaza (Chest 1, equal share estimate)'),
(1430003, 0, 263517, 100, 0, 1, 1, 1, 1, 'Ancient Text - Parhelion Plaza (Chest 1, equal share estimate)'),
(1430003, 0, 263518, 100, 0, 1, 1, 1, 1, 'Expensive-Looking Find - Parhelion Plaza (Chest 1, equal share estimate)'),
(1430003, 0, 263519, 100, 0, 1, 1, 1, 1, 'Snake Oil - Parhelion Plaza (Chest 1, equal share estimate)');
-- Chest 3 (618287 / 1430004): retail loot undocumented -> intentionally empty.

-- Pre-check before applying (item templates must exist in this branch):
--   SELECT entry, name FROM item_template WHERE entry IN (263515,263516,263517,263518,263519,262964);
-- Note: this branch has no world.item_template; item data is client DB2.
