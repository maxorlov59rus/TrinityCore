-- Кампания 319 «Экскурс в историю Тралл» — спавнлист объектов (world.gameobject)
-- Строк: 2. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (6863,27681);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(6863,185772,530,0,0,2744.04,7295.49,368.585,3.124,180,'','0'),
(27681,185742,530,0,0,2085.69,7137.57,364.827,3.133,180,'','0');
