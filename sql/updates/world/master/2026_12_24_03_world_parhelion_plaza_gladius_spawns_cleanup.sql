-- Parhelion Plaza delve: remove static Gladius Slaurna spawns from map 2953
-- GUIDs: 3531000000000969, 3531000000000970, 3531000000000971
-- Spawn is handled by DelveMode_CanSpawnBoss in hold_the_line.cpp

DELETE FROM `creature` WHERE `id` = 246621 AND `map` = 2953;
