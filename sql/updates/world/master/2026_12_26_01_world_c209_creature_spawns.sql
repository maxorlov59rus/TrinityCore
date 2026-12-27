-- Кампания 209 «Синие драконы» — спавнлист существ (world.creature)
-- Строк: 2. Источник: лист «Координаты» (world.creature, все участники кампании)
-- position_z = «Z итог» (проверка по рельефу .map; TerrainZ/ΔZ/Статус/Код — в xlsx)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `creature` WHERE `guid` IN (9004160,9004159);
INSERT IGNORE INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`PhaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`ScriptName`,`StringId`) VALUES
(9004160,199923,2444,13647,13794,'0',20026,0,2998.45,-3182.24,337.353,6.041,120,0,'','0'),
(9004159,200099,2444,13647,13794,'0',20026,0,2999.44,-3180.33,337.353,0.028,120,0,'','0');
