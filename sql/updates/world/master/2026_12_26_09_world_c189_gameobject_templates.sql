-- Кампания 189 «Тальдразус» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191269,192602,192809);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191269,5,8078,'','','','',8.78,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16057),
(192602,8,8303,'Brazier','','','',1.72,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(192809,5,8240,'','','','',1.33,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16309);

-- gameobject_template_locale: 24 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191269,192602,192809);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(191269,'deDE','','',NULL,18019),
(191269,'esES','','',NULL,18019),
(191269,'esMX','','',NULL,18019),
(191269,'frFR','','',NULL,18019),
(191269,'koKR','','',NULL,18019),
(191269,'ruRU','','',NULL,18019),
(191269,'zhCN','','',NULL,18019),
(191269,'zhTW','','',NULL,18019),
(192602,'deDE','Kohlenpfanne','',NULL,18019),
(192602,'esES','Blandón','',NULL,18019),
(192602,'esMX','Blandón','',NULL,18019),
(192602,'frFR','Brasero','',NULL,18019),
(192602,'koKR','화롯불','',NULL,18019),
(192602,'ruRU','Жаровня','',NULL,18019),
(192602,'zhCN','火盆','',NULL,18019),
(192602,'zhTW','火盆','',NULL,18019),
(192809,'deDE','','',NULL,18019),
(192809,'esES','','',NULL,18019),
(192809,'esMX','','',NULL,18019),
(192809,'frFR','','',NULL,18019),
(192809,'koKR','','',NULL,18019),
(192809,'ruRU','','',NULL,18019),
(192809,'zhCN','','',NULL,18019),
(192809,'zhTW','','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (191269,192602,192809);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191269,0,6553632,0,0,0,0,0,0,0,0,0),
(192602,0,0,0,0,0,0,0,0,0,0,0),
(192809,114,32,0,0,0,0,0,0,0,0,0);
