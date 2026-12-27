-- Кампания 173 «Пробуждение драктиров» — спавнлист существ (world.creature)
-- Строк: 4. Источник: лист «Координаты» (world.creature, все участники кампании)
-- position_z = «Z итог» (проверка по рельефу .map; TerrainZ/ΔZ/Статус/Код — в xlsx)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `creature` WHERE `guid` IN (9004138,9004148,9004149,9004152);
INSERT IGNORE INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`PhaseId`,`PhaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`ScriptName`,`StringId`) VALUES
(9004138,186853,2570,13769,13806,'0',0,0,5955.62,-3026.51,199.922,2.636,120,0,'','0'),
(9004148,186853,2570,13769,13806,'0',0,0,5979,-3020.45,198.811,2.636,120,0,'','0'),
(9004149,186853,2570,13769,13806,'0',0,0,5982.36,-2965.29,199.866,0.857,120,0,'','0'),
(9004152,186853,2570,13769,13806,'0',0,0,6014.36,-3030.15,204.259,2.636,120,0,'','0');
