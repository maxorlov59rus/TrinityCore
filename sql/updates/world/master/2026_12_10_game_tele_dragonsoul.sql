-- Teleport to the Dragon Soul raid entrance (map 967) for GM testing.
DELETE FROM `game_tele` WHERE `name` = 'dragonsoul';
INSERT INTO `game_tele` (`position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(-1798.59, -2394.59, 45.6227, 5.19492, 967, 'dragonsoul');
