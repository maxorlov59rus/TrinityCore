-- Nightborne allied race intro quest scripts (Suramar, race 27)
-- Entries from world 12.1.7: 98312/131326 First Arcanist Thalyssra, 101499 Chief Telemancer Oculeth
UPDATE `creature_template` SET `ScriptName`='npc_thalyssra_nightborne' WHERE `entry` IN (98312, 131326) AND `ScriptName`='';
UPDATE `creature_template` SET `ScriptName`='npc_oculeth_101499' WHERE `entry`=101499 AND `ScriptName`='';
