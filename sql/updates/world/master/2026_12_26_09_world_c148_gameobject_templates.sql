-- Кампания 148 «Intro Start» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 5 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (178561,178562,181324,184284,184544);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(178561,6,3813,'Spore Tree','','','',1.53,0,0,0,21547,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,50000),
(178562,6,3813,'Spore Tree','','','',1.54,0,0,0,21547,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,50000),
(181324,8,5611,'Campfire','','','',0.99,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,17538),
(184284,5,7160,'Ammen Vale Torch','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32580),
(184544,5,7152,'Tempest Keep','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 40 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (178561,178562,181324,184284,184544);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(178561,'deDE','Sporenbaum','',NULL,18019),
(178561,'esES','Árbol de esporas','',NULL,18019),
(178561,'esMX','Árbol de esporas','',NULL,18019),
(178561,'frFR','Arbre à spores','',NULL,18019),
(178561,'koKR','포자 나무','',NULL,18019),
(178561,'ruRU','Спородрево','',NULL,18019),
(178561,'zhCN','孢子树','',NULL,18019),
(178561,'zhTW','孢子樹','',NULL,18019),
(178562,'deDE','Sporenbaum','',NULL,18019),
(178562,'esES','Árbol de esporas','',NULL,18019),
(178562,'esMX','Árbol de esporas','',NULL,18019),
(178562,'frFR','Arbre à spores','',NULL,18019),
(178562,'koKR','포자 나무','',NULL,18019),
(178562,'ruRU','Спородрево','',NULL,18019),
(178562,'zhCN','孢子树','',NULL,18019),
(178562,'zhTW','孢子樹','',NULL,18019),
(181324,'deDE','Lagerfeuer','',NULL,18019),
(181324,'esES','Hoguera','',NULL,18019),
(181324,'esMX','Hoguera','',NULL,18019),
(181324,'frFR','Feu de camp','',NULL,18019),
(181324,'koKR','모닥불','',NULL,18019),
(181324,'ruRU','Костер','',NULL,18019),
(181324,'zhCN','篝火','',NULL,18019),
(181324,'zhTW','篝火','',NULL,18019),
(184284,'deDE','Fackel des Am''mentals','',NULL,18019),
(184284,'esES','Antorcha de Valle Ammen','',NULL,18019),
(184284,'esMX','Antorcha de Valle Ammen','',NULL,18019),
(184284,'frFR','Torche du val d''Ammen','',NULL,18019),
(184284,'koKR','암멘 골짜기 횃불','',NULL,18019),
(184284,'ruRU','Факел Долины Аммен','',NULL,18019),
(184284,'zhCN','埃门谷火炬','',NULL,18019),
(184284,'zhTW','安曼谷火炬','',NULL,18019),
(184544,'deDE','Festung der Stürme','',NULL,18019),
(184544,'esES','El Castillo de la Tempestad','',NULL,18019),
(184544,'esMX','El Castillo de la Tempestad','',NULL,18019),
(184544,'frFR','Donjon de la Tempête','',NULL,18019),
(184544,'koKR','폭풍우 요새','',NULL,18019),
(184544,'ruRU','Крепость Бурь','',NULL,18019),
(184544,'zhCN','风暴要塞','',NULL,18019),
(184544,'zhTW','風暴要塞','',NULL,18019);

-- gameobject_template_addon: 5 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (178561,178562,181324,184284,184544);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(178561,14,0,0,0,0,0,0,0,0,0,0),
(178562,14,0,0,0,0,0,0,0,0,0,0),
(181324,0,0,0,0,0,0,0,0,0,0,0),
(184284,0,0,0,0,0,0,0,0,0,0,0),
(184544,0,0,0,0,0,0,0,0,0,0,0);
