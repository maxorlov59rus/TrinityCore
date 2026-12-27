-- Кампания 113 «Кампания вентиров» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_queststarter: 2 строк
DELETE FROM `creature_queststarter` WHERE `quest` IN (59315,59321);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(164742,59315,0),
(164796,59321,0);

-- creature_questender: 2 строк
DELETE FROM `creature_questender` WHERE `quest` IN (59314,59315);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(164742,59314,0),
(164796,59315,0);
