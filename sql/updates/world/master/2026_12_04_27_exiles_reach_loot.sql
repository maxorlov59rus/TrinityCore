-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32181).
--
-- DB/Loot: Missing Exile's Reach loot for Wandering Boar (156716),
-- Plains Doe (165727), Plains Stag (165730) — у всех LootID=0
-- в сложностях 0 и 1.
--
-- Взято из аудита issue (база TDB 1210.26091 + 104 обновления):
--   Wandering Boar -> переиспользует существующую таблицу 164826;
--   Plains Doe     -> 165727, Large Flat Tooth (5118), шанс 100;
--   Plains Stag    -> 165730, группа равного выбора: Large Flat Tooth (5118)
--                     и Broken Antler (5566).
-- Шансы doe/stag в issue помечены как provisional (не измерены в Retail).
-- ============================================================

-- Wandering Boar: переиспользуем существующую таблицу той же зоны (771/2295).
UPDATE `creature_template_difficulty` SET `LootID`=164826
WHERE `Entry`=156716 AND `DifficultyID` IN (0,1) AND `LootID`=0;

-- Заменяем только три предложенные строки, прочие строки не трогаем.
DELETE FROM `creature_loot_template`
WHERE (`Entry`=165727 AND `ItemType`=0 AND `Item`=5118)
   OR (`Entry`=165730 AND `ItemType`=0 AND `Item` IN (5118,5566));

INSERT INTO `creature_loot_template`
 (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
 (165727,0,5118,100,0,1,0,1,1,'Plains Doe - Large Flat Tooth; provisional chance'),
 (165730,0,5118,0,0,1,1,1,1,'Plains Stag - Large Flat Tooth; provisional equal-choice group'),
 (165730,0,5566,0,0,1,1,1,1,'Plains Stag - Broken Antler; provisional equal-choice group');

UPDATE `creature_template_difficulty` SET `LootID`=165727
WHERE `Entry`=165727 AND `DifficultyID` IN (0,1) AND `LootID`=0;

UPDATE `creature_template_difficulty` SET `LootID`=165730
WHERE `Entry`=165730 AND `DifficultyID` IN (0,1) AND `LootID`=0;
