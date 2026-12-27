-- Кампания 154 «Пропустить сюжетную линию Торгаста» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 6 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (184242,184276,184277,184278,184550,184551);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(184242,8,6744,'Brazier','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(184276,0,6628,'Gamesman''s Hall Door','','','',1.0171,0,0,3000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(184277,0,6628,'Gamesman''s Hall Exit Door','','','',1.0171,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(184278,0,6633,'Stage Door Left','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(184550,5,7152,'Tempest Keep','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(184551,5,7152,'Area 52','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 48 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (184242,184276,184277,184278,184550,184551);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(184242,'deDE','Kohlenpfanne','',NULL,18019),
(184242,'esES','Blandón','',NULL,18019),
(184242,'esMX','Blandón','',NULL,18019),
(184242,'frFR','Brasero','',NULL,18019),
(184242,'koKR','화로','',NULL,18019),
(184242,'ruRU','Жаровня','',NULL,18019),
(184242,'zhCN','火盆','',NULL,18019),
(184242,'zhTW','火盆','',NULL,18019),
(184276,'deDE','Tür zur Halle der Spiele','',NULL,18019),
(184276,'esES','Puerta de la Sala del Tablero','',NULL,18019),
(184276,'esMX','Puerta de la Sala del Tablero','',NULL,18019),
(184276,'frFR','Porte du hall du Flambeur','',NULL,18019),
(184276,'koKR','승부사의 전당 문','',NULL,18019),
(184276,'ruRU','Дверь Игрового зала','',NULL,18019),
(184276,'zhCN','象棋大厅的门','',NULL,18019),
(184276,'zhTW','投機者大廳之門','',NULL,18019),
(184277,'deDE','Ausgangstür der Halle der Spiele','',NULL,18019),
(184277,'esES','Puerta de salida de la Sala del Tablero','',NULL,18019),
(184277,'esMX','Puerta de salida de la Sala del Tablero','',NULL,18019),
(184277,'frFR','Porte de sortie du hall du Flambeur','',NULL,18019),
(184277,'koKR','승부사의 전당','',NULL,18019),
(184277,'ruRU','Выход из Игрового зала','',NULL,18019),
(184277,'zhCN','象棋大厅的门','',NULL,18019),
(184277,'zhTW','投機者大廳出口','',NULL,18019),
(184278,'deDE','Linke Bühnentür','',NULL,18019),
(184278,'esES','Puerta izquierda del escenario','',NULL,18019),
(184278,'esMX','Puerta izquierda del escenario','',NULL,18019),
(184278,'frFR','Porte gauche de la scène','',NULL,18019),
(184278,'koKR','왼쪽 무대 문','',NULL,18019),
(184278,'ruRU','Левая дверь сцены','',NULL,18019),
(184278,'zhCN','舞台左门','',NULL,18019),
(184278,'zhTW','左後臺門','',NULL,18019),
(184550,'deDE','Festung der Stürme','',NULL,18019),
(184550,'esES','El Castillo de la Tempestad','',NULL,18019),
(184550,'esMX','El Castillo de la Tempestad','',NULL,18019),
(184550,'frFR','Donjon de la Tempête','',NULL,18019),
(184550,'koKR','폭풍우 요새','',NULL,18019),
(184550,'ruRU','Крепость Бурь','',NULL,18019),
(184550,'zhCN','风暴要塞','',NULL,18019),
(184550,'zhTW','風暴要塞','',NULL,18019),
(184551,'deDE','Area 52','',NULL,18019),
(184551,'esES','Área 52','',NULL,18019),
(184551,'esMX','Área 52','',NULL,18019),
(184551,'frFR','Zone 52','',NULL,18019),
(184551,'koKR','52번 구역','',NULL,18019),
(184551,'ruRU','Зона 52','',NULL,18019),
(184551,'zhCN','52区','',NULL,18019),
(184551,'zhTW','52區','',NULL,18019);

-- gameobject_template_addon: 6 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (184242,184276,184277,184278,184550,184551);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(184242,0,0,0,0,0,0,0,0,0,0,0),
(184276,0,32,0,0,0,0,0,0,0,0,0),
(184277,1375,32,0,0,0,0,0,0,0,0,0),
(184278,1375,16,0,0,0,0,0,0,0,0,0),
(184550,0,0,0,0,0,0,0,0,0,0,0),
(184551,0,0,0,0,0,0,0,0,0,0,0);
