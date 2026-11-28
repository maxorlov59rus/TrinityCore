-- VERIFY: проверить доказанные разрывы стартовых цепочек рас по клиенту 12.1.5.70961 и живой БД TDB 1210.26091.
-- Источник: QuestLineXQuest.csv, линии 783 "Союзники Альянса" и 918 "Союзники Орды";
-- quest_template 12.1.5 с Origin/VerifiedBuild=69497. Затрагиваются только две доказанные ошибки:
-- 1) Zandalari: 55137 "For the Horde" -> 55138 "Stranger in a Strange Land";
-- 2) Dark Iron: 51486 "Fer the Alliance" -> 53500, а не 50305 (это цепочка Void Elf).
-- NPE, Gilneas, Earthen, Prayer Circle, квест 25839 и unlock-цепочки не изменяются.

-- Удаляем только свои строки quest_template_addon, чтобы повторный запуск был идемпотентным.
DELETE FROM `quest_template_addon` WHERE `ID` IN (55137, 55138);
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `NextQuestID`) VALUES
(55137, 0, 55138),
(55138, 55137, 0);

-- Исправляем ошибочный RewardNextQuest у Dark Iron: 50305 принадлежит Void Elf.
UPDATE `quest_template`
   SET `RewardNextQuest` = 53500
 WHERE `ID` = 51486 AND `RewardNextQuest` = 50305;

-- VERIFY ожидаемый результат 4 строки:
-- ID     RewardNextQuest  PrevQuestID  NextQuestID
-- 51486  53500            0            53500
-- 53500  0                51486        0
-- 55137  0                0            55138
-- 55138  0                55137        0
-- SELECT q.ID, q.RewardNextQuest, a.PrevQuestID, a.NextQuestID
--   FROM quest_template q LEFT JOIN quest_template_addon a ON a.ID = q.ID
--  WHERE q.ID IN (51486, 53500, 55137, 55138) ORDER BY q.ID;
