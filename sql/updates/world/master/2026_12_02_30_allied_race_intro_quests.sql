DROP TABLE IF EXISTS `allied_race_intro_quests`;
CREATE TABLE `allied_race_intro_quests` (
  `race` tinyint unsigned NOT NULL,
  `quest` int unsigned NOT NULL,
  PRIMARY KEY (`race`, `quest`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

INSERT INTO `allied_race_intro_quests` (`race`, `quest`) VALUES
(27, 40009), (27, 40010), (27, 40011), (27, 40123),
(29, 49788),
(30, 49772),
(34, 51486),
(37, 58146),
(84, 79200), (85, 79200),
(86, 90957), (86, 90958),
(91, 90957), (91, 90958);
