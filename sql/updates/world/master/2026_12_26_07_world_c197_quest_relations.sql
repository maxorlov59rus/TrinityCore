-- Кампания 197 «Драконья экспедиция» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 6 строк
DELETE FROM `creature_questender` WHERE `quest` IN (66012,66013,66094,66673,69093,70507);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(186870,66012,56647),
(186870,66013,56647),
(191159,66094,56647),
(186870,66673,56647),
(186869,69093,56647),
(191159,70507,56647);
