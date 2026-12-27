-- Кампания 155 «9.0 кампании ковенантов, глава 3 – Взгляд во Тьму» — шаблоны существ (world DB): creature_template, creature_template_locale, creature_template_addon
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: 4 строк
DELETE FROM `creature_template` WHERE `entry` IN (167591,172789,172790,173102);
INSERT IGNORE INTO `creature_template` (`entry`, `KillCredit1`, `KillCredit2`, `name`, `femaleName`, `subname`, `TitleAlt`, `IconName`, `RequiredExpansion`, `VignetteID`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `Classification`, `dmgschool`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `unit_flags3`, `family`, `trainer_class`, `type`, `VehicleId`, `AIName`, `MovementType`, `ExperienceModifier`, `RacialLeader`, `movementId`, `WidgetSetID`, `WidgetSetUnitConditionID`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(167591,0,0,'Helm of Domination','',NULL,NULL,'questinteract',0,0,35,0,1,1,1,0,0,2000,2000,1,1,1,768,67110912,0,0,0,10,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497),
(172789,0,0,'Kill Credit','',NULL,NULL,NULL,0,0,35,0,1,1.1429,1,0,0,0,2000,1,1,1,0,0,0,0,0,10,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497),
(172790,0,0,'Kill Credit','',NULL,NULL,NULL,0,0,35,0,1,1.1429,1,0,0,0,2000,1,1,1,0,0,0,0,0,10,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497),
(173102,0,0,'Bolvar Peering Credit','',NULL,NULL,NULL,0,0,35,0,1,1.1429,1,0,0,0,2000,1,1,1,0,0,0,0,0,10,0,'',0,1,0,0,0,0,1,0,0,'',NULL,69497);

-- creature_template_locale: 40 строк
DELETE FROM `creature_template_locale` WHERE `entry` IN (167591,172789,172790,173102);
INSERT IGNORE INTO `creature_template_locale` (`entry`, `locale`, `Name`, `NameAlt`, `Title`, `TitleAlt`, `VerifiedBuild`) VALUES
(167591,'deDE','Helm der Herrschaft',NULL,NULL,NULL,69497),
(167591,'esES','Yelmo de dominación',NULL,NULL,NULL,69497),
(167591,'esMX','Yelmo de dominación',NULL,NULL,NULL,69497),
(167591,'frFR','Heaume de domination',NULL,NULL,NULL,69497),
(167591,'itIT','Elmo del Dominio',NULL,NULL,NULL,69497),
(167591,'koKR','지배의 투구',NULL,NULL,NULL,69587),
(167591,'ptBR','Elmo da Dominação',NULL,NULL,NULL,69497),
(167591,'ruRU','Шлем Господства',NULL,NULL,NULL,69587),
(167591,'zhCN','统御头盔',NULL,NULL,NULL,69587),
(167591,'zhTW','統御之盔',NULL,NULL,NULL,69587),
(172789,'deDE','Kill Credit',NULL,NULL,NULL,69497),
(172789,'esES','Crédito de muerte',NULL,NULL,NULL,69497),
(172789,'esMX','Kill Credit',NULL,NULL,NULL,69497),
(172789,'frFR','Kill Credit',NULL,NULL,NULL,69497),
(172789,'itIT','Kill Credit',NULL,NULL,NULL,69497),
(172789,'koKR','Kill Credit',NULL,NULL,NULL,69587),
(172789,'ptBR','Kill Credit',NULL,NULL,NULL,69497),
(172789,'ruRU','Kill Credit',NULL,NULL,NULL,69587),
(172789,'zhCN','Kill Credit',NULL,NULL,NULL,69587),
(172789,'zhTW','Kill Credit',NULL,NULL,NULL,69587),
(172790,'deDE','Kill Credit',NULL,NULL,NULL,69497),
(172790,'esES','Crédito de muerte',NULL,NULL,NULL,69497),
(172790,'esMX','Kill Credit',NULL,NULL,NULL,69497),
(172790,'frFR','Kill Credit',NULL,NULL,NULL,69497),
(172790,'itIT','Kill Credit',NULL,NULL,NULL,69497),
(172790,'koKR','Kill Credit',NULL,NULL,NULL,69587),
(172790,'ptBR','Kill Credit',NULL,NULL,NULL,69497),
(172790,'ruRU','Kill Credit',NULL,NULL,NULL,69587),
(172790,'zhCN','Kill Credit',NULL,NULL,NULL,69587),
(172790,'zhTW','Kill Credit',NULL,NULL,NULL,69587),
(173102,'deDE','Bolvar Peering Credit',NULL,NULL,NULL,69497),
(173102,'esES','Bolvar Peering Credit',NULL,NULL,NULL,69497),
(173102,'esMX','Bolvar Peering Credit',NULL,NULL,NULL,69497),
(173102,'frFR','Bolvar Peering Credit',NULL,NULL,NULL,69497),
(173102,'itIT','Bolvar Peering Credit',NULL,NULL,NULL,69497),
(173102,'koKR','Bolvar Peering Credit',NULL,NULL,NULL,69587),
(173102,'ptBR','Bolvar Peering Credit',NULL,NULL,NULL,69497),
(173102,'ruRU','Bolvar Peering Credit',NULL,NULL,NULL,69587),
(173102,'zhCN','Bolvar Peering Credit',NULL,NULL,NULL,69587),
(173102,'zhTW','Bolvar Peering Credit',NULL,NULL,NULL,69587);
