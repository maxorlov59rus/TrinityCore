-- Кампания 118 «Клинок Примаса» — спавнлист объектов (world.gameobject)
-- Строк: 3. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (15559,150662,166446);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(15559,174499,230,0,0,875.73,-146.12,-49.74,0.375,600,'','0'),
(150662,178018,249,0,0,-12.91,-183.54,-87.99,0.087,604800,'','0'),
(166446,178684,30,2597,0,649.26,-59.11,41.548,3.595,7200,'','0');
