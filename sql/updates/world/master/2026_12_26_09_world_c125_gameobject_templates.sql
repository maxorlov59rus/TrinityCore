-- Кампания 125 «Кампания Темных Земель» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 2 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (178558,180050);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(178558,5,5316,'Christmas Tree (Large Snowy)','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,52649),
(180050,5,6156,'Bread French Half','','','',1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,57388);

-- gameobject_template_locale: 16 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (178558,180050);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(178558,'deDE','Weihnachtsbaum (groß, verschneit)','',NULL,18019),
(178558,'esES','Árbol de Navidad (grande con nieve)','',NULL,18019),
(178558,'esMX','Árbol de Navidad (grande con nieve)','',NULL,18019),
(178558,'frFR','Arbre de Noël (Grand enneigé)','',NULL,18019),
(178558,'koKR','크리스마스 트리','',NULL,18019),
(178558,'ruRU','Рождественская елка (большая, в снегу)','',NULL,18019),
(178558,'zhCN','圣诞树（大型多雪）','',NULL,18019),
(178558,'zhTW','聖誕樹(大型多雪)','',NULL,18019),
(180050,'deDE','halbes französisches Brot','',NULL,18019),
(180050,'esES','Media barra de pan','',NULL,18019),
(180050,'esMX','Media barra de pan','',NULL,18019),
(180050,'frFR','Demi-baguette','',NULL,18019),
(180050,'koKR','빵 조각','',NULL,18019),
(180050,'ruRU','Половинка рогалика','',NULL,18019),
(180050,'zhCN','Bread French Half','',NULL,18019),
(180050,'zhTW','半條法國麵包','',NULL,18019);

-- gameobject_template_addon: 2 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (178558,180050);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(178558,0,0,0,0,0,0,0,0,0,0,0),
(180050,0,0,0,0,0,0,0,0,0,0,0);
