-- Кампания 166 «Равнины Он''ары» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 7 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (191102,191103,191160,192469,192472,192812,193051);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(191102,5,681,'The Orphanage','','','',1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191103,5,26,'Doodad_WoodSignPointerNice26','','','',1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,63305),
(191160,5,7438,'Burning Tree Large, Chapter III','','','',4,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,32722),
(192469,8,7748,'Bonfire','','','',0.76,4,10,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192472,8,8090,'Bonfire','','','',1.35,4,12,2066,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(192812,5,8240,'','','','',2.56,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,16309),
(193051,10,7803,'Nerubian Scourge Egg','','Destroying','',1,1691,29808,0,30000,0,1,0,0,0,0,0,0,0,0,24585,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,236,0,'','',NULL,49474);

-- gameobject_template_locale: 56 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (191102,191103,191160,192469,192472,192812,193051);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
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
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(191102,0,32,0,0,0,0,0,0,0,0,0),
(191103,0,0,0,0,0,0,0,0,0,0,0),
(191160,0,6553632,0,0,0,0,0,0,0,0,0),
(192469,0,0,0,0,0,0,0,0,0,0,0),
(192472,0,0,0,0,0,0,0,0,0,0,0),
(192812,114,32,0,0,0,0,0,0,0,0,0),
(193051,0,5,0,0,0,0,0,0,0,0,0);
