-- Кампания 191 «Пропуск вводной в профессии» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 3 строк
DELETE FROM `creature_questender` WHERE `quest` IN (67295,69946,69979);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(192539,67295,56647),
(193110,69946,56647),
(193110,69979,56647);
