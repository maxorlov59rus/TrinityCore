-- Кампания 207 «Лазурный Простор» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 6 строк
DELETE FROM `creature_questender` WHERE `quest` IN (65686,66228,66340,67033,67035,67036);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(185603,65686,56647),
(183543,66228,56647),
(185599,66340,56647),
(183543,67033,56647),
(192222,67035,56647),
(183543,67036,56647);
