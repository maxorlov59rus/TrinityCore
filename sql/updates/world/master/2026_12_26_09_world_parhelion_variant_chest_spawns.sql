-- Parhelion Plaza: static variant chests are spawned dynamically by instance script.
SET NAMES utf8mb4;
DELETE FROM `gameobject` WHERE `guid` IN (4000000028960,4000000028961,4000000028962) AND `id` IN (618113,618275,618287);
