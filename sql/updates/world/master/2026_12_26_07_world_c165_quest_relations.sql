-- Кампания 165 «Драконья экспедиция» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_queststarter: 1 строк
DELETE FROM `creature_queststarter` WHERE `quest` IN (67700);
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(189077,67700,47187);

-- creature_questender: 1 строк
DELETE FROM `creature_questender` WHERE `quest` IN (65444);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(184841,65444,56647);
