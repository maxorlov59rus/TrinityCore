-- Кампания 231 «Хранители Сна» — шаблоны объектов (world DB): gameobject_template, gameobject_template_locale, gameobject_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- gameobject_template: 10 строк
DELETE FROM `gameobject_template` WHERE `entry` IN (206598,208221,209316,209318,209319,209322,209323,209324,209326,210023);
INSERT IGNORE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `Data34`, `ContentTuningId`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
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
INSERT IGNORE INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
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
