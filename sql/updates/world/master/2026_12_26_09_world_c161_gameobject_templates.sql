-- Кампания 161 «Наверстываем!» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 6 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (187845,187846,190968,190969,190971,190975);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(187845,7,39,'Doodad_GeneralChairLoEnd86','','','',1,1,1,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(187846,7,39,'Doodad_GeneralChairLoEnd87','','','',1,1,1,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(190968,8,602,'Brazier','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32750),
(190969,8,602,'Brazier','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32750),
(190971,7,91,'Chair','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32750),
(190975,7,91,'Chair','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32750);

-- gameobject_template_locale: 48 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (187845,187846,190968,190969,190971,190975);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(187845,'deDE','Stuhl','',NULL,18019),
(187845,'esES','Doodad_GeneralChairLoEnd86','',NULL,18019),
(187845,'esMX','Doodad_GeneralChairLoEnd86','',NULL,18019),
(187845,'frFR','Doodad_GeneralChairLoEnd86','',NULL,18019),
(187845,'koKR','의자','',NULL,18019),
(187845,'ruRU','Doodad_GeneralChairLoEnd86','',NULL,18019),
(187845,'zhCN','Doodad_GeneralChairLoEnd86','',NULL,18019),
(187845,'zhTW','Doodad_GeneralChairLoEnd86','',NULL,18019),
(187846,'deDE','Stuhl','',NULL,18019),
(187846,'esES','Doodad_GeneralChairLoEnd87','',NULL,18019),
(187846,'esMX','Doodad_GeneralChairLoEnd87','',NULL,18019),
(187846,'frFR','Doodad_GeneralChairLoEnd87','',NULL,18019),
(187846,'koKR','의자','',NULL,18019),
(187846,'ruRU','Doodad_GeneralChairLoEnd87','',NULL,18019),
(187846,'zhCN','Doodad_GeneralChairLoEnd87','',NULL,18019),
(187846,'zhTW','Doodad_GeneralChairLoEnd87','',NULL,18019),
(190968,'deDE','Kohlenpfanne','',NULL,18019),
(190968,'esES','Blandón','',NULL,18019),
(190968,'esMX','Blandón','',NULL,18019),
(190968,'frFR','Brasero','',NULL,18019),
(190968,'koKR','화로','',NULL,18019),
(190968,'ruRU','Жаровня','',NULL,18019),
(190968,'zhCN','火盆','',NULL,18019),
(190968,'zhTW','火盆','',NULL,18019),
(190969,'deDE','Kohlenpfanne','',NULL,18019),
(190969,'esES','Blandón','',NULL,18019),
(190969,'esMX','Blandón','',NULL,18019),
(190969,'frFR','Brasero','',NULL,18019),
(190969,'koKR','화로','',NULL,18019),
(190969,'ruRU','Жаровня','',NULL,18019),
(190969,'zhCN','火盆','',NULL,18019),
(190969,'zhTW','火盆','',NULL,18019),
(190971,'deDE','Stuhl','',NULL,18019),
(190971,'esES','Silla','',NULL,18019),
(190971,'esMX','Silla','',NULL,18019),
(190971,'frFR','Chaise','',NULL,18019),
(190971,'koKR','의자','',NULL,18019),
(190971,'ruRU','Стул','',NULL,18019),
(190971,'zhCN','椅子','',NULL,18019),
(190971,'zhTW','椅子','',NULL,18019),
(190975,'deDE','Stuhl','',NULL,18019),
(190975,'esES','Silla','',NULL,18019),
(190975,'esMX','Silla','',NULL,18019),
(190975,'frFR','Chaise','',NULL,18019),
(190975,'koKR','의자','',NULL,18019),
(190975,'ruRU','Стул','',NULL,18019),
(190975,'zhCN','椅子','',NULL,18019),
(190975,'zhTW','椅子','',NULL,18019);

-- gameobject_template_addon: 6 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (187845,187846,190968,190969,190971,190975);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(187845,0,0,0,0,0,0,0,0,0,0,0),
(187846,0,0,0,0,0,0,0,0,0,0,0),
(190968,0,0,0,0,0,0,0,0,0,0,0),
(190969,0,0,0,0,0,0,0,0,0,0,0),
(190971,0,0,0,0,0,0,0,0,0,0,0),
(190975,0,0,0,0,0,0,0,0,0,0,0);
