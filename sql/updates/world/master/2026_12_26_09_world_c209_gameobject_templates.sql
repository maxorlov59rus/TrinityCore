-- Кампания 209 «Синие драконы» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 8 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (201986,202044,202240,202241,202242,203183,203184,204705);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(201986,7,622,'Stone Bench','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65727),
(202044,7,622,'Stone Bench','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65727),
(202240,3,9233,'Deathbringer''s Cache','','','',2.5,1634,28074,0,1,0,0,0,0,0,0,1,1,1,1,0,1,0,0,0,0,63,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16992),
(202241,3,9233,'Deathbringer''s Cache','','','',2.5,1634,0,0,1,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,31,0,0,0,0,1096,0,0,0,0,89015,0,0,0,0,0,0,'','',NULL,35435),
(202242,10,9295,'Scourge Transporter','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,11013,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1023,30,'','icecrown_citadel_teleport',NULL,65299),
(203183,10,9526,'Ore Heap','','','',1,1895,25677,0,3000,0,0,0,0,0,0,76983,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,34,0,'','',NULL,63305),
(203184,3,2091,'Thelgen Seismograph','','Retrieving','',1.5,93,0,1,0,0,0,24668,0,0,0,0,0,0,0,23645,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,29575,0,0,0,0,15,0,'','',NULL,48069),
(204705,8,9687,'Brazier','','','',1.17,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65560);

-- gameobject_template_locale: 26 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (201986,202044,202240,202241,202242);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(201986,'itIT','Panca in Pietra','','',56647),
(202044,'itIT','Panca in Pietra','','',56647),
(202240,'deDE','Truhe des Todesbringers','',NULL,18019),
(202240,'esES','Alijo del Libramorte','',NULL,18019),
(202240,'esMX','Alijo del Libramorte','',NULL,18019),
(202240,'frFR','Cache du porte-mort','',NULL,18019),
(202240,'koKR','죽음의 인도자의 보관함','',NULL,18019),
(202240,'ruRU','Ларь Смертоносного','',NULL,18019),
(202240,'zhCN','死亡使者的箱子','',NULL,18019),
(202240,'zhTW','死亡使者的貯藏箱','',NULL,18019),
(202241,'deDE','Truhe des Todesbringers','',NULL,18019),
(202241,'esES','Alijo del Libramorte','',NULL,18019),
(202241,'esMX','Alijo del Libramorte','',NULL,18019),
(202241,'frFR','Cache du porte-mort','',NULL,18019),
(202241,'koKR','죽음의 인도자의 보관함','',NULL,18019),
(202241,'ruRU','Ларь Смертоносного','',NULL,18019),
(202241,'zhCN','死亡使者的箱子','',NULL,18019),
(202241,'zhTW','死亡使者的貯藏箱','',NULL,18019),
(202242,'deDE','Geißeltransporter','',NULL,18019),
(202242,'esES','Transportador de la Plaga','',NULL,18019),
(202242,'esMX','Transportador de la Plaga','',NULL,18019),
(202242,'frFR','Transporteur du Fléau','',NULL,18019),
(202242,'koKR','스컬지 순간이동기','',NULL,18019),
(202242,'ruRU','Транспортер Плети','',NULL,18019),
(202242,'zhCN','天灾传送器','',NULL,18019),
(202242,'zhTW','天譴傳送門','',NULL,18019);

-- gameobject_template_addon: 8 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (201986,202044,202240,202241,202242,203183,203184,204705);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(201986,0,0,0,0,0,0,0,0,0,0,0),
(202044,0,0,0,0,0,0,0,0,0,0,0),
(202240,94,16,0,0,0,0,0,0,0,0,0),
(202241,94,16,0,0,0,0,0,0,0,0,0),
(202242,0,48,0,0,0,0,0,0,0,0,0),
(203183,0,4,0,0,0,0,0,0,0,0,0),
(203184,0,0,0,0,0,0,0,0,0,0,0),
(204705,0,0,0,0,0,0,0,0,0,0,0);
