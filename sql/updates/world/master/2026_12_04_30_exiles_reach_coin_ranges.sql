-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32182).
--
-- DB/Loot: allow observed lower coin amounts on three Exile's Reach creatures.
-- Наблюдения в Retail дают меньшие суммы монет, чем нижняя граница в БД.
-- Значения из замера не доказывают истинный минимум, поэтому правим
-- аккуратно: под защитой исходных диапазонов GoldMin/GoldMax,
-- GoldMax и остальные поля не трогаем.
-- ============================================================

UPDATE `creature_template_difficulty` SET `GoldMin`=1
WHERE `Entry`=150229 AND `DifficultyID` IN (0,1) AND `GoldMin`=2 AND `GoldMax`=13;

UPDATE `creature_template_difficulty` SET `GoldMin`=3
WHERE `Entry`=150237 AND `DifficultyID` IN (0,1) AND `GoldMin`=4 AND `GoldMax`=20;

UPDATE `creature_template_difficulty` SET `GoldMin`=2
WHERE `Entry`=150238 AND `DifficultyID` IN (0,1) AND `GoldMin`=4 AND `GoldMax`=20;
