-- Кампания 273 «Экскурс в историю тренировка» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 3 строк
DELETE FROM `creature_questender` WHERE `quest` IN (66218,66223,76276);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(187674,66218,56647),
(187674,66223,56647),
(206397,76276,56819);
