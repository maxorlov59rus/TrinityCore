-- Лабиринт Киндо'джана (map 3043, зона 16913): точка воскрешения у входа
DELETE FROM `world_safe_locs` WHERE `ID` = 100210;
INSERT INTO `world_safe_locs` (`ID`, `MapID`, `LocX`, `LocY`, `LocZ`, `Facing`, `TransportSpawnId`, `Comment`) VALUES
(100210, 3043, 939.826, 813.184, 0, 0, NULL, '12.x Dungeon - Labyrinth of Kindojan - Entrance');

DELETE FROM `graveyard_zone` WHERE `ID` = 100210;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(100210, 16913, 'Labyrinth of Kindojan');
