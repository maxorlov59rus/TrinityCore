-- Кампания 233 «Наверстываем!» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_queststarter: 6 строк
DELETE FROM `creature_queststarter` WHERE `quest` IN (72440,72441,72442,72443,72444,72526);
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(198941,72440,50469),
(198947,72441,50469),
(199114,72442,50469),
(200078,72443,50469),
(200078,72444,50469),
(199114,72526,50469);

-- creature_questender: 6 строк
DELETE FROM `creature_questender` WHERE `quest` IN (72440,72441,72442,72443,72444,72526);
INSERT IGNORE INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(200077,72440,50469),
(200084,72441,50469),
(199114,72442,50469),
(200078,72443,50469),
(198941,72444,50469),
(200078,72526,50469);
