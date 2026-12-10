-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32188).
--
-- DB/Quest: Restrict both A Druid's Form quests to druids.
-- A Druid's Form: Альянс 59350, Орда 59951 — должны быть только для друидов.
-- CLASS_DRUID = 11, маска класса = 1 << (11-1) = 1024.
-- Меняем только ограничение по классу, остальные поля addon сохраняются.
-- ============================================================

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`) VALUES
 (59350, 1024),
 (59951, 1024)
ON DUPLICATE KEY UPDATE `AllowableClasses`=1024;
