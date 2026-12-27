-- Кампания 345 «Лазурный Простор» — шаблоны существ (world DB): creature_template, creature_template_locale, creature_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: 1 строк
DELETE FROM `creature_template` WHERE `entry` IN (247407);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(247407,0,0,'Scalecommander Emberthal',NULL,'The Ebon Scales',NULL,NULL,0,0,35,0,1,1.1429,1,0,0,0,0,1,1,2,0,0,0,0,0,7,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497);

-- creature_template_locale: 10 строк
DELETE FROM `creature_template_locale` WHERE `entry` IN (247407);
INSERT IGNORE INTO `creature_template_locale` (`entry`, `locale`, `Name`, `NameAlt`, `Title`, `TitleAlt`, `VerifiedBuild`) VALUES
(247407,'deDE','Schuppenkommandantin Glutthal',NULL,'Die Schwarzschuppen',NULL,69497),
(247407,'esES','Escamandante Pavethal',NULL,'Escamas de Ébano',NULL,69497),
(247407,'esMX','Dracomandante Brasathal',NULL,'Las Escamas de Ébano',NULL,69497),
(247407,'frFR','Squammandante Ardenthal',NULL,'Les Écailles d’ébène',NULL,69497),
(247407,'itIT','Comandante delle Scaglie Bracithal',NULL,'Scaglie d''Ebano',NULL,69497),
(247407,'koKR','비늘사령관 엠버탈',NULL,'칠흑의 비늘',NULL,69587),
(247407,'ptBR','Comandante-de-escama Brasathal',NULL,'Escamas de Ébano',NULL,69497),
(247407,'ruRU','Дракомандир Эмберталь',NULL,'Черная Чешуя',NULL,69587),
(247407,'zhCN','鳞长安波莎',NULL,'乌鳞营',NULL,69587),
(247407,'zhTW','龍隊指揮官安珀莎',NULL,'黯鱗龍隊',NULL,69587);
