-- Кампания 114 «Бастион» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 6 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (158281,165107,166227);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(158281,0,0,1,NULL,62,0,100,0,24642,0,0,0,0,NULL,33,158281,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Greeter Mnemis - OnGossipSelect 24642 0 - reward Credit - to Invoker'),
(158281,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'SAI Link 0 - close Gossip - to Invoker'),
(165107,0,0,1,NULL,62,0,100,0,25436,1,0,0,0,NULL,33,165107,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Kleia - OnGossipSelect 25436 1 - reward Credit - to Invoker'),
(165107,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'SAI Link 0 - close Gossip - to Invoker'),
(166227,0,0,1,NULL,62,0,100,0,25436,0,0,0,0,NULL,33,166227,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Kleia - OnGossipSelect 25436 0 - reward Credit - to Invoker'),
(166227,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'SAI Link 0 - close Gossip - to Invoker');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=158281;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=165107;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=166227;
