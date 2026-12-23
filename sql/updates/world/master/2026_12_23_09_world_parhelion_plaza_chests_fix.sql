SET NAMES utf8mb4;

-- Площадь Паргелия (map 2953): исправление сундуков и их лута по Wowhead.
-- Реальные объекты Wowhead (зона 16542):
--   618275 — координаты 9.4..9.6 / 48.8..51.8 (западный сундук) -> 11020.350, -4502.816
--   618113 — координаты 22.2..23.7 / 60.4..61.6 (восточный сундук) -> 11062.750, -4426.016
--   618287 — координаты 40.4..40.5 / 86.9..87.0 (южный сундук) -> 11166.550, -4317.716
-- 618292 — другой объект из зоны 16595; спавны и реконструкция из Лабиринта убираются.

DELETE FROM `gameobject` WHERE `id` = 618292 AND `map` = 2953;
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1430001;
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 618292;

SET @g := (SELECT COALESCE(MAX(`guid`), 0) + 1000 FROM `gameobject`);
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@g,     618275, 2953, 16542, 16542, '208', 11020.350, -4502.816, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 1, 618113, 2953, 16542, 16542, '208', 11062.750, -4426.016, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 2, 618287, 2953, 16542, 16542, '208', 11166.550, -4317.716, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497);

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (1430002, 1430003, 1430004);

-- 618113: «Загробная надежда» — 100% по Wowhead.
INSERT INTO `gameobject_loot_template`
(`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1430002, 0, 262964, 100, 0, 1, 0, 1, 1, 'Загробная надежда - Площадь Паргелия (Wowhead 100%)');

-- 618275: пять случайных хламовых предметов; проценты пересчитаны из данных Wowhead
-- (184/179/177/171/139 записей из 850).
INSERT INTO `gameobject_loot_template`
(`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1430003, 0, 263515, 21.6471, 0, 1, 0, 1, 1, 'Разбитое похищающее души зеркало - Площадь Паргелия'),
(1430003, 0, 263517, 21.0588, 0, 1, 0, 1, 1, 'Древний текст - Площадь Паргелия'),
(1430003, 0, 263519, 20.8235, 0, 1, 0, 1, 1, 'Змеиное масло - Площадь Паргелия'),
(1430003, 0, 263518, 20.1176, 0, 1, 0, 1, 1, 'Ценная на вид находка - Площадь Паргелия'),
(1430003, 0, 263516, 16.3529, 0, 1, 0, 1, 1, 'Чаша космического ритуала - Площадь Паргелия');

-- 618287: валюта 3316 «Мракозарный мергель»; ItemType 2 — Currency.
INSERT INTO `gameobject_loot_template`
(`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1430004, 2, 3316, 0.3, 0, 1, 0, 2, 2, 'Мракозарный мергель - Площадь Паргелия (Wowhead: 2, 0.3%)');

UPDATE `gameobject_template` SET `Data1` = 1430002 WHERE `entry` = 618113;
UPDATE `gameobject_template` SET `Data1` = 1430003 WHERE `entry` = 618275;
UPDATE `gameobject_template` SET `Data1` = 1430004 WHERE `entry` = 618287;
