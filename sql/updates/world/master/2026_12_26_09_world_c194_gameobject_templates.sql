-- Кампания 194 «Искарские клыкарры» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 4 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191855,191858,191862,191863);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191855,8,8200,'Lava','','','',0.73,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54762),
(191858,8,8200,'Lava','','','',0.42,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,49474),
(191862,8,8202,'Fire','','','',0.79,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,49474),
(191863,8,8202,'Fire','','','',1.12,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,49474);

-- gameobject_template_locale: 32 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191855,191858,191862,191863);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(191855,'deDE','Lava','',NULL,18019),
(191855,'esES','Lava','',NULL,18019),
(191855,'esMX','Lava','',NULL,18019),
(191855,'frFR','Lave','',NULL,18019),
(191855,'koKR','용암','',NULL,18019),
(191855,'ruRU','Лава','',NULL,18019),
(191855,'zhCN','熔岩','',NULL,18019),
(191855,'zhTW','熔岩','',NULL,18019),
(191858,'deDE','Lava','',NULL,18019),
(191858,'esES','Lava','',NULL,18019),
(191858,'esMX','Lava','',NULL,18019),
(191858,'frFR','Lave','',NULL,18019),
(191858,'koKR','용암','',NULL,18019),
(191858,'ruRU','Лава','',NULL,18019),
(191858,'zhCN','熔岩','',NULL,18019),
(191858,'zhTW','熔岩','',NULL,18019),
(191862,'deDE','Feuer','',NULL,18019),
(191862,'esES','Fuego','',NULL,18019),
(191862,'esMX','Fuego','',NULL,18019),
(191862,'frFR','Feu','',NULL,18019),
(191862,'koKR','불길','',NULL,18019),
(191862,'ruRU','Огонь','',NULL,18019),
(191862,'zhCN','火焰','',NULL,18019),
(191862,'zhTW','火焰','',NULL,18019),
(191863,'deDE','Feuer','',NULL,18019),
(191863,'esES','Fuego','',NULL,18019),
(191863,'esMX','Fuego','',NULL,18019),
(191863,'frFR','Feu','',NULL,18019),
(191863,'koKR','불길','',NULL,18019),
(191863,'ruRU','Огонь','',NULL,18019),
(191863,'zhCN','火焰','',NULL,18019),
(191863,'zhTW','火焰','',NULL,18019);

-- gameobject_template_addon: 4 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (191855,191858,191862,191863);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191855,0,0,0,0,0,0,0,0,0,0,0),
(191858,0,0,0,0,0,0,0,0,0,0,0),
(191862,0,0,0,0,0,0,0,0,0,0,0),
(191863,0,0,0,0,0,0,0,0,0,0,0);
