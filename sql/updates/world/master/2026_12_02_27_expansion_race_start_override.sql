INSERT INTO `allied_race_start_override` (`race`, `enabled`, `map`, `position_x`, `position_y`, `position_z`, `orientation`) VALUES
(84, 1, 0, -8914.57, -133.909, 80.5378, 5.10444),
(85, 1, 0, -8914.57, -133.909, 80.5378, 5.10444),
(86, 1, 530, 10349.6, -6357.29, 33.4026, 5.31605),
(91, 1, 530, 10349.6, -6357.29, 33.4026, 5.31605)
ON DUPLICATE KEY UPDATE
    `enabled` = VALUES(`enabled`),
    `map` = VALUES(`map`),
    `position_x` = VALUES(`position_x`),
    `position_y` = VALUES(`position_y`),
    `position_z` = VALUES(`position_z`),
    `orientation` = VALUES(`orientation`);
