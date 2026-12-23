SET NAMES utf8mb4;

-- Площадь Паргелия (map 2953): три Крепких сундука по данным Wowhead/MMOBoom
-- Источники:
--   https://www.wowhead.com/classic-ptr/ru/news/stop-the-siege-of-the-void-in-the-new-parhelion-plaza-delve-381060
--   https://www.wowhead.com/ru/achievement=61893
--   https://mmoboom.ru/games/world-of-warcraft/50421-ostanovite-osadu-bezdny-v-novoj-vylazke-ploschad-pargelija
-- Координаты /way пересчитаны по UiMapAssignment 69309:
--   9.6 50.4  -> 11020.350, -4502.816
--   22.4 61.0 -> 11062.750, -4426.016
--   41.6 48.2 -> 11011.550, -4310.816 (в комментарии Wowhead также встречается 41.11 86.83)
-- Шаблон: 618292 «Sturdy Chest» (type 3, displayId 84464); лут-таблица в world отсутствует.

DELETE FROM `gameobject` WHERE `id` = 618292 AND `map` = 2953;
SET @g := (SELECT COALESCE(MAX(`guid`), 0) + 1000 FROM `gameobject`);
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@g,     618292, 2953, 16542, 16542, '208', 11020.350, -4502.816, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 1, 618292, 2953, 16542, 16542, '208', 11062.750, -4426.016, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497),
(@g + 2, 618292, 2953, 16542, 16542, '208', 11011.550, -4310.816, 0, 0, 0, 0, 0, 1, 120, 100, 1, 69497);
