-- Кампания 346 «Лазурный Простор» — шаблоны существ (world DB): creature_template, creature_template_locale, creature_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: 1 строк
DELETE FROM `creature_template` WHERE `entry` IN (247943);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(247943,0,0,'[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,NULL,0,0,35,0,1,1.1429,1,0,0,0,0,1,1,1,0,0,0,0,0,10,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497);

-- creature_template_locale: 10 строк
DELETE FROM `creature_template_locale` WHERE `entry` IN (247943);
INSERT IGNORE INTO `creature_template_locale` (`entry`, `locale`, `Name`, `NameAlt`, `Title`, `TitleAlt`, `VerifiedBuild`) VALUES
(247943,'deDE','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69497),
(247943,'esES','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69497),
(247943,'esMX','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69497),
(247943,'frFR','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69497),
(247943,'itIT','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69497),
(247943,'koKR','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69587),
(247943,'ptBR','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69497),
(247943,'ruRU','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69587),
(247943,'zhCN','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69587),
(247943,'zhTW','[DNT] Kill Credit: Speak to Alexstrasza',NULL,NULL,NULL,69587);
