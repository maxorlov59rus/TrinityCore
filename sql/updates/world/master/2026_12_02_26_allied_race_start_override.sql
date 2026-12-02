DROP TABLE IF EXISTS `allied_race_start_override`;
CREATE TABLE `allied_race_start_override` (
  `race` tinyint unsigned NOT NULL,
  `enabled` tinyint unsigned NOT NULL DEFAULT 1,
  `map` smallint unsigned NOT NULL,
  `position_x` float NOT NULL,
  `position_y` float NOT NULL,
  `position_z` float NOT NULL,
  `orientation` float NOT NULL,
  PRIMARY KEY (`race`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT INTO `allied_race_start_override` (`race`, `enabled`, `map`, `position_x`, `position_y`, `position_z`, `orientation`) VALUES
(27, 1, 530, 10349.6, -6357.29, 33.4026, 5.31605),
(28, 1, 530, 10349.6, -6357.29, 33.4026, 5.31605),
(35, 1, 530, 10349.6, -6357.29, 33.4026, 5.31605),
(36, 1, 530, 10349.6, -6357.29, 33.4026, 5.31605),
(29, 1, 0, -8914.57, -133.909, 80.5378, 5.10444),
(30, 1, 0, -8914.57, -133.909, 80.5378, 5.10444),
(31, 1, 0, -8914.57, -133.909, 80.5378, 5.10444),
(34, 1, 0, -8914.57, -133.909, 80.5378, 5.10444),
(37, 1, 0, -8914.57, -133.909, 80.5378, 5.10444);
