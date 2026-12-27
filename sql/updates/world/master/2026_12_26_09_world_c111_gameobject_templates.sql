-- Кампания 111 «Владыка Ревендрета» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (174930,175756,175770);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(174930,7,91,'Wooden Chair','','','',1,1,1,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(175756,9,2530,'The Scourge of Lordaeron','','','',1,2064,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65560),
(175770,3,477,'TEST Dragon Egg Chest','','','',1,43,2229,30,1,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 17 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (174930,175756);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(174930,'deDE','Holzstuhl','',NULL,18019),
(174930,'esES','Silla de madera','',NULL,18019),
(174930,'esMX','Silla de madera','',NULL,18019),
(174930,'frFR','Chaise en bois','',NULL,18019),
(174930,'koKR','나무 의자','',NULL,18019),
(174930,'ruRU','Деревянный стул','',NULL,18019),
(174930,'zhCN','木椅','',NULL,18019),
(174930,'zhTW','木椅','',NULL,18019),
(175756,'deDE','Die Geißel von Lordaeron','',NULL,18019),
(175756,'esES','La Plaga de Lordaeron','',NULL,18019),
(175756,'esMX','La Plaga de Lordaeron','',NULL,18019),
(175756,'frFR','Le Fléau de Lordaeron','',NULL,18019),
(175756,'itIT','Il Flagello di Lordaeron','','',56311),
(175756,'koKR','로데론의 스컬지','',NULL,18019),
(175756,'ruRU','Плеть Лордерона','',NULL,18019),
(175756,'zhCN','洛丹伦的天灾','',NULL,18019),
(175756,'zhTW','羅德隆的天譴軍團','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (174930,175756,175770);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(174930,0,0,0,0,0,0,0,0,0,0,0),
(175756,0,0,0,0,0,0,0,0,0,0,0),
(175770,0,0,0,0,0,0,0,0,0,0,0);
