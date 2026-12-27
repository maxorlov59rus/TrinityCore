-- Кампания 334 «Лазурный Простор» — шаблоны существ (world DB): creature_template, creature_template_locale, creature_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: 1 строк
DELETE FROM `creature_template` WHERE `entry` IN (199991);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(199991,0,0,'Dragon Locator','',NULL,NULL,'inspect',0,0,35,0,1,1.1429,1,0,0,0,0,1,1,1,0,0,0,0,0,7,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497);

-- creature_template_locale: 10 строк
DELETE FROM `creature_template_locale` WHERE `entry` IN (199991);
INSERT IGNORE INTO `creature_template_locale` (`entry`, `locale`, `Name`, `NameAlt`, `Title`, `TitleAlt`, `VerifiedBuild`) VALUES
(199991,'deDE','Drachenfinder',NULL,NULL,NULL,69497),
(199991,'esES','Localizador de dragones',NULL,NULL,NULL,69497),
(199991,'esMX','Ubicador dracónico',NULL,NULL,NULL,69497),
(199991,'frFR','Localisateur de Dragons',NULL,NULL,NULL,69497),
(199991,'itIT','Localizzatore di Draghi',NULL,NULL,NULL,69497),
(199991,'koKR','용 추적자',NULL,NULL,NULL,69587),
(199991,'ptBR','Localizador de Dragão',NULL,NULL,NULL,69497),
(199991,'ruRU','Драконоискатель',NULL,NULL,NULL,69587),
(199991,'zhCN','巨龙定位器',NULL,NULL,NULL,69587),
(199991,'zhTW','巨龍定位器',NULL,NULL,NULL,69587);
