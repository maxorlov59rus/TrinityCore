-- Кампания 140 «Наверстываем!» — спавнлист объектов (world.gameobject)
-- Строк: 3. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (45,27684,100234);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(45,185966,564,3959,3959,706.41,302.18,353.744,0.158,7200,'','0'),
(27684,185738,530,0,0,2117.15,7137.19,364.827,-3.133,180,'','0'),
(100234,185967,530,0,0,-1883.88,5436.72,-12.766,-0.323,120,'','0');
