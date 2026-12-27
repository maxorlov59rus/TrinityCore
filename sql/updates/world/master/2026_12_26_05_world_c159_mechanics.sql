-- Кампания 159 «Пробуждение драктиров» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 6 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (189569,189603);
INSERT IGNORE INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(189569,0,0,1,NULL,64,0,100,0,0,0,0,0,0,NULL,1,0,0,0,0,0,0,0,NULL,1,0,0,0,0,NULL,0,0,0,0,'On player opened gossip - Self: Talk 0 to invoker'),
(189569,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,153,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On player opened gossip - Gossip player: Complete Meet Wrathion in Stormwind objective (189569)'),
(189569,0,2,3,NULL,62,0,100,0,28666,1,0,0,0,NULL,85,373796,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 1 from menu 28666 selected - Gossip player: Cast spell 373796 on self'),
(189569,0,3,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 1 from menu 28666 selected - Gossip player: Close gossip'),
(189603,0,0,1,NULL,19,0,100,0,72240,0,0,0,0,NULL,44,19821,1,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On player accepted quest The Obsidian Warders (72240) - Player who accepted quest: Add phase id to Phase 19821 (19821)'),
(189603,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,44,19820,1,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On player accepted quest The Obsidian Warders (72240) - Player who accepted quest: Add phase id to Phase 19820 (19820)');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=189569;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=189603;

-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');
