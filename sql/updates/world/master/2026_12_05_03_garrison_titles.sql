-- Garrison and Draenor title rewards
-- Title IDs verified in CharTitles DB2 12.1.5.70961
-- Achievement IDs and factions verified in Achievement DB2 12.1.5.70961

INSERT INTO `achievement_reward` (`ID`, `TitleA`, `TitleH`) VALUES
(9077, 392, 392),
(9078, 394, 394),
(9080, 393, 393),
(9094, 395, 395),
(9508, 406, 406),
(9509, 403, 403),
(9510, 400, 400),
(9511, 399, 399),
(9512, 398, 398),
(9513, 402, 402),
(9514, 404, 404),
(9515, 401, 401),
(9516, 412, 412),
(9517, 409, 409),
(9518, 410, 410),
(9519, 408, 408),
(9520, 413, 413),
(9521, 407, 407),
(9522, 411, 411),
(9540, 414, 414),
(9706, 414, 414),
(9725, 440, 441),
(9738, 406, 406),
(10164, 455, 455)
ON DUPLICATE KEY UPDATE
  `TitleA` = VALUES(`TitleA`),
  `TitleH` = VALUES(`TitleH`);
