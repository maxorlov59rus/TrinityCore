-- Кампания 161 «Наверстываем!» — спавнлист объектов (world.gameobject)
-- Строк: 4. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (61510,61544,61609,61822);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(61510,190968,571,0,0,2867.59,-286.45,138.103,2.627,300,'','0'),
(61544,190969,571,0,0,2891.11,-288.31,129.223,0.506,300,'','0'),
(61609,190971,571,0,0,2895.79,-277.92,129.362,-3.133,300,'','0'),
(61822,190975,571,0,0,2882.7,-275.95,129.362,-1.606,300,'','0');
