-- Кампания 197 «Драконья экспедиция» — спавнлист объектов (world.gameobject)
-- Строк: 2. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (7283,67449);
INSERT IGNORE INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(7283,192768,571,0,0,6297.23,53.4,408.413,5.524,120,'','0'),
(67449,193070,616,0,0,754.35,1300.87,256.249,3.142,180,'','0');
