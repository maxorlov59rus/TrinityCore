-- Dragonflight (DFF) world content — gameobject_templates.sql
-- Combined from 21 Midnight campaign SQL files (2026_12_26)
-- Generated for TrinityCore2; additive world release data; source campaigns: 159, 165, 166, 169, 173, 174, 189, 192, 194, 197, 200, 207, 208, 209, 228, 231, 234, 256, 258, 273, 312
SET NAMES utf8mb4;


-- ===== Campaign 159: 2026_12_26_09_world_c159_gameobject_templates.sql =====
-- Кампания 159 «Пробуждение драктиров» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 6 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (187852,187853,187855,187948,191733,191752);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(187852,8,200,'Bonfire','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54847),
(187853,10,7657,'Scourge Prisoner','','','',1,0,0,0,3000,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(187855,1,7760,'Scourge Cage','','Unlocking','',1.5,0,1752,120000,0,0,0,24815,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'SmartGameObjectAI','',NULL,63305),
(187948,2,7734,'Horde Bonfire','','','',1,1964,8552,0,9355,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_midsummer_bonfire',NULL,-18019),
(191733,5,8162,'The Wonderworks','','','',0.68,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191752,8,667,'Bonfire','','','',0.91,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220);

-- gameobject_template_locale: 41 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (187852,187855,187948,191733,191752);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(187852,35,0,0,0,0,0,0,0,0,0,0),
(187853,0,0,0,0,0,0,0,0,0,0,0),
(187855,0,0,0,0,0,0,0,0,0,0,0),
(187948,1732,0,0,0,0,0,0,0,0,0,0),
(191733,0,0,0,0,0,0,0,0,0,0,0),
(191752,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 165: 2026_12_26_09_world_c165_gameobject_templates.sql =====
-- Кампания 165 «Драконья экспедиция» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (189565);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(189565,5,725,'Doodad_CommandCenterSign02','','','',0.7459,0,1,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 8 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (189565);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(189565,'deDE','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'esES','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'esMX','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'frFR','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'koKR','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'ruRU','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'zhCN','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'zhTW','Doodad_CommandCenterSign02','',NULL,18019);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (189565);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(189565,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 166: 2026_12_26_09_world_c166_gameobject_templates.sql =====
-- Кампания 166 «Равнины Он''ары» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 7 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191102,191103,191160,192469,192472,192812,193051);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191102,5,681,'The Orphanage','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191103,5,26,'Doodad_WoodSignPointerNice26','','','',1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191160,5,7438,'Burning Tree Large, Chapter III','','','',4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32722),
(192469,8,7748,'Bonfire','','','',0.76,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192472,8,8090,'Bonfire','','','',1.35,4,12,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192812,5,8240,'','','','',2.56,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16309),
(193051,10,7803,'Nerubian Scourge Egg','','Destroying','',1,1691,29808,0,30000,0,1,0,0,0,0,0,0,0,0,24585,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,236,0,'','',NULL,49474);

-- gameobject_template_locale: 56 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191102,191103,191160,192469,192472,192812,193051);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(191102,'deDE','Das Waisenhaus','',NULL,18019),
(191102,'esES','El Orfanato','',NULL,18019),
(191102,'esMX','El Orfanato','',NULL,18019),
(191102,'frFR','L''Orphelinat','',NULL,18019),
(191102,'koKR','보육원','',NULL,18019),
(191102,'ruRU','Сиротский приют','',NULL,18019),
(191102,'zhCN','孤儿院','',NULL,18019),
(191102,'zhTW','孤兒院','',NULL,18019),
(191103,'deDE','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'esES','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'esMX','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'frFR','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'koKR','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'ruRU','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'zhCN','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'zhTW','Doodad_WoodSignPointerNice26','',NULL,18019),
(191160,'deDE','Burning Tree Large, Chapter III','',NULL,18019),
(191160,'esES','Gran árbol ardiente - Capítulo 3','',NULL,18019),
(191160,'esMX','Gran árbol ardiente - Capítulo 3','',NULL,18019),
(191160,'frFR','Grand arbre en feu, Chapitre III','',NULL,18019),
(191160,'koKR','제3장, 불타는 큰 나무','',NULL,18019),
(191160,'ruRU','"Горящее большое дерево", глава III','',NULL,18019),
(191160,'zhCN','Burning Tree Large, Chapter III','',NULL,18019),
(191160,'zhTW','大型燃燒的樹，章節III','',NULL,18019),
(192469,'deDE','Freudenfeuer','',NULL,18019),
(192469,'esES','Fogata','',NULL,18019),
(192469,'esMX','Fogata','',NULL,18019),
(192469,'frFR','Feu de joie','',NULL,18019),
(192469,'koKR','화톳불','',NULL,18019),
(192469,'ruRU','Большой костер','',NULL,18019),
(192469,'zhCN','篝火','',NULL,18019),
(192469,'zhTW','營火','',NULL,18019),
(192472,'deDE','Freudenfeuer','',NULL,18019),
(192472,'esES','Fogata','',NULL,18019),
(192472,'esMX','Fogata','',NULL,18019),
(192472,'frFR','Feu de joie','',NULL,18019),
(192472,'koKR','화톳불','',NULL,18019),
(192472,'ruRU','Большой костер','',NULL,18019),
(192472,'zhCN','篝火','',NULL,18019),
(192472,'zhTW','營火','',NULL,18019),
(192812,'deDE','','',NULL,18019),
(192812,'esES','','',NULL,18019),
(192812,'esMX','','',NULL,18019),
(192812,'frFR','','',NULL,18019),
(192812,'koKR','','',NULL,18019),
(192812,'ruRU','','',NULL,18019),
(192812,'zhCN','','',NULL,18019),
(192812,'zhTW','','',NULL,18019),
(193051,'deDE','Ei der Geißelneruber','',NULL,18019),
(193051,'esES','Huevo de la Plaga nerubiano','',NULL,18019),
(193051,'esMX','Huevo de la Plaga nerubiano','',NULL,18019),
(193051,'frFR','Œuf de nérubien du Fléau','',NULL,18019),
(193051,'koKR','네루비안 스컬지 알','',NULL,18019),
(193051,'ruRU','Нерубское яйцо Плети','',NULL,18019),
(193051,'zhCN','天灾蛛魔之卵','',NULL,18019),
(193051,'zhTW','奈幽天譴蛋','',NULL,18019);

-- gameobject_template_addon: 7 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (191102,191103,191160,192469,192472,192812,193051);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191102,0,32,0,0,0,0,0,0,0,0,0),
(191103,0,0,0,0,0,0,0,0,0,0,0),
(191160,0,6553632,0,0,0,0,0,0,0,0,0),
(192469,0,0,0,0,0,0,0,0,0,0,0),
(192472,0,0,0,0,0,0,0,0,0,0,0),
(192812,114,32,0,0,0,0,0,0,0,0,0),
(193051,0,5,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 169: 2026_12_26_09_world_c169_gameobject_templates.sql =====
-- Кампания 169 «Берега Пробуждения» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191131,192548);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191131,5,222,'WotLK Light Map','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192548,5,8074,'Apprentice''s Surgical Table','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191131,192548);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191131,0,0,0,0,0,0,0,0,0,0,0),
(192548,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 173: 2026_12_26_09_world_c173_gameobject_templates.sql =====
-- Кампания 173 «Пробуждение драктиров» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 6 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (187852,187853,187855,187948,191733,191752);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(187852,8,200,'Bonfire','','','',1,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54847),
(187853,10,7657,'Scourge Prisoner','','','',1,0,0,0,3000,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(187855,1,7760,'Scourge Cage','','Unlocking','',1.5,0,1752,120000,0,0,0,24815,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'SmartGameObjectAI','',NULL,63305),
(187948,2,7734,'Horde Bonfire','','','',1,1964,8552,0,9355,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','go_midsummer_bonfire',NULL,-18019),
(191733,5,8162,'The Wonderworks','','','',0.68,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191752,8,667,'Bonfire','','','',0.91,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220);

-- gameobject_template_locale: 41 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (187852,187855,187948,191733,191752);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(187852,35,0,0,0,0,0,0,0,0,0,0),
(187853,0,0,0,0,0,0,0,0,0,0,0),
(187855,0,0,0,0,0,0,0,0,0,0,0),
(187948,1732,0,0,0,0,0,0,0,0,0,0),
(191733,0,0,0,0,0,0,0,0,0,0,0),
(191752,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 174: 2026_12_26_09_world_c174_gameobject_templates.sql =====
-- Кампания 174 «Лазурный Простор» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 14 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (190769,191107,191111,191118,191952,191954,192189,192190,192478,194115,194119,194120,194121,194431);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(190769,6,7998,'Gift of the Harvester','','','',1,1635,0,8,52479,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,869,0,'SmartGameObjectAI','',NULL,37176),
(191107,5,26,'King''s Square','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191111,5,3671,'Stockton''s Secret Stash','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191118,5,26,'Crusaders'' Square','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191952,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191954,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(192189,3,8247,'Everfrost Shard','','','',0.03,1691,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,25695,0,0,0,0,50,0,'','',NULL,47871),
(192190,3,8247,'Everfrost Shard','','','',0.03,1691,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,25695,0,0,0,0,50,0,'','',NULL,47871),
(192478,8,8090,'Bonfire','','','',0.86,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(194115,7,39,'Shoeshine Seat','','','',1,1,1,0,20892,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'SmartGameObjectAI','',NULL,65893),
(194119,2,98384,'Candy Bucket','','','',1,0,9473,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,425,0,'','',NULL,57388),
(194120,5,4154,'Bear Cage','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,47884),
(194121,5,4154,'Leopard Cage','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,47884),
(194431,3,242,'Dead Fish','','','',2,57,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,3627,0,0,0,0,189,10,'','',NULL,64978);

-- gameobject_template_locale: 107 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (190769,191107,191111,191118,191952,191954,192189,192190,192478,194115,194119,194120,194121);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(190769,'deDE','Gabe des Ernters','',NULL,18019),
(190769,'esES','Ofrenda del Cosechador','',NULL,18019),
(190769,'esMX','Ofrenda del Cosechador','',NULL,18019),
(190769,'frFR','Don du moissonneur','',NULL,18019),
(190769,'koKR','영혼 착취자의 선물','',NULL,18019),
(190769,'ruRU','Дар урожая','',NULL,18019),
(190769,'zhCN','收割者的礼物','',NULL,18019),
(190769,'zhTW','收割者的禮物','',NULL,18019),
(191107,'deDE','Königsplatz','',NULL,18019),
(191107,'esES','Plaza del Rey','',NULL,18019),
(191107,'esMX','Plaza del Rey','',NULL,18019),
(191107,'frFR','Place du Roi','',NULL,18019),
(191107,'koKR','왕의 광장','',NULL,18019),
(191107,'ruRU','Королевская площадь','',NULL,18019),
(191107,'zhCN','国王广场','',NULL,18019),
(191107,'zhTW','國王廣場','',NULL,18019),
(191111,'deDE','Stocktons Geheimversteck','',NULL,18019),
(191111,'esES','Alijo secreto de Stockton','',NULL,18019),
(191111,'esMX','Alijo secreto de Stockton','',NULL,18019),
(191111,'frFR','Planque secrète de Stockton','',NULL,18019),
(191111,'koKR','스톡톤의 은신처','',NULL,18019),
(191111,'ruRU','Заначка Стоктона','',NULL,18019),
(191111,'zhCN','斯多克顿的秘密酒窖','',NULL,18019),
(191111,'zhTW','斯托克頓的秘密基地','',NULL,18019),
(191118,'deDE','Kreuzzüglerplatz','',NULL,18019),
(191118,'esES','Plaza de los Cruzados','',NULL,18019),
(191118,'esMX','Plaza de los Cruzados','',NULL,18019),
(191118,'frFR','Place des Croisés','',NULL,18019),
(191118,'koKR','십자군 광장','',NULL,18019),
(191118,'ruRU','Площадь рыцарей','',NULL,18019),
(191118,'zhCN','十字军广场','',NULL,18019),
(191118,'zhTW','十字軍廣場','',NULL,18019),
(191952,'deDE','Briefkasten','',NULL,18019),
(191952,'esES','Buzón','',NULL,18019),
(191952,'esMX','Buzón','',NULL,18019),
(191952,'frFR','Boîte aux lettres','',NULL,18019),
(191952,'itIT','Cassetta della Posta','','',56819),
(191952,'koKR','우체통','',NULL,18019),
(191952,'ruRU','Почтовый ящик','',NULL,18019),
(191952,'zhCN','邮箱','',NULL,18019),
(191952,'zhTW','郵箱','',NULL,18019),
(191954,'deDE','Briefkasten','',NULL,18019),
(191954,'esES','Buzón','',NULL,18019),
(191954,'esMX','Buzón','',NULL,18019),
(191954,'frFR','Boîte aux lettres','',NULL,18019),
(191954,'itIT','Cassetta della Posta','','',56819),
(191954,'koKR','우체통','',NULL,18019),
(191954,'ruRU','Почтовый ящик','',NULL,18019),
(191954,'zhCN','邮箱','',NULL,18019),
(191954,'zhTW','郵箱','',NULL,18019),
(192189,'deDE','Immerfrostscherbe','',NULL,18019),
(192189,'esES','Fragmento de siemprescarcha','',NULL,18019),
(192189,'esMX','Fragmento de siemprescarcha','',NULL,18019),
(192189,'frFR','Eclat permagivre','',NULL,18019),
(192189,'koKR','영원의 서리 조각','',NULL,18019),
(192189,'ruRU','Осколок Вечного льда','',NULL,18019),
(192189,'zhCN','永冻碎片','',NULL,18019),
(192189,'zhTW','永霜裂片','',NULL,18019),
(192190,'deDE','Immerfrostscherbe','',NULL,18019),
(192190,'esES','Fragmento de siemprescarcha','',NULL,18019),
(192190,'esMX','Fragmento de siemprescarcha','',NULL,18019),
(192190,'frFR','Eclat permagivre','',NULL,18019),
(192190,'koKR','영원의 서리 조각','',NULL,18019),
(192190,'ruRU','Осколок Вечного льда','',NULL,18019),
(192190,'zhCN','永冻碎片','',NULL,18019),
(192190,'zhTW','永霜裂片','',NULL,18019),
(192478,'deDE','Freudenfeuer','',NULL,18019),
(192478,'esES','Fogata','',NULL,18019),
(192478,'esMX','Fogata','',NULL,18019),
(192478,'frFR','Feu de joie','',NULL,18019),
(192478,'koKR','화톳불','',NULL,18019),
(192478,'ruRU','Большой костер','',NULL,18019),
(192478,'zhCN','篝火','',NULL,18019),
(192478,'zhTW','營火','',NULL,18019),
(194115,'deDE','Schuhputzstuhl','',NULL,63305),
(194115,'esES','Asiento de limpiabotas','',NULL,18019),
(194115,'esMX','Asiento de limpiabotas','',NULL,18019),
(194115,'frFR','Fauteuil de cireur de chaussure','',NULL,18019),
(194115,'itIT','Sedia del Lustrascarpe','','',56819),
(194115,'koKR','구두닦이 의자','',NULL,18019),
(194115,'ruRU','Сиденье для чистки обуви','',NULL,18019),
(194115,'zhCN','擦鞋座','',NULL,18019),
(194115,'zhTW','擦鞋座','',NULL,18019),
(194119,'deDE','Eimer mit Süßigkeiten','',NULL,18019),
(194119,'esES','Cubo de caramelos','',NULL,18019),
(194119,'esMX','Cubo de caramelos','',NULL,18019),
(194119,'frFR','Seau de bonbons','',NULL,18019),
(194119,'koKR','사탕 바구니','',NULL,18019),
(194119,'ruRU','Кулек конфет','',NULL,18019),
(194119,'zhCN','糖罐','',NULL,18019),
(194119,'zhTW','糖果桶','',NULL,18019),
(194120,'deDE','Bärenkäfig','',NULL,18019),
(194120,'esES','Jaula de oso','',NULL,18019),
(194120,'esMX','Jaula de oso','',NULL,18019),
(194120,'frFR','Cage à ours','',NULL,18019),
(194120,'koKR','곰 우리','',NULL,18019),
(194120,'ruRU','Клетка для медведя','',NULL,18019),
(194120,'zhCN','熊笼','',NULL,18019),
(194120,'zhTW','熊籠','',NULL,18019),
(194121,'deDE','Leopardenkäfig','',NULL,18019),
(194121,'esES','Jaula de leopardo','',NULL,18019),
(194121,'esMX','Jaula de leopardo','',NULL,18019),
(194121,'frFR','Cage à léopard','',NULL,18019),
(194121,'koKR','표범 우리','',NULL,18019),
(194121,'ruRU','Клетка для минотавра','',NULL,18019),
(194121,'zhCN','豹笼','',NULL,18019),
(194121,'zhTW','獵豹籠','',NULL,18019);

-- gameobject_template_addon: 14 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (190769,191107,191111,191118,191952,191954,192189,192190,192478,194115,194119,194120,194121,194431);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(190769,0,0,0,0,0,0,0,0,0,0,0),
(191107,0,32,0,0,0,0,0,0,0,0,0),
(191111,0,32,0,0,0,0,0,0,0,0,0),
(191118,0,32,0,0,0,0,0,0,0,0,0),
(191952,35,0,0,0,0,0,0,0,0,0,0),
(191954,35,0,0,0,0,0,0,0,0,0,0),
(192189,0,4,0,0,0,0,0,0,0,0,0),
(192190,0,4,0,0,0,0,0,0,0,0,0),
(192478,0,0,0,0,0,0,0,0,0,0,0),
(194115,0,0,0,0,0,0,0,0,0,0,0),
(194119,0,4,0,0,0,0,0,0,0,0,0),
(194120,114,0,0,0,0,0,0,0,0,0,0),
(194121,114,0,0,0,0,0,0,0,0,0,0),
(194431,35,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 189: 2026_12_26_09_world_c189_gameobject_templates.sql =====
-- Кампания 189 «Тальдразус» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191269,192602,192809);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191269,5,8078,'','','','',8.78,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16057),
(192602,8,8303,'Brazier','','','',1.72,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(192809,5,8240,'','','','',1.33,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16309);

-- gameobject_template_locale: 24 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191269,192602,192809);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(191269,'deDE','','',NULL,18019),
(191269,'esES','','',NULL,18019),
(191269,'esMX','','',NULL,18019),
(191269,'frFR','','',NULL,18019),
(191269,'koKR','','',NULL,18019),
(191269,'ruRU','','',NULL,18019),
(191269,'zhCN','','',NULL,18019),
(191269,'zhTW','','',NULL,18019),
(192602,'deDE','Kohlenpfanne','',NULL,18019),
(192602,'esES','Blandón','',NULL,18019),
(192602,'esMX','Blandón','',NULL,18019),
(192602,'frFR','Brasero','',NULL,18019),
(192602,'koKR','화롯불','',NULL,18019),
(192602,'ruRU','Жаровня','',NULL,18019),
(192602,'zhCN','火盆','',NULL,18019),
(192602,'zhTW','火盆','',NULL,18019),
(192809,'deDE','','',NULL,18019),
(192809,'esES','','',NULL,18019),
(192809,'esMX','','',NULL,18019),
(192809,'frFR','','',NULL,18019),
(192809,'koKR','','',NULL,18019),
(192809,'ruRU','','',NULL,18019),
(192809,'zhCN','','',NULL,18019),
(192809,'zhTW','','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (191269,192602,192809);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191269,0,6553632,0,0,0,0,0,0,0,0,0),
(192602,0,0,0,0,0,0,0,0,0,0,0),
(192809,114,32,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 192: 2026_12_26_09_world_c192_gameobject_templates.sql =====
-- Кампания 192 «Важная цель» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (206204);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(206204,5,5351,'Lights x3','','','',2.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,64978);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (206204);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(206204,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 194: 2026_12_26_09_world_c194_gameobject_templates.sql =====
-- Кампания 194 «Искарские клыкарры» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 4 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191855,191858,191862,191863);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191855,8,8200,'Lava','','','',0.73,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54762),
(191858,8,8200,'Lava','','','',0.42,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,49474),
(191862,8,8202,'Fire','','','',0.79,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,49474),
(191863,8,8202,'Fire','','','',1.12,4,10,191370,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,49474);

-- gameobject_template_locale: 32 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191855,191858,191862,191863);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(191855,'deDE','Lava','',NULL,18019),
(191855,'esES','Lava','',NULL,18019),
(191855,'esMX','Lava','',NULL,18019),
(191855,'frFR','Lave','',NULL,18019),
(191855,'koKR','용암','',NULL,18019),
(191855,'ruRU','Лава','',NULL,18019),
(191855,'zhCN','熔岩','',NULL,18019),
(191855,'zhTW','熔岩','',NULL,18019),
(191858,'deDE','Lava','',NULL,18019),
(191858,'esES','Lava','',NULL,18019),
(191858,'esMX','Lava','',NULL,18019),
(191858,'frFR','Lave','',NULL,18019),
(191858,'koKR','용암','',NULL,18019),
(191858,'ruRU','Лава','',NULL,18019),
(191858,'zhCN','熔岩','',NULL,18019),
(191858,'zhTW','熔岩','',NULL,18019),
(191862,'deDE','Feuer','',NULL,18019),
(191862,'esES','Fuego','',NULL,18019),
(191862,'esMX','Fuego','',NULL,18019),
(191862,'frFR','Feu','',NULL,18019),
(191862,'koKR','불길','',NULL,18019),
(191862,'ruRU','Огонь','',NULL,18019),
(191862,'zhCN','火焰','',NULL,18019),
(191862,'zhTW','火焰','',NULL,18019),
(191863,'deDE','Feuer','',NULL,18019),
(191863,'esES','Fuego','',NULL,18019),
(191863,'esMX','Fuego','',NULL,18019),
(191863,'frFR','Feu','',NULL,18019),
(191863,'koKR','불길','',NULL,18019),
(191863,'ruRU','Огонь','',NULL,18019),
(191863,'zhCN','火焰','',NULL,18019),
(191863,'zhTW','火焰','',NULL,18019);

-- gameobject_template_addon: 4 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (191855,191858,191862,191863);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191855,0,0,0,0,0,0,0,0,0,0,0),
(191858,0,0,0,0,0,0,0,0,0,0,0),
(191862,0,0,0,0,0,0,0,0,0,0,0),
(191863,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 197: 2026_12_26_09_world_c197_gameobject_templates.sql =====
-- Кампания 197 «Драконья экспедиция» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (192768,193070);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(192768,5,8259,'','','','',1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16057),
(193070,33,8387,'Nexus Raid Platform','','','',1,0,0,25,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,50,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,54904);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (192768,193070);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(192768,'deDE','','',NULL,18019),
(192768,'esES','','',NULL,18019),
(192768,'esMX','','',NULL,18019),
(192768,'frFR','','',NULL,18019),
(192768,'koKR','','',NULL,18019),
(192768,'ruRU','','',NULL,18019),
(192768,'zhCN','','',NULL,18019),
(192768,'zhTW','','',NULL,18019),
(193070,'deDE','Schlachtzugsplattform des Nexus','',NULL,18019),
(193070,'esES','Plataforma de grupo de El Nexo','',NULL,18019),
(193070,'esMX','Plataforma de grupo de El Nexo','',NULL,18019),
(193070,'frFR','Plateforme du raid sur le Nexus','',NULL,18019),
(193070,'koKR','마력의 탑 공격대 단','',NULL,18019),
(193070,'ruRU','Рейдовая платформа Нексуса','',NULL,18019),
(193070,'zhCN','魔枢团队平台','',NULL,18019),
(193070,'zhTW','奧核之心團隊平台','',NULL,18019);

-- gameobject_template_addon: 2 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (192768,193070);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(192768,114,32,0,0,0,0,0,0,0,0,0),
(193070,1375,1048608,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 200: 2026_12_26_09_world_c200_gameobject_templates.sql =====
-- Кампания 200 «Обсидиановая цитадель» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191131,192548);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191131,5,222,'WotLK Light Map','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192548,5,8074,'Apprentice''s Surgical Table','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191131,192548);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191131,0,0,0,0,0,0,0,0,0,0,0),
(192548,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 207: 2026_12_26_09_world_c207_gameobject_templates.sql =====
-- Кампания 207 «Лазурный Простор» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (190769,191952,191954);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(190769,6,7998,'Gift of the Harvester','','','',1,1635,0,8,52479,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,869,0,'SmartGameObjectAI','',NULL,37176),
(191952,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191954,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_locale: 26 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (190769,191952,191954);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(190769,'deDE','Gabe des Ernters','',NULL,18019),
(190769,'esES','Ofrenda del Cosechador','',NULL,18019),
(190769,'esMX','Ofrenda del Cosechador','',NULL,18019),
(190769,'frFR','Don du moissonneur','',NULL,18019),
(190769,'koKR','영혼 착취자의 선물','',NULL,18019),
(190769,'ruRU','Дар урожая','',NULL,18019),
(190769,'zhCN','收割者的礼物','',NULL,18019),
(190769,'zhTW','收割者的禮物','',NULL,18019),
(191952,'deDE','Briefkasten','',NULL,18019),
(191952,'esES','Buzón','',NULL,18019),
(191952,'esMX','Buzón','',NULL,18019),
(191952,'frFR','Boîte aux lettres','',NULL,18019),
(191952,'itIT','Cassetta della Posta','','',56819),
(191952,'koKR','우체통','',NULL,18019),
(191952,'ruRU','Почтовый ящик','',NULL,18019),
(191952,'zhCN','邮箱','',NULL,18019),
(191952,'zhTW','郵箱','',NULL,18019),
(191954,'deDE','Briefkasten','',NULL,18019),
(191954,'esES','Buzón','',NULL,18019),
(191954,'esMX','Buzón','',NULL,18019),
(191954,'frFR','Boîte aux lettres','',NULL,18019),
(191954,'itIT','Cassetta della Posta','','',56819),
(191954,'koKR','우체통','',NULL,18019),
(191954,'ruRU','Почтовый ящик','',NULL,18019),
(191954,'zhCN','邮箱','',NULL,18019),
(191954,'zhTW','郵箱','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (190769,191952,191954);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(190769,0,0,0,0,0,0,0,0,0,0,0),
(191952,35,0,0,0,0,0,0,0,0,0,0),
(191954,35,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 208: 2026_12_26_09_world_c208_gameobject_templates.sql =====
-- Кампания 208 «Наверстываем!» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (203689,203692,203698);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(203689,5,9648,'Zeppelin Dock','','','',1,0,0,0,1,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(203692,5,9631,'Twilight''s Hammer Barricades Sand 02','','','',1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(203698,5,9637,'Twilight''s Hammer Lamppost 01','','','',1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (203689,203692,203698);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(203689,0,0,0,0,0,0,0,0,0,0,0),
(203692,114,32,0,0,0,0,0,0,0,0,0),
(203698,114,32,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 209: 2026_12_26_09_world_c209_gameobject_templates.sql =====
-- Кампания 209 «Синие драконы» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 8 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (201986,202044,202240,202241,202242,203183,203184,204705);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(201986,0,0,0,0,0,0,0,0,0,0,0),
(202044,0,0,0,0,0,0,0,0,0,0,0),
(202240,94,16,0,0,0,0,0,0,0,0,0),
(202241,94,16,0,0,0,0,0,0,0,0,0),
(202242,0,48,0,0,0,0,0,0,0,0,0),
(203183,0,4,0,0,0,0,0,0,0,0,0),
(203184,0,0,0,0,0,0,0,0,0,0,0),
(204705,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 228: 2026_12_26_09_world_c228_gameobject_templates.sql =====
-- Кампания 228 «Искра пламени Тьмы» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (204717);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(204717,8,9687,'Brazier','','','',1.17,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (204717);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(204717,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 231: 2026_12_26_09_world_c231_gameobject_templates.sql =====
-- Кампания 231 «Хранители Сна» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 10 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (206598,208221,209316,209318,209319,209322,209323,209324,209326,210023);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(206598,0,10107,'Doodad_TolBarad_Gates_01','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(208221,5,251,'Elwynn Hay Stack 01','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,57388),
(209316,10,10769,'The Departure of Dafeng','','','',1,1634,0,0,3000,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209318,0,9779,'Fragment of Jaina''s Staff','Interact','Retrieving','',0.2,0,1690,1,0,23645,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(209319,5,7062,'Darkmoon Prop Tree','','','',0.4,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209322,5,7061,'Darkmoon Prop Forest','','','',0.2,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209323,5,7057,'Darkmoon Prop Stars','','','',0.2,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209324,5,7056,'Darkmoon Prop Road','','','',0.2,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209326,3,10773,'Loose Dogwood Root','','Retrieving','',0.2,1691,0,0,1,0,0,0,0,0,0,0,0,0,0,23645,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,40266,0,0,0,0,80,1,'','',NULL,65893),
(210023,10,11036,'Malted Grain','questinteract','Grabbing','',1,259,0,0,3000,0,1,0,0,0,0,107883,0,0,0,37379,0,0,0,0,0,0,0,13391,1,0,0,0,0,0,0,0,0,0,0,0,58,0,'','',NULL,63305);

-- gameobject_template_addon: 10 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (206598,208221,209316,209318,209319,209322,209323,209324,209326,210023);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(206598,114,32,0,0,0,0,0,0,0,0,0),
(208221,0,0,0,0,0,0,0,0,0,0,0),
(209316,0,0,0,0,0,0,0,0,0,0,0),
(209318,35,32,0,0,0,0,0,0,0,0,0),
(209319,0,0,0,0,0,0,0,0,0,0,0),
(209322,0,0,0,0,0,0,0,0,0,0,0),
(209323,0,0,0,0,0,0,0,0,0,0,0),
(209324,0,0,0,0,0,0,0,0,0,0,0),
(209326,0,65540,0,0,0,0,0,0,0,0,0),
(210023,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 234: 2026_12_26_09_world_c234_gameobject_templates.sql =====
-- Кампания 234 «Наверстываем!» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (206204);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(206204,5,5351,'Lights x3','','','',2.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,64978);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (206204);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(206204,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 256: 2026_12_26_09_world_c256_gameobject_templates.sql =====
-- Кампания 256 «Dragonflight» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 53 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (189565,190769,191102,191103,191107,191111,191118,191131,191160,191269,191952,191954,192189,192190,192469,192472,192478,192547,192548,192558,192602,192809,192812,193051,194115,194119,194120,194121,194431,201986,202044,202240,202241,202242,203183,203184,203385,203454,204184,204694,204705,204713,204819,206598,208221,209316,209318,209319,209322,209323,209324,209326,210023);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(189565,5,725,'Doodad_CommandCenterSign02','','','',0.7459,0,1,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(190769,6,7998,'Gift of the Harvester','','','',1,1635,0,8,52479,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,869,0,'SmartGameObjectAI','',NULL,37176),
(191102,5,681,'The Orphanage','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191103,5,26,'Doodad_WoodSignPointerNice26','','','',1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191107,5,26,'King''s Square','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191111,5,3671,'Stockton''s Secret Stash','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191118,5,26,'Crusaders'' Square','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191131,5,222,'WotLK Light Map','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(191160,5,7438,'Burning Tree Large, Chapter III','','','',4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32722),
(191269,5,8078,'','','','',8.78,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16057),
(191952,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191954,19,8110,'Mailbox','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(192189,3,8247,'Everfrost Shard','','','',0.03,1691,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,25695,0,0,0,0,50,0,'','',NULL,47871),
(192190,3,8247,'Everfrost Shard','','','',0.03,1691,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,25695,0,0,0,0,50,0,'','',NULL,47871),
(192469,8,7748,'Bonfire','','','',0.76,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192472,8,8090,'Bonfire','','','',1.35,4,12,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192478,8,8090,'Bonfire','','','',0.86,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192547,5,8109,'Apprentice''s Alchemy Table','','','',3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220),
(192548,5,8074,'Apprentice''s Surgical Table','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220),
(192558,5,8288,'Bethod''s Sword','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192602,8,8303,'Brazier','','','',1.72,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(192809,5,8240,'','','','',1.33,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16309),
(192812,5,8240,'','','','',2.56,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16309),
(193051,10,7803,'Nerubian Scourge Egg','','Destroying','',1,1691,29808,0,30000,0,1,0,0,0,0,0,0,0,0,24585,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,236,0,'','',NULL,49474),
(194115,7,39,'Shoeshine Seat','','','',1,1,1,0,20892,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'SmartGameObjectAI','',NULL,65893),
(194119,2,98384,'Candy Bucket','','','',1,0,9473,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,425,0,'','',NULL,57388),
(194120,5,4154,'Bear Cage','','','',2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,47884),
(194121,5,4154,'Leopard Cage','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,47884),
(194431,3,242,'Dead Fish','','','',2,57,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,3627,0,0,0,0,189,10,'','',NULL,64978),
(201986,7,622,'Stone Bench','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65727),
(202044,7,622,'Stone Bench','','','',1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65727),
(202240,3,9233,'Deathbringer''s Cache','','','',2.5,1634,28074,0,1,0,0,0,0,0,0,1,1,1,1,0,1,0,0,0,0,63,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16992),
(202241,3,9233,'Deathbringer''s Cache','','','',2.5,1634,0,0,1,0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,31,0,0,0,0,1096,0,0,0,0,89015,0,0,0,0,0,0,'','',NULL,35435),
(202242,10,9295,'Scourge Transporter','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,11013,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1023,30,'','icecrown_citadel_teleport',NULL,65299),
(203183,10,9526,'Ore Heap','','','',1,1895,25677,0,3000,0,0,0,0,0,0,76983,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,34,0,'','',NULL,63305),
(203184,3,2091,'Thelgen Seismograph','','Retrieving','',1.5,93,0,1,0,0,0,24668,0,0,0,0,0,0,0,23645,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,29575,0,0,0,0,15,0,'','',NULL,48069),
(203385,3,6752,'Frozen Artifact','','','',0.25,1912,0,30,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,29658,0,0,0,0,74,0,'','',NULL,63305),
(203454,5,7945,'Shadowmoon Rune 1 (scale x3.00) (Large)','','','',3,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(204184,8,654,'Brazier','','','',0.9785,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,66102),
(204694,8,9687,'Brazier','','','',1.17,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,66102),
(204705,8,9687,'Brazier','','','',1.17,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65560),
(204713,8,9687,'Brazier','','','',1.17,4,10,2061,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,65560),
(204819,22,9146,'Periscope','','','',0.25,82094,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(206598,0,10107,'Doodad_TolBarad_Gates_01','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(208221,5,251,'Elwynn Hay Stack 01','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,57388),
(209316,10,10769,'The Departure of Dafeng','','','',1,1634,0,0,3000,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209318,0,9779,'Fragment of Jaina''s Staff','Interact','Retrieving','',0.2,0,1690,1,0,23645,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(209319,5,7062,'Darkmoon Prop Tree','','','',0.4,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209322,5,7061,'Darkmoon Prop Forest','','','',0.2,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209323,5,7057,'Darkmoon Prop Stars','','','',0.2,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209324,5,7056,'Darkmoon Prop Road','','','',0.2,0,0,0,0,0,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(209326,3,10773,'Loose Dogwood Root','','Retrieving','',0.2,1691,0,0,1,0,0,0,0,0,0,0,0,0,0,23645,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,40266,0,0,0,0,80,1,'','',NULL,65893),
(210023,10,11036,'Malted Grain','questinteract','Grabbing','',1,259,0,0,3000,0,1,0,0,0,0,107883,0,0,0,37379,0,0,0,0,0,0,0,13391,1,0,0,0,0,0,0,0,0,0,0,0,58,0,'','',NULL,63305);

-- gameobject_template_locale: 255 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (189565,190769,191102,191103,191107,191111,191118,191131,191160,191269,191952,191954,192189,192190,192469,192472,192478,192547,192548,192558,192602,192809,192812,193051,194115,194119,194120,194121,201986,202044,202240,202241,202242,204694);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(189565,'deDE','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'esES','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'esMX','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'frFR','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'koKR','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'ruRU','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'zhCN','Doodad_CommandCenterSign02','',NULL,18019),
(189565,'zhTW','Doodad_CommandCenterSign02','',NULL,18019),
(190769,'deDE','Gabe des Ernters','',NULL,18019),
(190769,'esES','Ofrenda del Cosechador','',NULL,18019),
(190769,'esMX','Ofrenda del Cosechador','',NULL,18019),
(190769,'frFR','Don du moissonneur','',NULL,18019),
(190769,'koKR','영혼 착취자의 선물','',NULL,18019),
(190769,'ruRU','Дар урожая','',NULL,18019),
(190769,'zhCN','收割者的礼物','',NULL,18019),
(190769,'zhTW','收割者的禮物','',NULL,18019),
(191102,'deDE','Das Waisenhaus','',NULL,18019),
(191102,'esES','El Orfanato','',NULL,18019),
(191102,'esMX','El Orfanato','',NULL,18019),
(191102,'frFR','L''Orphelinat','',NULL,18019),
(191102,'koKR','보육원','',NULL,18019),
(191102,'ruRU','Сиротский приют','',NULL,18019),
(191102,'zhCN','孤儿院','',NULL,18019),
(191102,'zhTW','孤兒院','',NULL,18019),
(191103,'deDE','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'esES','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'esMX','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'frFR','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'koKR','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'ruRU','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'zhCN','Doodad_WoodSignPointerNice26','',NULL,18019),
(191103,'zhTW','Doodad_WoodSignPointerNice26','',NULL,18019),
(191107,'deDE','Königsplatz','',NULL,18019),
(191107,'esES','Plaza del Rey','',NULL,18019),
(191107,'esMX','Plaza del Rey','',NULL,18019),
(191107,'frFR','Place du Roi','',NULL,18019),
(191107,'koKR','왕의 광장','',NULL,18019),
(191107,'ruRU','Королевская площадь','',NULL,18019),
(191107,'zhCN','国王广场','',NULL,18019),
(191107,'zhTW','國王廣場','',NULL,18019),
(191111,'deDE','Stocktons Geheimversteck','',NULL,18019),
(191111,'esES','Alijo secreto de Stockton','',NULL,18019),
(191111,'esMX','Alijo secreto de Stockton','',NULL,18019),
(191111,'frFR','Planque secrète de Stockton','',NULL,18019),
(191111,'koKR','스톡톤의 은신처','',NULL,18019),
(191111,'ruRU','Заначка Стоктона','',NULL,18019),
(191111,'zhCN','斯多克顿的秘密酒窖','',NULL,18019),
(191111,'zhTW','斯托克頓的秘密基地','',NULL,18019),
(191118,'deDE','Kreuzzüglerplatz','',NULL,18019),
(191118,'esES','Plaza de los Cruzados','',NULL,18019),
(191118,'esMX','Plaza de los Cruzados','',NULL,18019),
(191118,'frFR','Place des Croisés','',NULL,18019),
(191118,'koKR','십자군 광장','',NULL,18019),
(191118,'ruRU','Площадь рыцарей','',NULL,18019),
(191118,'zhCN','十字军广场','',NULL,18019),
(191118,'zhTW','十字軍廣場','',NULL,18019),
(191131,'deDE','WotLK Light Map','',NULL,18019),
(191131,'esES','WotLK Light Map','',NULL,18019),
(191131,'esMX','WotLK Light Map','',NULL,18019),
(191131,'frFR','WotLK Light Map','',NULL,18019),
(191131,'koKR','빛의 지도','',NULL,18019),
(191131,'ruRU','WotLK Light Map','',NULL,18019),
(191131,'zhCN','WotLK Light Map','',NULL,18019),
(191131,'zhTW','WotLK光亮地圖','',NULL,18019),
(191160,'deDE','Burning Tree Large, Chapter III','',NULL,18019),
(191160,'esES','Gran árbol ardiente - Capítulo 3','',NULL,18019),
(191160,'esMX','Gran árbol ardiente - Capítulo 3','',NULL,18019),
(191160,'frFR','Grand arbre en feu, Chapitre III','',NULL,18019),
(191160,'koKR','제3장, 불타는 큰 나무','',NULL,18019),
(191160,'ruRU','"Горящее большое дерево", глава III','',NULL,18019),
(191160,'zhCN','Burning Tree Large, Chapter III','',NULL,18019),
(191160,'zhTW','大型燃燒的樹，章節III','',NULL,18019),
(191269,'deDE','','',NULL,18019),
(191269,'esES','','',NULL,18019),
(191269,'esMX','','',NULL,18019),
(191269,'frFR','','',NULL,18019),
(191269,'koKR','','',NULL,18019),
(191269,'ruRU','','',NULL,18019),
(191269,'zhCN','','',NULL,18019),
(191269,'zhTW','','',NULL,18019),
(191952,'deDE','Briefkasten','',NULL,18019),
(191952,'esES','Buzón','',NULL,18019),
(191952,'esMX','Buzón','',NULL,18019),
(191952,'frFR','Boîte aux lettres','',NULL,18019),
(191952,'itIT','Cassetta della Posta','','',56819),
(191952,'koKR','우체통','',NULL,18019),
(191952,'ruRU','Почтовый ящик','',NULL,18019),
(191952,'zhCN','邮箱','',NULL,18019),
(191952,'zhTW','郵箱','',NULL,18019),
(191954,'deDE','Briefkasten','',NULL,18019),
(191954,'esES','Buzón','',NULL,18019),
(191954,'esMX','Buzón','',NULL,18019),
(191954,'frFR','Boîte aux lettres','',NULL,18019),
(191954,'itIT','Cassetta della Posta','','',56819),
(191954,'koKR','우체통','',NULL,18019),
(191954,'ruRU','Почтовый ящик','',NULL,18019),
(191954,'zhCN','邮箱','',NULL,18019),
(191954,'zhTW','郵箱','',NULL,18019),
(192189,'deDE','Immerfrostscherbe','',NULL,18019),
(192189,'esES','Fragmento de siemprescarcha','',NULL,18019),
(192189,'esMX','Fragmento de siemprescarcha','',NULL,18019),
(192189,'frFR','Eclat permagivre','',NULL,18019),
(192189,'koKR','영원의 서리 조각','',NULL,18019),
(192189,'ruRU','Осколок Вечного льда','',NULL,18019),
(192189,'zhCN','永冻碎片','',NULL,18019),
(192189,'zhTW','永霜裂片','',NULL,18019),
(192190,'deDE','Immerfrostscherbe','',NULL,18019),
(192190,'esES','Fragmento de siemprescarcha','',NULL,18019),
(192190,'esMX','Fragmento de siemprescarcha','',NULL,18019),
(192190,'frFR','Eclat permagivre','',NULL,18019),
(192190,'koKR','영원의 서리 조각','',NULL,18019),
(192190,'ruRU','Осколок Вечного льда','',NULL,18019),
(192190,'zhCN','永冻碎片','',NULL,18019),
(192190,'zhTW','永霜裂片','',NULL,18019),
(192469,'deDE','Freudenfeuer','',NULL,18019),
(192469,'esES','Fogata','',NULL,18019),
(192469,'esMX','Fogata','',NULL,18019),
(192469,'frFR','Feu de joie','',NULL,18019),
(192469,'koKR','화톳불','',NULL,18019),
(192469,'ruRU','Большой костер','',NULL,18019),
(192469,'zhCN','篝火','',NULL,18019),
(192469,'zhTW','營火','',NULL,18019),
(192472,'deDE','Freudenfeuer','',NULL,18019),
(192472,'esES','Fogata','',NULL,18019),
(192472,'esMX','Fogata','',NULL,18019),
(192472,'frFR','Feu de joie','',NULL,18019),
(192472,'koKR','화톳불','',NULL,18019),
(192472,'ruRU','Большой костер','',NULL,18019),
(192472,'zhCN','篝火','',NULL,18019),
(192472,'zhTW','營火','',NULL,18019),
(192478,'deDE','Freudenfeuer','',NULL,18019),
(192478,'esES','Fogata','',NULL,18019),
(192478,'esMX','Fogata','',NULL,18019),
(192478,'frFR','Feu de joie','',NULL,18019),
(192478,'koKR','화톳불','',NULL,18019),
(192478,'ruRU','Большой костер','',NULL,18019),
(192478,'zhCN','篝火','',NULL,18019),
(192478,'zhTW','營火','',NULL,18019),
(192547,'deDE','Des Lehrlings Alchemietisch','',NULL,18019),
(192547,'esES','Mesa de alquimia de aprendiz','',NULL,18019),
(192547,'esMX','Mesa de alquimia de aprendiz','',NULL,18019),
(192547,'frFR','Table d''alchimie de l''apprenti','',NULL,18019),
(192547,'koKR','수습생의 연금술 실험대','',NULL,18019),
(192547,'ruRU','Алхимическая таблица ученика','',NULL,18019),
(192547,'zhCN','学徒的炼金台','',NULL,18019),
(192547,'zhTW','學徒的鍊金術工作臺','',NULL,18019),
(192548,'deDE','Des Lehrlings Operationtisch','',NULL,18019),
(192548,'esES','Mesa quirúrgica de aprendiz','',NULL,18019),
(192548,'esMX','Mesa quirúrgica de aprendiz','',NULL,18019),
(192548,'frFR','Table de chirurgie de l''apprenti','',NULL,18019),
(192548,'koKR','수습생의 수술대','',NULL,18019),
(192548,'ruRU','Операционный стол ученика','',NULL,18019),
(192548,'zhCN','学徒的手术台','',NULL,18019),
(192548,'zhTW','學徒的鍊金術工作臺','',NULL,18019),
(192558,'deDE','Bethods Schwert','',NULL,18019),
(192558,'esES','Espada de Bethod','',NULL,18019),
(192558,'esMX','Espada de Bethod','',NULL,18019),
(192558,'frFR','Epée de Bethod','',NULL,18019),
(192558,'koKR','베소드의 검','',NULL,18019),
(192558,'ruRU','Меч Бетода','',NULL,18019),
(192558,'zhCN','贝索德的剑','',NULL,18019),
(192558,'zhTW','貝索德之劍','',NULL,18019),
(192602,'deDE','Kohlenpfanne','',NULL,18019),
(192602,'esES','Blandón','',NULL,18019),
(192602,'esMX','Blandón','',NULL,18019),
(192602,'frFR','Brasero','',NULL,18019),
(192602,'koKR','화롯불','',NULL,18019),
(192602,'ruRU','Жаровня','',NULL,18019),
(192602,'zhCN','火盆','',NULL,18019),
(192602,'zhTW','火盆','',NULL,18019),
(192809,'deDE','','',NULL,18019),
(192809,'esES','','',NULL,18019),
(192809,'esMX','','',NULL,18019),
(192809,'frFR','','',NULL,18019),
(192809,'koKR','','',NULL,18019),
(192809,'ruRU','','',NULL,18019),
(192809,'zhCN','','',NULL,18019),
(192809,'zhTW','','',NULL,18019),
(192812,'deDE','','',NULL,18019),
(192812,'esES','','',NULL,18019),
(192812,'esMX','','',NULL,18019),
(192812,'frFR','','',NULL,18019),
(192812,'koKR','','',NULL,18019),
(192812,'ruRU','','',NULL,18019),
(192812,'zhCN','','',NULL,18019),
(192812,'zhTW','','',NULL,18019),
(193051,'deDE','Ei der Geißelneruber','',NULL,18019),
(193051,'esES','Huevo de la Plaga nerubiano','',NULL,18019),
(193051,'esMX','Huevo de la Plaga nerubiano','',NULL,18019),
(193051,'frFR','Œuf de nérubien du Fléau','',NULL,18019),
(193051,'koKR','네루비안 스컬지 알','',NULL,18019),
(193051,'ruRU','Нерубское яйцо Плети','',NULL,18019),
(193051,'zhCN','天灾蛛魔之卵','',NULL,18019),
(193051,'zhTW','奈幽天譴蛋','',NULL,18019),
(194115,'deDE','Schuhputzstuhl','',NULL,63305),
(194115,'esES','Asiento de limpiabotas','',NULL,18019),
(194115,'esMX','Asiento de limpiabotas','',NULL,18019),
(194115,'frFR','Fauteuil de cireur de chaussure','',NULL,18019),
(194115,'itIT','Sedia del Lustrascarpe','','',56819),
(194115,'koKR','구두닦이 의자','',NULL,18019);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(194115,'ruRU','Сиденье для чистки обуви','',NULL,18019),
(194115,'zhCN','擦鞋座','',NULL,18019),
(194115,'zhTW','擦鞋座','',NULL,18019),
(194119,'deDE','Eimer mit Süßigkeiten','',NULL,18019),
(194119,'esES','Cubo de caramelos','',NULL,18019),
(194119,'esMX','Cubo de caramelos','',NULL,18019),
(194119,'frFR','Seau de bonbons','',NULL,18019),
(194119,'koKR','사탕 바구니','',NULL,18019),
(194119,'ruRU','Кулек конфет','',NULL,18019),
(194119,'zhCN','糖罐','',NULL,18019),
(194119,'zhTW','糖果桶','',NULL,18019),
(194120,'deDE','Bärenkäfig','',NULL,18019),
(194120,'esES','Jaula de oso','',NULL,18019),
(194120,'esMX','Jaula de oso','',NULL,18019),
(194120,'frFR','Cage à ours','',NULL,18019),
(194120,'koKR','곰 우리','',NULL,18019),
(194120,'ruRU','Клетка для медведя','',NULL,18019),
(194120,'zhCN','熊笼','',NULL,18019),
(194120,'zhTW','熊籠','',NULL,18019),
(194121,'deDE','Leopardenkäfig','',NULL,18019),
(194121,'esES','Jaula de leopardo','',NULL,18019),
(194121,'esMX','Jaula de leopardo','',NULL,18019),
(194121,'frFR','Cage à léopard','',NULL,18019),
(194121,'koKR','표범 우리','',NULL,18019),
(194121,'ruRU','Клетка для минотавра','',NULL,18019),
(194121,'zhCN','豹笼','',NULL,18019),
(194121,'zhTW','獵豹籠','',NULL,18019),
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
(202242,'zhTW','天譴傳送門','',NULL,18019),
(204694,'deDE','Kohlenpfanne','','',65560),
(204694,'itIT','Braciere','','',56647);

-- gameobject_template_addon: 53 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (189565,190769,191102,191103,191107,191111,191118,191131,191160,191269,191952,191954,192189,192190,192469,192472,192478,192547,192548,192558,192602,192809,192812,193051,194115,194119,194120,194121,194431,201986,202044,202240,202241,202242,203183,203184,203385,203454,204184,204694,204705,204713,204819,206598,208221,209316,209318,209319,209322,209323,209324,209326,210023);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(189565,0,0,0,0,0,0,0,0,0,0,0),
(190769,0,0,0,0,0,0,0,0,0,0,0),
(191102,0,32,0,0,0,0,0,0,0,0,0),
(191103,0,0,0,0,0,0,0,0,0,0,0),
(191107,0,32,0,0,0,0,0,0,0,0,0),
(191111,0,32,0,0,0,0,0,0,0,0,0),
(191118,0,32,0,0,0,0,0,0,0,0,0),
(191131,0,0,0,0,0,0,0,0,0,0,0),
(191160,0,6553632,0,0,0,0,0,0,0,0,0),
(191269,0,6553632,0,0,0,0,0,0,0,0,0),
(191952,35,0,0,0,0,0,0,0,0,0,0),
(191954,35,0,0,0,0,0,0,0,0,0,0),
(192189,0,4,0,0,0,0,0,0,0,0,0),
(192190,0,4,0,0,0,0,0,0,0,0,0),
(192469,0,0,0,0,0,0,0,0,0,0,0),
(192472,0,0,0,0,0,0,0,0,0,0,0),
(192478,0,0,0,0,0,0,0,0,0,0,0),
(192547,0,0,0,0,0,0,0,0,0,0,0),
(192548,0,0,0,0,0,0,0,0,0,0,0),
(192558,0,0,0,0,0,0,0,0,0,0,0),
(192602,0,0,0,0,0,0,0,0,0,0,0),
(192809,114,32,0,0,0,0,0,0,0,0,0),
(192812,114,32,0,0,0,0,0,0,0,0,0),
(193051,0,5,0,0,0,0,0,0,0,0,0),
(194115,0,0,0,0,0,0,0,0,0,0,0),
(194119,0,4,0,0,0,0,0,0,0,0,0),
(194120,114,0,0,0,0,0,0,0,0,0,0),
(194121,114,0,0,0,0,0,0,0,0,0,0),
(194431,35,0,0,0,0,0,0,0,0,0,0),
(201986,0,0,0,0,0,0,0,0,0,0,0),
(202044,0,0,0,0,0,0,0,0,0,0,0),
(202240,94,16,0,0,0,0,0,0,0,0,0),
(202241,94,16,0,0,0,0,0,0,0,0,0),
(202242,0,48,0,0,0,0,0,0,0,0,0),
(203183,0,4,0,0,0,0,0,0,0,0,0),
(203184,0,0,0,0,0,0,0,0,0,0,0),
(203385,0,4,0,0,0,0,0,0,0,0,0),
(203454,114,32,0,0,0,0,0,0,0,0,0),
(204184,0,0,0,0,0,0,0,0,0,0,0),
(204694,0,0,0,0,0,0,0,0,0,0,0),
(204705,0,0,0,0,0,0,0,0,0,0,0),
(204713,0,0,0,0,0,0,0,0,0,0,0),
(204819,0,0,0,0,0,0,0,0,0,0,0),
(206598,114,32,0,0,0,0,0,0,0,0,0),
(208221,0,0,0,0,0,0,0,0,0,0,0),
(209316,0,0,0,0,0,0,0,0,0,0,0),
(209318,35,32,0,0,0,0,0,0,0,0,0),
(209319,0,0,0,0,0,0,0,0,0,0,0),
(209322,0,0,0,0,0,0,0,0,0,0,0),
(209323,0,0,0,0,0,0,0,0,0,0,0),
(209324,0,0,0,0,0,0,0,0,0,0,0),
(209326,0,65540,0,0,0,0,0,0,0,0,0),
(210023,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 258: 2026_12_26_09_world_c258_gameobject_templates.sql =====
-- Кампания 258 «Род зеленых драконов» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (192547,192558);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(192547,5,8109,'Apprentice''s Alchemy Table','','','',3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,34220),
(192558,5,8288,'Bethod''s Sword','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (192547,192558);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(192547,0,0,0,0,0,0,0,0,0,0,0),
(192558,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 273: 2026_12_26_09_world_c273_gameobject_templates.sql =====
-- Кампания 273 «Экскурс в историю тренировка» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 1 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (192153);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(192153,8,5974,'Bonfire','','','',1.35,4,12,179900,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305);

-- gameobject_template_locale: 8 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (192153);
INSERT INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(192153,'deDE','Freudenfeuer','',NULL,18019),
(192153,'esES','Fogata','',NULL,18019),
(192153,'esMX','Fogata','',NULL,18019),
(192153,'frFR','Feu de joie','',NULL,18019),
(192153,'koKR','화톳불','',NULL,18019),
(192153,'ruRU','Большой костер','',NULL,18019),
(192153,'zhCN','篝火','',NULL,18019),
(192153,'zhTW','營火','',NULL,18019);

-- gameobject_template_addon: 1 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (192153);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(192153,0,0,0,0,0,0,0,0,0,0,0);

-- ===== Campaign 312: 2026_12_26_09_world_c312_gameobject_templates.sql =====
-- Кампания 312 «The War Within» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 15 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (210873,210878,211774,211775,211783,212177,212528,213191,213630,216658,216659,216660,216669,216720,217165);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(210873,3,7409,'Yu-Ping Soup Cauldron','','','',4,1691,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,41422,0,0,0,0,58,0,'','',NULL,63305),
(210878,5,222,'Map','','','',1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(211774,15,11593,'Raft','','','',1,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(211775,0,2230,'Jade Mines Rubble Hao Mann (Invs 1)','','','',0.3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,44730),
(211783,5,11596,'Curious Text','','','',1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,27377),
(212177,25,6291,'Spinefish School','','','',1,4,0,3,5,1628,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,860,0,'','',NULL,63305),
(212528,10,11587,'Fish Tales','','Reading','',0.35,93,0,0,3000,0,0,0,0,0,0,126383,0,0,0,24589,0,0,0,0,0,0,0,16604,1,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,22522),
(213191,22,11383,'Bird Feed','','','',0.7,123945,0,0,0,0,17580,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,27326),
(213630,7,11761,'Bench','','','',1,1,1,0,5680084,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(216658,5,11865,'Horde Table - Extra Small','','','',0.7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(216659,8,327,'Dwarven Construction Site','','','',1,1801,30,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(216660,0,13451,'AK Test Divine Bell','','','',1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(216669,8,327,'Horde Table','','','',1,1802,10,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(216720,22,8111,'Portal to Dalaran','','','',1,135253,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(217165,5,12718,'Perimeter Ward, Mogu Lamppost','','','',0.5,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,44730);

-- gameobject_template_addon: 15 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (210873,210878,211774,211775,211783,212177,212528,213191,213630,216658,216659,216660,216669,216720,217165);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(210873,0,0,0,0,0,0,0,0,0,0,0),
(210878,0,0,0,0,0,0,0,0,0,0,0),
(211774,0,1048576,0,0,0,0,0,0,0,0,0),
(211775,0,0,0,0,0,0,0,0,0,0,0),
(211783,0,0,0,0,0,0,0,0,0,0,0),
(212177,0,0,0,0,0,0,0,0,0,0,0),
(212528,0,0,0,0,0,0,0,0,0,0,0),
(213191,0,0,0,0,0,0,0,0,0,0,0),
(213630,0,0,0,0,0,0,0,0,0,0,0),
(216658,0,0,0,0,0,0,0,0,0,0,0),
(216659,0,0,0,0,0,0,0,0,0,0,0),
(216660,0,0,0,0,0,0,0,0,0,0,0),
(216669,0,0,0,0,0,0,0,0,0,0,0),
(216720,0,0,0,0,0,0,0,0,0,0,0),
(217165,0,0,0,0,0,0,0,0,0,0,0);
