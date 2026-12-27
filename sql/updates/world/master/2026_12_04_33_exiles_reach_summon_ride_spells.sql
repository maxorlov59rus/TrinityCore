-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32174).
--
-- DB/ExilesReach: Configure explicit ride spells for scout and Giant Boar summons.
-- Значение эффекта суммона трактуем как явный ride-спелл:
--   305523 / 326624 — Scout-o-Matic 5000 / Choppy Booster Mk. 5, свойства 4693;
--   305069 — Giant Boar, свойства 4694.
-- В базовых значениях этих эффектов лежит 173426.
-- ============================================================

DELETE FROM `summon_properties_addon` WHERE `SummonPropertiesId` IN (4693,4694);

INSERT INTO `summon_properties_addon` (`SummonPropertiesId`,`EffectValueType`) VALUES
 (4693,4), -- RideSpell
 (4694,4); -- RideSpell
