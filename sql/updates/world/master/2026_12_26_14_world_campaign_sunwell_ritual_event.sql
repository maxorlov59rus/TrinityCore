-- Quest 86852 Light's Last Stand: hostile void forces for the Sunwell ritual.
SET NAMES utf8mb4;

UPDATE `creature_template` SET `faction`=16 WHERE `entry` IN (241615, 244047, 241617, 259731);
