-- NPC 255104 Jorvan Longmoor (General Contractor)
-- ScriptName 'npc_housing_house_upgrade' has no C++ implementation in the midnight branch.
-- Clear the dangling binding so the server does not reference a missing script.
SET NAMES utf8mb4;

UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 255104 AND `ScriptName` = 'npc_housing_house_upgrade';
