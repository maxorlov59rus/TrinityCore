-- Кампания 197 «Драконья экспедиция» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (192768,193070);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(192768,5,8259,'','','','',1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16057),
(193070,33,8387,'Nexus Raid Platform','','','',1,0,0,25,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,50,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54904);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (192768,193070);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(192768,'deDE','','',NULL,18019),
(192768,'esES','','',NULL,18019),
(192768,'esMX','','',NULL,18019),
(192768,'frFR','','',NULL,18019),
(192768,'koKR','','',NULL,18019),
(192768,'ruRU','','',NULL,18019),
(192768,'zhCN','','',NULL,18019),
(192768,'zhTW','','',NULL,18019),
(193070,'deDE','Schlachtzugsplattform des Nexus','',NULL,18019),
(193070,'esES','Plataforma de grupo de El Nexo','',NULL,18019),
(193070,'esMX','Plataforma de grupo de El Nexo','',NULL,18019),
(193070,'frFR','Plateforme du raid sur le Nexus','',NULL,18019),
(193070,'koKR','마력의 탑 공격대 단','',NULL,18019),
(193070,'ruRU','Рейдовая платформа Нексуса','',NULL,18019),
(193070,'zhCN','魔枢团队平台','',NULL,18019),
(193070,'zhTW','奧核之心團隊平台','',NULL,18019);

-- gameobject_template_addon: 2 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (192768,193070);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(192768,114,32,0,0,0,0,0,0,0,0,0),
(193070,1375,1048608,0,0,0,0,0,0,0,0,0);
