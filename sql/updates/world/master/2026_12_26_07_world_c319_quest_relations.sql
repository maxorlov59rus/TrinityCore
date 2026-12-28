-- Кампания 319 «Экскурс в историю Тралл» — квестовые связи (world DB): кто даёт/сдаёт квесты
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_queststarter: 1 строк
DELETE FROM `creature_queststarter` WHERE `quest` IN (55779);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(152977,55779,69497);

-- creature_questender: 1 строк
DELETE FROM `creature_questender` WHERE `quest` IN (55779);
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(151848,55779,69497);
