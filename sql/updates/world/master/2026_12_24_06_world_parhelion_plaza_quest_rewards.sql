-- =============================================================
-- 2026_12_24_06_world_parhelion_plaza_quest_rewards.sql
-- Площадь Паргелии (map 2953): награды выбора квеста 86834
-- Voidborn Banishing (квестодатель: High Exarch Turalyon / Light's Vanguard)
--
-- Источник: Warcraft Wiki + Wowhead:
--   Voidbound Lieutenant's Band  = item 251242 (ring, ilvl 120, +94 sta / +50 crit / +44 mastery)
--   Entropic Void Crystal        = item 251241 (ring, ilvl 120, +94 sta / +46 crit / +48 haste)
--   Оба подтверждены как награда выбора за квест [80] Voidborn Banishing.
--
-- ПРЕ-ЧЕК (выполнить перед применением):
--   SELECT entry, name FROM item_template WHERE entry IN (251241, 251242);
--   SELECT id, LogTitle, RewardChoiceItemID1, RewardChoiceItemID2
--     FROM quest_template WHERE id = 86834;
--
-- ПРИМЕНИТЬ: mysql world < 2026_12_24_06_world_parhelion_plaza_quest_rewards.sql
-- РОЛЛБЕК (см. блок ROLLBACK в конце файла)
-- =============================================================

UPDATE `quest_template` SET
  `RewardChoiceItemID1`      = 251242,
  `RewardChoiceItemQuantity1` = 1,
  `RewardChoiceItemID2`      = 251241,
  `RewardChoiceItemQuantity2` = 1
WHERE `id` = 86834;

-- =============================================================
-- ROLLBACK
-- UPDATE `quest_template` SET
--   `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0,
--   `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0
-- WHERE `id` = 86834;
-- =============================================================
