-- Кампания 319 «Экскурс в историю Тралл» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (185742,185772);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(185742,10,7370,'Simon Game Base Green Smalll','','','',1,0,0,65536,3000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,41,0,'','',NULL,49890),
(185772,10,7369,'Blue Cluster','','','',1,0,0,0,500,0,0,0,0,0,0,40165,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,41,0,'','go_simon_cluster',NULL,49890);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (185742,185772);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(185742,'deDE','Simon Game Base Green Small','',NULL,18019),
(185742,'esES','Base verde pequeña juego Simon','',NULL,18019),
(185742,'esMX','Base verde pequeña juego Simon','',NULL,18019),
(185742,'frFR','Jeu Simon Petite base verte','',NULL,18019),
(185742,'koKR','녹색 수정 바탕','',NULL,18019),
(185742,'ruRU','"Светофорчик" - основной зеленый - маленький','',NULL,18019),
(185742,'zhCN','Simon Game Base Green Smalll','',NULL,18019),
(185742,'zhTW','賽門遊戲綠色小型基地','',NULL,18019),
(185772,'deDE','Blaue Formation','',NULL,18019),
(185772,'esES','Botón azul','',NULL,18019),
(185772,'esMX','Botón azul','',NULL,18019),
(185772,'frFR','Bloc bleu','',NULL,18019),
(185772,'koKR','파란색 수정','',NULL,18019),
(185772,'ruRU','Батарея синих фейерверков','',NULL,18019),
(185772,'zhCN','蓝色水晶簇','',NULL,18019),
(185772,'zhTW','藍色聖紋','',NULL,18019);

-- gameobject_template_addon: 2 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (185742,185772);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(185742,114,0,0,0,0,0,0,0,0,0,0),
(185772,0,16,0,0,0,0,0,0,0,0,0);
