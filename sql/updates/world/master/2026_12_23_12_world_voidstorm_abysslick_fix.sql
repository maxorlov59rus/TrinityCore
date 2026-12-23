SET NAMES utf8mb4;

-- Abysslick (264213): подтверждённый kill-credit квеста 91700 «Darkness Unmade».
UPDATE `creature_template`
SET `KillCredit1` = 248165
WHERE `entry` = 264213;

-- Уточнённые шансы уникальных дропов Abysslick по Wowhead/гайдам.
DELETE FROM `creature_loot_template` WHERE `Entry` = 264213;

INSERT INTO `creature_loot_template`
(`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(264213, 0, 264634, 39.0, 0, 1, 0, 1, 1, 'Шпиль текучей Бездны - Abysslick (Wowhead 39%)'),
(264213, 0, 264596, 36.8, 0, 1, 0, 1, 1, 'Вуаль из нитей Бездны - Abysslick (Wowhead 36.8%)');
