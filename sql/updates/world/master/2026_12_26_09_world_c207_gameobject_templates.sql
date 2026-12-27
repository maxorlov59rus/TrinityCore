-- Кампания 207 «Лазурный Простор» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (190769,191952,191954);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(190769,6,7998,'Gift of the Harvester','','','',1,1635,0,8,52479,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,869,0,'SmartGameObjectAI','',NULL,37176),
(191952,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191954,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_locale: 26 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (190769,191952,191954);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(190769,'deDE','Gabe des Ernters','',NULL,18019),
(190769,'esES','Ofrenda del Cosechador','',NULL,18019),
(190769,'esMX','Ofrenda del Cosechador','',NULL,18019),
(190769,'frFR','Don du moissonneur','',NULL,18019),
(190769,'koKR','영혼 착취자의 선물','',NULL,18019),
(190769,'ruRU','Дар урожая','',NULL,18019),
(190769,'zhCN','收割者的礼物','',NULL,18019),
(190769,'zhTW','收割者的禮物','',NULL,18019),
(191952,'deDE','Briefkasten','',NULL,18019),
(191952,'esES','Buzón','',NULL,18019),
(191952,'esMX','Buzón','',NULL,18019),
(191952,'frFR','Boîte aux lettres','',NULL,18019),
(191952,'itIT','Cassetta della Posta','','',56819),
(191952,'koKR','우체통','',NULL,18019),
(191952,'ruRU','Почтовый ящик','',NULL,18019),
(191952,'zhCN','邮箱','',NULL,18019),
(191952,'zhTW','郵箱','',NULL,18019),
(191954,'deDE','Briefkasten','',NULL,18019),
(191954,'esES','Buzón','',NULL,18019),
(191954,'esMX','Buzón','',NULL,18019),
(191954,'frFR','Boîte aux lettres','',NULL,18019),
(191954,'itIT','Cassetta della Posta','','',56819),
(191954,'koKR','우체통','',NULL,18019),
(191954,'ruRU','Почтовый ящик','',NULL,18019),
(191954,'zhCN','邮箱','',NULL,18019),
(191954,'zhTW','郵箱','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (190769,191952,191954);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(190769,0,0,0,0,0,0,0,0,0,0,0),
(191952,35,0,0,0,0,0,0,0,0,0,0),
(191954,35,0,0,0,0,0,0,0,0,0,0);
