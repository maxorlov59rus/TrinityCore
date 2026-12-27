-- Кампания 124 «Рощи Арденвельда» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 3 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (179922,180061,180436);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(179922,3,216,'Vessel of Tainted Blood','','Collecting','',0.5,43,0,0,1,0,0,0,0,0,0,0,0,0,0,19676,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,16926,0,0,0,0,20,0,'','',NULL,63305),
(180061,1,6254,'Contested Banner','','','',1,0,1955,0,180102,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','',NULL,-18019),
(180436,3,6419,'Twilight Tablet Fragment','','Collecting','',0.25,93,0,0,1,0,0,0,180583,0,0,0,0,0,0,19676,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,17350,0,0,0,0,36,0,'','',NULL,47871);

-- gameobject_template_locale: 24 строк
DELETE FROM `gameobject_template_locale` WHERE `entry` IN (179922,180061,180436);
INSERT IGNORE INTO `gameobject_template_locale` (`entry`, `locale`, `name`, `castBarCaption`, `unk1`, `VerifiedBuild`) VALUES
(179922,'deDE','Gefäß mit besudeltem Blut','',NULL,18019),
(179922,'esES','Vasija de sangre corrupta','',NULL,18019),
(179922,'esMX','Vasija de sangre corrupta','',NULL,18019),
(179922,'frFR','Calice de sang corrompu','',NULL,18019),
(179922,'koKR','얼룩진 피가 담긴 용기','',NULL,18019),
(179922,'ruRU','Сосуд с порченой кровью','',NULL,18019),
(179922,'zhCN','腐化之血','',NULL,18019),
(179922,'zhTW','腐化之血','',NULL,18019),
(180061,'deDE','Umkämpftes Banner','',NULL,18019),
(180061,'esES','Estandarte de enfrentamiento','',NULL,18019),
(180061,'esMX','Estandarte de enfrentamiento','',NULL,18019),
(180061,'frFR','Bannière disputée','',NULL,18019),
(180061,'koKR','분쟁 깃발','',NULL,18019),
(180061,'ruRU','Оспариваемый флаг','',NULL,18019),
(180061,'zhCN','争夺中的军旗','',NULL,18019),
(180061,'zhTW','爭奪中的旌旗','',NULL,18019),
(180436,'deDE','Zwielichtschrifttafelfragment','',NULL,18019),
(180436,'esES','Fragmentos de tablilla Crepuscular','',NULL,18019),
(180436,'esMX','Fragmentos de tablilla Crepuscular','',NULL,18019),
(180436,'frFR','Fragment de la tablette du Crépuscule','',NULL,18019),
(180436,'koKR','황혼의 서판 조각','',NULL,18019),
(180436,'ruRU','Фрагмент сумеречной таблички','',NULL,18019),
(180436,'zhCN','暮光石板碎片','',NULL,18019),
(180436,'zhTW','暮光石碑碎片','',NULL,18019);

-- gameobject_template_addon: 3 строк
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (179922,180061,180436);
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(179922,0,4,0,0,0,0,0,0,0,0,0),
(180061,84,32,0,0,0,0,0,0,0,0,0),
(180436,35,4,0,0,0,0,0,0,0,0,0);
