-- Кампания 156 «Темные Земли» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 12 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (156768,158281,165107,166227,167738);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(156768,0,0,1,NULL,62,0,100,0,25621,1,0,0,0,NULL,1,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Overseer Ta´readon - On Gossip Select 1 - Say Text 1 0 - To Invoker'),
(156768,0,1,2,NULL,61,0,100,0,0,0,0,0,0,NULL,33,178970,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Overseer Ta´readon - On On SAI Link 0 - grant Credit 178970 - To Invoker'),
(156768,0,2,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Overseer Ta´readon - On SAI Link 1 - Close Gossip - To Invoker'),
(158281,0,0,1,NULL,62,0,100,0,24642,0,0,0,0,NULL,33,158281,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Greeter Mnemis - OnGossipSelect 24642 0 - reward Credit - to Invoker'),
(158281,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'SAI Link 0 - close Gossip - to Invoker'),
(165107,0,0,1,NULL,62,0,100,0,25436,1,0,0,0,NULL,33,165107,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Kleia - OnGossipSelect 25436 1 - reward Credit - to Invoker'),
(165107,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'SAI Link 0 - close Gossip - to Invoker'),
(166227,0,0,1,NULL,62,0,100,0,25436,0,0,0,0,NULL,33,166227,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Kleia - OnGossipSelect 25436 0 - reward Credit - to Invoker'),
(166227,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'SAI Link 0 - close Gossip - to Invoker'),
(167738,0,0,1,NULL,62,0,100,0,25623,2,0,0,0,NULL,1,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Foreman Au´brak - On Gossip Select 2 - Say Text 1 0 - To Invoker'),
(167738,0,1,2,NULL,61,0,100,0,0,0,0,0,0,NULL,33,178971,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Foreman Au´brak - On On SAI Link 0 - grant Credit 178971 - To Invoker'),
(167738,0,2,0,NULL,61,0,100,0,0,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'Foreman Au´brak - On SAI Link 1 - Close Gossip - To Invoker');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=156768;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=158281;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=165107;
UPDATE `creature_template` SET `ScriptName`='npc_highlord_darion_mograine_165918' WHERE `entry`=165918;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=166227;
UPDATE `creature_template` SET `ScriptName`='npc_lady_jaina_proudmoore_166980' WHERE `entry`=166980;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=167738;

-- spell_script_names: 17 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (326707,329181,361815,361989,362055,362405,362543,362771,362862,364247,365120,365293,365816,365958,366848,367769,368913);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(326707,'spell_cleansing_pain'),
(329181,'spell_wracking_pain'),
(361815,'spell_anduin_wrynn_hopebreaker'),
(361989,'spell_anduin_wrynn_blasphemy'),
(362055,'spell_anduin_wrynn_lost_soul'),
(362405,'spell_anduin_wrynn_kingsmourne_hungers'),
(362543,'spell_remnant_of_a_fallen_king_remorseless_winter_periodic'),
(362771,'spell_remnant_of_a_fallen_king_soul_reaper'),
(362862,'spell_remnant_of_a_fallen_king_army_of_the_dead'),
(364247,'spell_anduin_wrynn_dark_zeal'),
(365120,'spell_anduin_wrynn_grim_reflections'),
(365293,'spell_anduin_wrynn_befouled_barrier_absorb'),
(365816,'spell_anduin_wrynn_fragment_of_hope'),
(365958,'spell_anduin_wrynn_hopelessness'),
(366848,'spell_anduin_wrynn_energize_willpower_lfr'),
(367769,'spell_anduin_wrynn_severed_soul'),
(368913,'spell_anduin_wrynn_force_of_will');
