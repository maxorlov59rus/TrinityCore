-- Dragon Soul (map 967): hostile trash used faction 16, which is not hostile in 12.x,
-- so the NPCs never aggroed and only answered after being attacked.
UPDATE `creature_template` SET `faction` = 14
WHERE `entry` IN (57159, 57160, 57280) AND `faction` = 16;

-- Morchok and Kohcrom carried UNIT_FLAG_UNK_6 (0x40); the working Earthen Destroyer has no such flag.
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~64
WHERE `entry` IN (55265, 57773) AND (`unit_flags` & 64) <> 0;
