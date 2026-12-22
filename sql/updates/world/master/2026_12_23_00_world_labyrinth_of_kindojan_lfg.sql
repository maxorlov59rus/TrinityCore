-- Лабиринт Киндо'джана: вход через «Поиск подземелий» (LFG)
-- LFGDungeons.db2: ID 3242, MapID 3043, DifficultyID 208, TypeID 1 (LFG_TYPE_DUNGEON)
-- Координаты входа взяты из world_safe_locs 100210 (точка у входа в инстанс).

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` = 3242;
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `requiredItemLevel`, `VerifiedBuild`) VALUES
(3242, 'Labyrinth of Kindojan', 939.826, 813.184, 0, 0, 0, 69497);

DELETE FROM `lfg_dungeon_rewards` WHERE `dungeonId` = 3242;
INSERT INTO `lfg_dungeon_rewards` (`dungeonId`, `maxLevel`, `firstQuestId`, `otherQuestId`) VALUES
(3242, 90, 94808, 94809);
