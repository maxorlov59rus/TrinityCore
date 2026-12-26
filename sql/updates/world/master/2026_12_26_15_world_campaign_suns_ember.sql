-- Quest 86852: Sun's Ember interaction for the optional objective.
SET NAMES utf8mb4;

UPDATE `creature_template` SET `faction`=35, `npcflag`=1, `ScriptName`='npc_suns_ember' WHERE `entry`=252627;
