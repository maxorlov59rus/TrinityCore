-- Кампания 189 «Тальдразус» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 7 строк
DELETE FROM `creature_questender` WHERE `quest` IN (66159,66163,66166,66167,66169,66244,66246);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(187678,66159,56819),
(189842,66163,56819),
(189842,66166,56819),
(190180,66167,56819),
(190180,66169,56819),
(187678,66244,56647),
(190180,66246,56819);
