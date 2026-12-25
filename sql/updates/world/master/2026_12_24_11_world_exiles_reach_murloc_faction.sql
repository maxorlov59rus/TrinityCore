SET NAMES utf8mb4;

-- Exile's Reach murlocs were using faction 2753 (neutral, also used by critters),
-- so they stayed yellow and did not aggro. Use the standard hostile monster faction 14.
UPDATE `creature_template`
SET `faction` = 14
WHERE `entry` IN (150228, 150229);
