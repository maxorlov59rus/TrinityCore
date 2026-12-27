-- Dragonflight (DFF) world content — mechanics.sql
-- Combined from 10 Midnight campaign SQL files (2026_12_26)
-- Generated for TrinityCore2; additive world release data; source campaigns: 159, 169, 173, 174, 192, 200, 209, 229, 256, 312
SET NAMES utf8mb4;


-- ===== Campaign 159: 2026_12_26_05_world_c159_mechanics.sql =====
-- Кампания 159 «Пробуждение драктиров» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 6 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (189569,189603);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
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
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');

-- ===== Campaign 169: 2026_12_26_05_world_c169_mechanics.sql =====
-- Кампания 169 «Берега Пробуждения» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `ScriptName`='npc_caretaker_azkra190155' WHERE `entry`=190155;

-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');

-- ===== Campaign 173: 2026_12_26_05_world_c173_mechanics.sql =====
-- Кампания 173 «Пробуждение драктиров» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');

-- ===== Campaign 174: 2026_12_26_05_world_c174_mechanics.sql =====
-- Кампания 174 «Лазурный Простор» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=186362;

-- ===== Campaign 192: 2026_12_26_05_world_c192_mechanics.sql =====
-- Кампания 192 «Важная цель» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `ScriptName`='boss_primal_tsunami' WHERE `entry`=189729;

-- ===== Campaign 200: 2026_12_26_05_world_c200_mechanics.sql =====
-- Кампания 200 «Обсидиановая цитадель» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');

-- ===== Campaign 209: 2026_12_26_05_world_c209_mechanics.sql =====
-- Кампания 209 «Синие драконы» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 2 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (199923);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(199923,0,0,1,NULL,62,0,100,0,31093,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 0 from menu 31093 selected - Gossip player: Close gossip'),
(199923,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,85,405456,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 0 from menu 31093 selected - Gossip player: Cast spell 405456 on self');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=199923;

-- ===== Campaign 229: 2026_12_26_05_world_c229_mechanics.sql =====
-- Кампания 229 «Наверстываем!» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `ScriptName`='boss_primal_tsunami' WHERE `entry`=189729;

-- ===== Campaign 256: 2026_12_26_05_world_c256_mechanics.sql =====
-- Кампания 256 «Dragonflight» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- smart_scripts (SmartAI, source_type=0): 2 строк
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (199923);
INSERT INTO `smart_scripts` (`entryorguid`,`source_type`,`id`,`link`,`Difficulties`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param_string`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`action_param7`,`action_param_string`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_param_string`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`) VALUES
(199923,0,0,1,NULL,62,0,100,0,31093,0,0,0,0,NULL,72,0,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 0 from menu 31093 selected - Gossip player: Close gossip'),
(199923,0,1,0,NULL,61,0,100,0,0,0,0,0,0,NULL,85,405456,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0,0,0,0,'On gossip action 0 from menu 31093 selected - Gossip player: Cast spell 405456 on self');

-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=186362;
UPDATE `creature_template` SET `ScriptName`='npc_caretaker_azkra190155' WHERE `entry`=190155;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=199923;

-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');

-- ===== Campaign 312: 2026_12_26_05_world_c312_mechanics.sql =====
-- Кампания 312 «The War Within» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- spell_script_names: 15 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (361815,361989,362055,362405,362543,362771,362862,364247,365120,365293,365816,365958,366848,367769,368913);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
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
