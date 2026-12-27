-- Кампания 150 «Intro Start» — спавнлист объектов (world.gameobject)
-- Строк: 4. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (25116,32891,32902,33291);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(25116,184284,530,0,0,-4449.25,-13431,51.448,-1.03,121,'','0'),
(32891,178561,349,0,0,1060.74,-268.22,-73.49,-1.536,3600,'','0'),
(32902,178562,349,0,0,1114.76,-261.92,-78.782,0.447,3600,'','0'),
(33291,181324,530,0,0,6988.3,-7475.09,47.209,-3.011,180,'','0');
