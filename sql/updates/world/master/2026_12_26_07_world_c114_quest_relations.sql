-- Кампания 114 «Бастион» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_queststarter: 6 строк
DELETE FROM `creature_queststarter` WHERE `quest` IN (57102,57261,57584,57677,59774,60735);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(165107,57102,0),
(166306,57261,0),
(158281,57584,0),
(165107,57677,0),
(166227,59774,0),
(165107,60735,0);

-- creature_questender: 6 строк
DELETE FROM `creature_questender` WHERE `quest` IN (57102,57261,57584,59773,59774,60735);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(158281,57102,0),
(165107,57261,0),
(165107,57584,0),
(166227,59773,0),
(165107,59774,0),
(166306,60735,0);
