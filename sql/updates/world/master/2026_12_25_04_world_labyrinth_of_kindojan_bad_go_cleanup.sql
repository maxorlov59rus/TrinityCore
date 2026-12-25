SET NAMES utf8mb4;

-- Remove placeholder housing/decor objects placed at map origin without vmap floor
DELETE FROM `gameobject` WHERE `map` = 3043 AND `guid` IN (4000000027476, 4000000027500, 4000000027606);
