-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Раса 27: скалирование мобов стартовой зоны под уровень персонажа.
-- Ветка: nightborne-allied-race (не master).
--
-- ВАЖНО: этот файл применяется к world и НЕ содержит обращения к
-- content_tuning — она живёт в базе hotfixes. Строка тюнинга 9000
-- лежит отдельно: sql/custom/hotfixes/content_tuning_9000.sql
-- (применяется к hotfixes вручную, апдейтер её не трогает).
--
-- Механизм: Creature::HasScalableLevels() -> ContentTuningID != 0,
-- уровень считается как RoundToInterval(уровень игрока + delta,
-- ScalingLevelMin, ScalingLevelMax) + ScalingLevelDelta
-- (Creature::GetLevelForTarget, Creature.cpp:3222).
-- Без данных тюнинга обе границы нулевые и уровень схлопывается в 1.
-- ============================================================

UPDATE `creature_template_difficulty`
SET `ContentTuningID` = 9000,
    `LevelScalingDeltaMin` = 0,
    `LevelScalingDeltaMax` = 0
WHERE `Entry` IN (90109, 106695, 97289, 101554, 105554, 100059);
