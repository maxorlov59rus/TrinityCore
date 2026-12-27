-- Кампания 206 «Наверстываем!» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 2 строк
DELETE FROM `creature_questender` WHERE `quest` IN (73076,74381);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(199532,73076,56647),
(201398,74381,56647);
