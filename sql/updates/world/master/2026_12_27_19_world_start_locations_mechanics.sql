-- Квесты стартовых локаций: механики (areatrigger_scripts, smart_scripts/SAI)
-- Файл: sql/updates/world/master/2026_12_27_19_world_start_locations_mechanics.sql
-- Триггеры Wandering Isle: 7750 (at_talk_on_huo_follow_quest_29423),
-- 7784 (at_the_singing_pools_children_summon), 7835 (at_enter_temple_quest_29423)
SET NAMES utf8mb4;

-- areatrigger_scripts: 3 строк
DELETE FROM `areatrigger_scripts` WHERE `entry` IN (7750,7784,7835);
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(7750,'at_talk_on_huo_follow_quest_29423'),
(7784,'at_the_singing_pools_children_summon'),
(7835,'at_enter_temple_quest_29423');

-- smart_scripts (SAI, source_type=0): 11 строк; entry: 34874,34957,34958,34959,60248
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (34874,34957,34958,34959,60248);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(34874,0,0,0,'',19,0,100,0,14071,0,0,0,0,'',85,66394,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On player accepted quest Rolling with my Homies (14071) - Player who accepted quest: Cast spell 66394 on self'),
(34874,0,1,0,'',19,0,100,0,14071,0,0,0,0,'',85,66679,0,0,0,0,0,0,NULL,7,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On player accepted quest Rolling with my Homies (14071) - Player who accepted quest: Cast spell 66679 on self'),
(34874,0,2,0,'',19,0,100,0,14071,0,0,0,0,'',1,1,0,0,0,0,0,0,NULL,1,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On player accepted quest Rolling with my Homies (14071) - Self: Talk Use the Keys to the Hot Rod |TInterfaceIconsinv_misc_key_12.... (1) to invoker'),
(34874,0,3,0,'',20,0,100,0,14071,0,0,0,0,'',1,2,0,0,0,0,0,0,NULL,1,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On player rewarded quest Rolling with my Homies (14071) - Self: Talk Here they are! Okay, you three make sure that you help him o... (2) to invoker'),
(34957,0,0,0,'',54,0,100,0,0,0,0,0,0,'',33,34957,0,0,0,0,0,0,NULL,23,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On just summoned - Owner/Summoner: Give kill credit Ace (34957)'),
(34957,0,1,0,'',54,0,100,0,0,0,0,0,0,'',85,66589,0,0,0,0,0,0,NULL,23,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On just summoned - Summoner: Cast spell 66589 on self'),
(34958,0,0,0,'',54,0,100,0,0,0,0,0,0,'',33,34958,0,0,0,0,0,0,NULL,23,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On just summoned - Owner/Summoner: Give kill credit Gobber (34958)'),
(34958,0,1,0,'',54,0,100,0,0,0,0,0,0,'',85,66590,0,0,0,0,0,0,NULL,23,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On just summoned - Summoner: Cast spell 66590 on self'),
(34959,0,0,0,'',54,0,100,0,0,0,0,0,0,'',33,34959,0,0,0,0,0,0,NULL,23,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On just summoned - Owner/Summoner: Give kill credit Izzy (34959)'),
(34959,0,1,0,'',54,0,100,0,0,0,0,0,0,'',85,66591,0,0,0,0,0,0,NULL,23,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'On just summoned - Summoner: Cast spell 66591 on self'),
(60248,0,0,0,'',1,0,100,0,2000,10000,2000,10000,0,'',87,6024800,6024801,0,0,0,0,0,NULL,1,0,0,0,0,NULL,0.0,0.0,0.0,0.0,'Every 2 to 10 seconds - Chia-hui Autumnleaf - OOC - Random Action list');

