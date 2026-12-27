-- Кампания 134 «Covenant Tutorials» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (184284);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(184284,5,7160,'Ammen Vale Torch','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32580);

-- gameobject_template_locale: 8 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (184284);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(184284,'deDE','Fackel des Am''mentals','',NULL,18019),
(184284,'esES','Antorcha de Valle Ammen','',NULL,18019),
(184284,'esMX','Antorcha de Valle Ammen','',NULL,18019),
(184284,'frFR','Torche du val d''Ammen','',NULL,18019),
(184284,'koKR','암멘 골짜기 횃불','',NULL,18019),
(184284,'ruRU','Факел Долины Аммен','',NULL,18019),
(184284,'zhCN','埃门谷火炬','',NULL,18019),
(184284,'zhTW','安曼谷火炬','',NULL,18019);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (184284);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(184284,0,0,0,0,0,0,0,0,0,0,0);
