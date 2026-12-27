-- Кампания 173 «Пробуждение драктиров» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 6 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (187852,187853,187855,187948,191733,191752);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(187852,8,200,'Bonfire','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54847),
(187853,10,7657,'Scourge Prisoner','','','',1,0,0,0,3000,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(187855,1,7760,'Scourge Cage','','Unlocking','',1.5,0,1752,120000,0,0,0,24815,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'SmartGameObjectAI','',NULL,63305),
(187948,2,7734,'Horde Bonfire','','','',1,1964,8552,0,9355,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_midsummer_bonfire',NULL,-18019),
(191733,5,8162,'The Wonderworks','','','',0.68,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191752,8,667,'Bonfire','','','',0.91,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220);

-- gameobject_template_locale: 41 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (187852,187855,187948,191733,191752);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(187852,'deDE','Freudenfeuer','',NULL,18019),
(187852,'esES','Fogata','',NULL,18019),
(187852,'esMX','Fogata','',NULL,18019),
(187852,'frFR','Feu de joie','',NULL,18019),
(187852,'koKR','화톳불','',NULL,18019),
(187852,'ruRU','Большой костер','',NULL,18019),
(187852,'zhCN','篝火','',NULL,18019),
(187852,'zhTW','營火','',NULL,18019),
(187855,'deDE','Geißelkäfig','',NULL,18019),
(187855,'esES','Jaula de la Plaga','',NULL,18019),
(187855,'esMX','Jaula de la Plaga','',NULL,18019),
(187855,'frFR','Cage du Fléau','',NULL,18019),
(187855,'koKR','스컬지 우리','',NULL,18019),
(187855,'ruRU','Клетка Плети','',NULL,18019),
(187855,'zhCN','天灾牢笼','',NULL,18019),
(187855,'zhTW','天譴牢籠','',NULL,18019),
(187948,'deDE','Freudenfeuer der Horde','',NULL,18019),
(187948,'esES','Fogata de la Horda','',NULL,18019),
(187948,'esMX','Fogata de la Horda','',NULL,18019),
(187948,'frFR','Feu de joie de la Horde','',NULL,18019),
(187948,'koKR','호드 화톳불','',NULL,18019),
(187948,'ruRU','Большой костер Орды','',NULL,18019),
(187948,'zhCN','部落篝火','',NULL,18019),
(187948,'zhTW','部落營火','',NULL,18019),
(191733,'deDE','Die Wunderwerke','',NULL,18019),
(191733,'esES','Obras Asombrosas','',NULL,18019),
(191733,'esMX','Obras Asombrosas','',NULL,18019),
(191733,'frFR','La Miraclerie','',NULL,18019),
(191733,'itIT','Strabilia','','',56819),
(191733,'koKR','신기한 장난감 상점','',NULL,18019),
(191733,'ruRU','Чудо чудное','',NULL,18019),
(191733,'zhCN','奇妙玩具店','',NULL,18019),
(191733,'zhTW','神奇玩具屋','',NULL,18019),
(191752,'deDE','Freudenfeuer','',NULL,18019),
(191752,'esES','Fogata','',NULL,18019),
(191752,'esMX','Fogata','',NULL,18019),
(191752,'frFR','Feu de joie','',NULL,18019),
(191752,'koKR','화톳불','',NULL,18019),
(191752,'ruRU','Большой костер','',NULL,18019),
(191752,'zhCN','篝火','',NULL,18019),
(191752,'zhTW','營火','',NULL,18019);

-- gameobject_template_addon: 6 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (187852,187853,187855,187948,191733,191752);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(187852,35,0,0,0,0,0,0,0,0,0,0),
(187853,0,0,0,0,0,0,0,0,0,0,0),
(187855,0,0,0,0,0,0,0,0,0,0,0),
(187948,1732,0,0,0,0,0,0,0,0,0,0),
(191733,0,0,0,0,0,0,0,0,0,0,0),
(191752,0,0,0,0,0,0,0,0,0,0,0);
