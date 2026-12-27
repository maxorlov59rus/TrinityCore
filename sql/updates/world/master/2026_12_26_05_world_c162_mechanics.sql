-- Кампания 162 «Начало вступления» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 6 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (156768,167738);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(156768,0,0,1,NULL,62,0,100,0,25621,1,0,0,0,NULL,1,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Overseer Ta´readon - On Gossip Select 1 - Say Text 1 0 - To Invoker'),
(156768,0,1,2,NULL,61,0,100,0,0,0,0,0,0,NULL,33,178970,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Overseer Ta´readon - On On SAI Link 0 - grant Credit 178970 - To Invoker'),
(156768,0,2,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Overseer Ta´readon - On SAI Link 1 - Close Gossip - To Invoker'),
(167738,0,0,1,NULL,62,0,100,0,25623,2,0,0,0,NULL,1,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Foreman Au´brak - On Gossip Select 2 - Say Text 1 0 - To Invoker'),
(167738,0,1,2,NULL,61,0,100,0,0,0,0,0,0,NULL,33,178971,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Foreman Au´brak - On On SAI Link 0 - grant Credit 178971 - To Invoker'),
(167738,0,2,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Foreman Au´brak - On SAI Link 1 - Close Gossip - To Invoker');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=156768;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=167738;
