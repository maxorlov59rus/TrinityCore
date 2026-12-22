SET NAMES utf8mb4;

-- Labyrinth of Kindojan: script bindings for quest figurines, grasping vine and zone weather

UPDATE `gameobject_template`
SET `Data1` = 97241,
    `ScriptName` = 'go_labyrinth_of_kindojan_loa_figurine'
WHERE `entry` IN (649924, 649937, 649938, 649939, 649940);

UPDATE `creature_template`
SET `ScriptName` = 'npc_labyrinth_of_kindojan_grasping_vine'
WHERE `entry` = 263722;

DELETE FROM `game_weather` WHERE `zone` = 16913;
INSERT INTO `game_weather` (`zone`, `spring_rain_chance`, `spring_snow_chance`, `spring_storm_chance`, `summer_rain_chance`, `summer_snow_chance`, `summer_storm_chance`, `fall_rain_chance`, `fall_snow_chance`, `fall_storm_chance`, `winter_rain_chance`, `winter_snow_chance`, `winter_storm_chance`, `ScriptName`) VALUES
(16913, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '');
