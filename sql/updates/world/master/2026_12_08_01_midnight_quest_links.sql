-- ============================================================================
-- quest_batch_final_v6.sql  (v6, 2026-12-08)
-- Применено по результатам диагностики quest_objectives по всем 28 ID:
--   • 79200/79201/79202 УЖЕ имеют retail-цели (VerifiedBuild 69497,
--     ObjectID = Kill Credit [DNT]-заглушки из базовой TDB) — НЕ трогаем.
--   • Колонки Method в схеме форка НЕТ (SHOW COLUMNS пусто) — Method-free.
--   • QuestType=0 (автозавершение), выставленный в v5 для 79200/79201,
--     ОТМЕНЯЕТСЯ: по дереву решений v6 строки есть -> квесты в нативном виде.
-- ============================================================================

-- [0] Страховочная копия целей тройки перед любыми изменениями
CREATE TABLE IF NOT EXISTS quest_objectives_bak_79xxx AS
  SELECT * FROM quest_objectives WHERE QuestID IN (79200, 79201, 79202);

-- [1] Эндер Зари для 79200 (применён ранее в v5 — идемпотентно)
INSERT IGNORE INTO `creature_questender` (`id`, `quest`) VALUES (233340, 79200);

-- [2] Посольская сортировка (применена ранее в v5 — идемпотентно)
UPDATE `quest_template` SET `QuestSortID` = 1519 WHERE `ID` IN (81886, 81887); -- Stormwind City
UPDATE `quest_template` SET `QuestSortID` = 1637 WHERE `ID` IN (81888, 81889); -- Orgrimmar

-- [2b] Отмена interim-автозавершения v5: цели retail -> квесты в нативном виде
UPDATE `quest_template` SET `QuestType` = 2 WHERE `ID` IN (79200, 79201);

-- [3] НЕ ПРИМЕНЯЕТСЯ: по диагностике цели 79200 (4), 79201 (3), 79202 (1) — retail,
--     SpecialFlags |= 2 валиден только при ПУСТЫХ целях — здесь не нужен.

-- [8] Посольские стартеры (INSERT IGNORE; пары уже присутствовали — безопасно)
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`) VALUES
  (133362, 81886), (133362, 81887),
  (133407, 81888), (133407, 81889);

-- [9] Посольские эндеры (добавляет недостающие 81886->224806 и 81888->224807)
INSERT IGNORE INTO `creature_questender` (`id`, `quest`) VALUES
  (224806, 81886), (224806, 81887),
  (224807, 81888), (224807, 81889);

-- [6] Перештамп VerifiedBuild — ОТЛОЖЕНО: version = TDB 1210.26091 (cache 26091),
--     в БД уже реальные клиентские штампы (69497/69587/68974 и др.) — не
--     перезаписываем без подтверждения целевого билда. Раскомментировать после
--     решения (WHERE по ID батча, без зависимости от старого числа):
-- UPDATE `quest_template`        SET `VerifiedBuild` = <BUILD> WHERE `ID` IN (/*28*/);
-- UPDATE `quest_template_locale` SET `VerifiedBuild` = <BUILD> WHERE `ID` IN (/*28*/);

-- [7] Контроль
-- SELECT ID, QuestType, QuestSortID FROM quest_template WHERE ID IN (79200,79201,79202,81886,81887,81888,81889);
-- SELECT id, quest FROM creature_queststarter WHERE id IN (133362,133407) AND quest IN (81886,81887,81888,81889);
-- SELECT id, quest FROM creature_questender WHERE id IN (224806,224807,233340) ORDER BY id, quest;
-- SELECT QuestID, COUNT(*) c FROM quest_objectives WHERE QuestID IN (79200,79201,79202) GROUP BY QuestID;