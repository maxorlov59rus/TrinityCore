-- Кампания 114 «Бастион» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 6 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (178041,178042,178043,178046,178145,178146);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(178041,6,4392,'Doodad_OnyziasLairLavaTrap80','','','',1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(178042,6,4392,'Doodad_OnyziasLairLavaTrap81','','','',1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(178043,6,4392,'Doodad_OnyziasLairLavaTrap82','','','',1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(178046,6,4472,'Doodad_OnyziasLairLavaTrapMirror36','','','',0.82,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(178145,10,2710,'Resonite Cask','','','',5,1399,0,0,3000,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_resonite_cask',NULL,-18019),
(178146,5,5051,'Gurda''s Shredder','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,57388);

-- gameobject_template_locale: 48 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (178041,178042,178043,178046,178145,178146);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(178041,'deDE','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178041,'esES','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178041,'esMX','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178041,'frFR','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178041,'koKR','용암','',NULL,18019),
(178041,'ruRU','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178041,'zhCN','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178041,'zhTW','Doodad_OnyziasLairLavaTrap80','',NULL,18019),
(178042,'deDE','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178042,'esES','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178042,'esMX','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178042,'frFR','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178042,'koKR','용암','',NULL,18019),
(178042,'ruRU','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178042,'zhCN','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178042,'zhTW','Doodad_OnyziasLairLavaTrap81','',NULL,18019),
(178043,'deDE','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178043,'esES','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178043,'esMX','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178043,'frFR','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178043,'koKR','용암','',NULL,18019),
(178043,'ruRU','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178043,'zhCN','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178043,'zhTW','Doodad_OnyziasLairLavaTrap82','',NULL,18019),
(178046,'deDE','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178046,'esES','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178046,'esMX','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178046,'frFR','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178046,'koKR','용암','',NULL,18019),
(178046,'ruRU','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178046,'zhCN','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178046,'zhTW','Doodad_OnyziasLairLavaTrapMirror36','',NULL,18019),
(178145,'deDE','Resonitbehälter','',NULL,18019),
(178145,'esES','Barril de resonita','',NULL,18019),
(178145,'esMX','Barril de resonita','',NULL,18019),
(178145,'frFR','Gangue de résonite','',NULL,18019),
(178145,'koKR','리조나이트 광석','',NULL,18019),
(178145,'ruRU','Резонитовый ящик','',NULL,18019),
(178145,'zhCN','共鸣桶','',NULL,18019),
(178145,'zhTW','共鳴石','',NULL,18019),
(178146,'deDE','Gurdas Schredder','',NULL,18019),
(178146,'esES','Trituradora de Gurda','',NULL,18019),
(178146,'esMX','Trituradora de Gurda','',NULL,18019),
(178146,'frFR','Déchiqueteuse de Gurda','',NULL,18019),
(178146,'koKR','구르다의 벌목기','',NULL,18019),
(178146,'ruRU','Крошшер Гурды','',NULL,18019),
(178146,'zhCN','古尔达的伐木机','',NULL,18019),
(178146,'zhTW','古爾達的伐木機','',NULL,18019);

-- gameobject_template_addon: 6 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (178041,178042,178043,178046,178145,178146);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(178041,0,0,0,0,0,0,0,0,0,0,0),
(178042,0,0,0,0,0,0,0,0,0,0,0),
(178043,0,0,0,0,0,0,0,0,0,0,0),
(178046,0,0,0,0,0,0,0,0,0,0,0),
(178145,0,0,0,0,0,0,0,0,0,0,0),
(178146,14,0,0,0,0,0,0,0,0,0,0);
