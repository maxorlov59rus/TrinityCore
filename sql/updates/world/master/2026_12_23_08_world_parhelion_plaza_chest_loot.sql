SET NAMES utf8mb4;

-- Площадь Паргелия (map 2953): лут для «Sturdy Chest» 618292
-- Источник: аналога «Прочный сундук» 676759 / лут-таблица 7676759
-- (оба из Лабиринта Киндо'джана, type 3, displayId 84464, VerifiedBuild 69497).
-- Данные не являются официальной таблицей Паргелия: это реконструкция под стиль вылазки.

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1430001;

INSERT INTO `gameobject_loot_template`
    (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 1430001,
       `ItemType`,
       `Item`,
       `Chance`,
       0,
       1,
       0,
       `MinCount`,
       `MaxCount`,
       REPLACE(`Comment`, 'Labyrinth of Kindojan', 'Parhelion Plaza (reconstructed analog)')
FROM `gameobject_loot_template`
WHERE `Entry` = 7676759;

UPDATE `gameobject_template`
SET `Data1` = 1430001
WHERE `entry` = 618292;
