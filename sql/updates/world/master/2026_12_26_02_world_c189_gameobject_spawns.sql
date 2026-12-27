-- Кампания 189 «Тальдразус» — спавнлист объектов (world.gameobject)
-- Строк: 1. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (58135);
INSERT IGNORE INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(58135,192602,571,0,0,6999.4,-1653.93,820,-1.929,300,'','0');
