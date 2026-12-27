-- Кампания 258 «Род зеленых драконов» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (192547,192558);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(192547,5,8109,'Apprentice''s Alchemy Table','','','',3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220),
(192558,5,8288,'Bethod''s Sword','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (192547,192558);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(192547,'deDE','Des Lehrlings Alchemietisch','',NULL,18019),
(192547,'esES','Mesa de alquimia de aprendiz','',NULL,18019),
(192547,'esMX','Mesa de alquimia de aprendiz','',NULL,18019),
(192547,'frFR','Table d''alchimie de l''apprenti','',NULL,18019),
(192547,'koKR','수습생의 연금술 실험대','',NULL,18019),
(192547,'ruRU','Алхимическая таблица ученика','',NULL,18019),
(192547,'zhCN','学徒的炼金台','',NULL,18019),
(192547,'zhTW','學徒的鍊金術工作臺','',NULL,18019),
(192558,'deDE','Bethods Schwert','',NULL,18019),
(192558,'esES','Espada de Bethod','',NULL,18019),
(192558,'esMX','Espada de Bethod','',NULL,18019),
(192558,'frFR','Epée de Bethod','',NULL,18019),
(192558,'koKR','베소드의 검','',NULL,18019),
(192558,'ruRU','Меч Бетода','',NULL,18019),
(192558,'zhCN','贝索德的剑','',NULL,18019),
(192558,'zhTW','貝索德之劍','',NULL,18019);

-- gameobject_template_addon: 2 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (192547,192558);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(192547,0,0,0,0,0,0,0,0,0,0,0),
(192558,0,0,0,0,0,0,0,0,0,0,0);
