-- Кампания 118 «Клинок Примаса» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 4 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (174499,174934,178018,178684);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(174499,7,39,'Chair','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(174934,7,91,'Chair','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(178018,6,4472,'Doodad_OnyziasLairLavaTrapMirror32','','','',0.82,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(178684,8,305,'Forge','','','',1,3,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_locale: 32 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (174499,174934,178018,178684);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(174499,'deDE','Stuhl','',NULL,18019),
(174499,'esES','Silla','',NULL,18019),
(174499,'esMX','Silla','',NULL,18019),
(174499,'frFR','Chaise','',NULL,18019),
(174499,'koKR','의자','',NULL,18019),
(174499,'ruRU','Стул','',NULL,18019),
(174499,'zhCN','椅子','',NULL,18019),
(174499,'zhTW','椅子','',NULL,18019),
(174934,'deDE','Stuhl','',NULL,18019),
(174934,'esES','Silla','',NULL,18019),
(174934,'esMX','Silla','',NULL,18019),
(174934,'frFR','Chaise','',NULL,18019),
(174934,'koKR','의자','',NULL,18019),
(174934,'ruRU','Стул','',NULL,18019),
(174934,'zhCN','椅子','',NULL,18019),
(174934,'zhTW','椅子','',NULL,18019),
(178018,'deDE','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178018,'esES','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178018,'esMX','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178018,'frFR','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178018,'koKR','용암','',NULL,18019),
(178018,'ruRU','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178018,'zhCN','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178018,'zhTW','Doodad_OnyziasLairLavaTrapMirror32','',NULL,18019),
(178684,'deDE','Schmiede','',NULL,18019),
(178684,'esES','Forja','',NULL,18019),
(178684,'esMX','Forja','',NULL,18019),
(178684,'frFR','Forge','',NULL,18019),
(178684,'koKR','가열로','',NULL,18019),
(178684,'ruRU','Горн','',NULL,18019),
(178684,'zhCN','熔炉','',NULL,18019),
(178684,'zhTW','熔爐','',NULL,18019);

-- gameobject_template_addon: 4 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (174499,174934,178018,178684);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(174499,0,0,0,0,0,0,0,0,0,0,0),
(174934,0,0,0,0,0,0,0,0,0,0,0),
(178018,0,0,0,0,0,0,0,0,0,0,0),
(178684,0,0,0,0,0,0,0,0,0,0,0);
