-- Кампания 194 «Искарские клыкарры» — спавнлист объектов (world.gameobject)
-- Строк: 3. Источник: лист «Координаты_объектов»
-- rotation0..3 / state / animprogress — значения по умолчанию (в источнике не заполнены)
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `gameobject` WHERE `guid` IN (59037,67174,67189);
INSERT IGNORE INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`ScriptName`,`StringId`) VALUES
(59037,191858,571,0,0,4435.08,1672.25,131.871,-2.374,300,'','0'),
(67174,191855,571,0,0,4423.21,1815.6,160.358,-1.3,180,'','0'),
(67189,191862,571,0,0,4401.08,1689.47,141.159,1.344,180,'','0');
