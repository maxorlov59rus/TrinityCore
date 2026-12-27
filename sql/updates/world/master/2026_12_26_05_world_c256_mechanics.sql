-- Кампания 256 «Dragonflight» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 2 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (199923);
INSERT IGNORE INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(199923,0,0,1,NULL,62,0,100,0,31093,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 0 from menu 31093 selected - Gossip player: Close gossip'),
(199923,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,85,405456,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 0 from menu 31093 selected - Gossip player: Cast spell 405456 on self');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=186362;
UPDATE `creature_template` SET `ScriptName`='npc_caretaker_azkra190155' WHERE `entry`=190155;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=199923;

-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');
