-- Кампания 138 «Цепи Господства» — спавнлист существ (world.creature)
-- Строк: 4. Источник: лист «Координаты» (world.creature, все участники кампании)
-- position_z = «Z итог» (проверка по рельефу .map; TerrainZ/ΔZ/Статус/Код — в xlsx)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `creature` WHERE `guid` IN (3530000000010190,3530000000010191,3530000000010192,1050413);
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`PhaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`ScriptName`,`StringId`) VALUES
(3530000000010190,177136,2222,10565,10565,'0',NULL,NULL,-1931.91,1377.54,5266.99,1.09,120,0,'','0'),
(3530000000010191,177136,2222,10565,10565,'0',NULL,NULL,-1930.85,1372.56,5266.99,1.09,120,0,'','0'),
(3530000000010192,177136,2222,10565,10565,'0',NULL,NULL,-1935.23,1372.54,5266.99,1.09,120,0,'','0'),
(1050413,177142,2222,10565,10565,'0',0,0,-2042.38,1273.29,5274.5,0.314,120,0,'','0');
