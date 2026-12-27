-- Кампания 140 «Наверстываем!» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (185738,185966,185967);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(185738,10,7370,'Simon Game Base Green Smalll','','','',1,0,0,65536,3000,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,41,0,'','',NULL,49890),
(185966,5,3972,'Illidan Music Controller','','','',1,0,0,1,1,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(185967,8,7403,'Brazier','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_locale: 24 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (185738,185966,185967);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(185738,'deDE','Simon Game Base Green Small','',NULL,18019),
(185738,'esES','Base verde pequeña juego Simon','',NULL,18019),
(185738,'esMX','Base verde pequeña juego Simon','',NULL,18019),
(185738,'frFR','Jeu Simon Petite base verte','',NULL,18019),
(185738,'koKR','녹색 수정 바탕','',NULL,18019),
(185738,'ruRU','"Светофорчик" - основной зеленый - маленький','',NULL,18019),
(185738,'zhCN','Simon Game Base Green Smalll','',NULL,18019),
(185738,'zhTW','賽門遊戲綠色小型基地','',NULL,18019),
(185966,'deDE','Musikregler für Illidan','',NULL,18019),
(185966,'esES','Controlador de música de Illidan','',NULL,18019),
(185966,'esMX','Controlador de música de Illidan','',NULL,18019),
(185966,'frFR','Contrôleur de musique d''Illidan','',NULL,18019),
(185966,'koKR','일리단 음악 제어기','',NULL,18019),
(185966,'ruRU','Музыкальный пульт Иллидана','',NULL,18019),
(185966,'zhCN','Illidan Music Controller','',NULL,18019),
(185966,'zhTW','伊利丹音樂控制器','',NULL,18019),
(185967,'deDE','Kohlenpfanne','',NULL,18019),
(185967,'esES','Blandón','',NULL,18019),
(185967,'esMX','Blandón','',NULL,18019),
(185967,'frFR','Brasero','',NULL,18019),
(185967,'koKR','화로','',NULL,18019),
(185967,'ruRU','Жаровня','',NULL,18019),
(185967,'zhCN','火盆','',NULL,18019),
(185967,'zhTW','火盆','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (185738,185966,185967);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(185738,114,0,0,0,0,0,0,0,0,0,0),
(185966,0,0,0,0,0,0,0,0,0,0,0),
(185967,0,0,0,0,0,0,0,0,0,0,0);
