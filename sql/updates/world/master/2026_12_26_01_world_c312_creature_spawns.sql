-- Кампания 312 «The War Within» — спавнлист существ (world.creature)
-- Строк: 2. Источник: лист «Координаты» (world.creature, все участники кампании)
-- position_z = «Z итог» (проверка по рельефу .map; TerrainZ/ΔZ/Статус/Код — в xlsx)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `creature` WHERE `guid` IN (10006593,10001964);
INSERT IGNORE INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`PhaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`ScriptName`,`StringId`) VALUES
(10006593,215563,2601,14795,14796,'0',0,0,2226.46,-2731.44,427.314,5.095,120,0,'','0'),
(10001964,227038,2552,14771,14771,'0',0,0,2686.87,-2546.71,221.868,5.574,120,0,'','0');
