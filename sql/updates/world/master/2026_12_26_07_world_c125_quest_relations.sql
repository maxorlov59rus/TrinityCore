-- Кампания 125 «Кампания Темных Земель» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_questender: 3 строк
DELETE FROM `creature_questender` WHERE `quest` IN (59754,59755,60545);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(166980,59754,65655),
(166980,59755,65699),
(169076,60545,65299);
