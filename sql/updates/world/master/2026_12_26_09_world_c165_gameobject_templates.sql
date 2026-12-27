-- Кампания 165 «Драконья экспедиция» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (189565);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(189565,5,725,'Doodad_CommandCenterSign02','','','',0.7459,0,1,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 8 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (189565);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(189565,'deDE','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'esES','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'esMX','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'frFR','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'koKR','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'ruRU','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'zhCN','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'zhTW','Doodad_CommandCenterSign02','',NULL,18019);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (189565);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(189565,0,0,0,0,0,0,0,0,0,0,0);
