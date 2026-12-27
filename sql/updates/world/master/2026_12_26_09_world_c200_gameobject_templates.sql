-- Кампания 200 «Обсидиановая цитадель» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191131,192548);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191131,5,222,'WotLK Light Map','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192548,5,8074,'Apprentice''s Surgical Table','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191131,192548);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(191131,'deDE','WotLK Light Map','',NULL,18019),
(191131,'esES','WotLK Light Map','',NULL,18019),
(191131,'esMX','WotLK Light Map','',NULL,18019),
(191131,'frFR','WotLK Light Map','',NULL,18019),
(191131,'koKR','빛의 지도','',NULL,18019),
(191131,'ruRU','WotLK Light Map','',NULL,18019),
(191131,'zhCN','WotLK Light Map','',NULL,18019),
(191131,'zhTW','WotLK光亮地圖','',NULL,18019),
(192548,'deDE','Des Lehrlings Operationtisch','',NULL,18019),
(192548,'esES','Mesa quirúrgica de aprendiz','',NULL,18019),
(192548,'esMX','Mesa quirúrgica de aprendiz','',NULL,18019),
(192548,'frFR','Table de chirurgie de l''apprenti','',NULL,18019),
(192548,'koKR','수습생의 수술대','',NULL,18019),
(192548,'ruRU','Операционный стол ученика','',NULL,18019),
(192548,'zhCN','学徒的手术台','',NULL,18019),
(192548,'zhTW','學徒的鍊金術工作臺','',NULL,18019);

-- gameobject_template_addon: 2 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (191131,192548);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191131,0,0,0,0,0,0,0,0,0,0,0),
(192548,0,0,0,0,0,0,0,0,0,0,0);
