SET NAMES utf8mb4;

-- Abysslick (NPC 264213), редкий элитный Voidstorm/Stormarion Citadel.
-- Временный статичный спавн до реализации события Stormarion Assault.
-- Координаты взяты из quest_poi_points квеста 91700: 1076, 2119, -130
-- (MapID 2771 / UiMapID 2405, zoneId 15458); ориентир Wowhead [28.2, 66.0].
-- После реализации события спавн нужно заменить на привязку к событию.

DELETE FROM `creature` WHERE `id` = 264213 AND `map` = 2771;

SET @g := (SELECT COALESCE(MAX(`guid`), 0) + 1000 FROM `creature`);
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `VerifiedBuild`) VALUES
(@g, 264213, 2771, 15458, 15458, '0', 1076, 2119, -130, 0, 120, 69497);

-- ПодтверждённыеWowhead уникальные дропы Abysslick.
DELETE FROM `creature_loot_template` WHERE `Entry` = 264213;

INSERT INTO `creature_loot_template`
(`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(264213, 0, 264596, 36.83, 0, 1, 0, 1, 1, 'Вуаль из нитей Бездны - Abysslick (Wowhead 36.83%)'),
(264213, 0, 264634, 5.0, 0, 1, 0, 1, 1, 'Шпиль текучей Бездны - Abysslick (шанс не подтверждён; консервативная реконструкция 5%)');
