-- Кампания 258 «Род зеленых драконов» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_queststarter: 1 строк
DELETE FROM `creature_queststarter` WHERE `quest` IN (66395);
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(186469,66395,47213);

-- creature_questender: 1 строк
DELETE FROM `creature_questender` WHERE `quest` IN (66395);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(186469,66395,47213);
