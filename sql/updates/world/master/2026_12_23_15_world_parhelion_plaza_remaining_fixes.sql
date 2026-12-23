SET NAMES utf8mb4;

-- 86848 Light's Arsenal: 6 слотов выбора (покрытие всех классов по рекомендованному набору).
UPDATE `quest_template`
SET `RewardChoiceItemID1` = 251257, `RewardChoiceItemQuantity1` = 1,
    `RewardChoiceItemID2` = 251250, `RewardChoiceItemQuantity2` = 1,
    `RewardChoiceItemID3` = 251252, `RewardChoiceItemQuantity3` = 1,
    `RewardChoiceItemID4` = 251251, `RewardChoiceItemQuantity4` = 1,
    `RewardChoiceItemID5` = 251258, `RewardChoiceItemQuantity5` = 1,
    `RewardChoiceItemID6` = 251259, `RewardChoiceItemQuantity6` = 1
WHERE `ID` = 86848;

-- Abysslick (264213): квестовые предметы не должны падать без активного квеста.
UPDATE `creature_loot_template`
SET `QuestRequired` = 1
WHERE `Entry` = 264213 AND `ItemType` = 0 AND `Item` IN (248905, 248086);

-- Валюта The Singularity (3389) — гарантированная валютная награда.
DELETE FROM `creature_loot_template`
WHERE `Entry` = 264213 AND `ItemType` = 2 AND `Item` = 3389;
INSERT INTO `creature_loot_template`
(`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(264213, 2, 3389, 100.0, 0, 1, 0, 1, 1, 'Сингулярность - Abysslick (валютная награда)');

-- 561160 Improvised Arcane Device: 4 спавна в Паргелии по координатам Wowhead.
-- Координаты пересчитаны по UiMapAssignment 69309: X=10818.75+y*4, Y=-4560.416+x*6.
DELETE FROM `gameobject` WHERE `id` = 561160 AND `map` = 2953;
SET @g := (SELECT COALESCE(MAX(`guid`), 0) + 1000 FROM `gameobject`);
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@g,     561160, 2953, 16542, 16542, '208', 11001.950, -4263.416, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 1, 561160, 2953, 16542, 16542, '208', 11007.150, -4253.216, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 2, 561160, 2953, 16542, 16542, '208', 10902.750, -4137.416, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 3, 561160, 2953, 16542, 16542, '208', 10909.950, -4135.616, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497);
