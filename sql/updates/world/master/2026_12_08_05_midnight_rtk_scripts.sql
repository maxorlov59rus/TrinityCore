-- Return to Karazhan: bind ScriptName for the ported C++ AI classes
-- (boss_moroes.cpp, boss_nightbane.cpp, boss_opera_hall.cpp)

-- Moroes (boss_moroes.cpp)
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_moroes'           WHERE `entry` = 114312;
UPDATE `creature_template` SET `ScriptName` = 'npc_moroes_trash_generic'  WHERE `entry` IN (114316, 114317, 114318, 114319, 114320, 114321);
UPDATE `creature_template` SET `ScriptName` = 'npc_moroes_whirling_edge'  WHERE `entry` = 114327;
UPDATE `creature_template` SET `ScriptName` = 'npc_moroes_after_scene'    WHERE `entry` IN (115426, 115427);

-- Nightbane (boss_nightbane.cpp)
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_nightbane'              WHERE `entry` = 114895;
UPDATE `creature_template` SET `ScriptName` = 'npc_karazhan_part_of_soul'       WHERE `entry` IN (115013, 115101, 115103, 115105, 115113);
UPDATE `creature_template` SET `ScriptName` = 'npc_karazhan_nighbane_starter'   WHERE `entry` = 115038;

-- Opera Hall (boss_opera_hall.cpp)
UPDATE `creature_template` SET `ScriptName` = 'npc_rtk_barnes_encounter_starter' WHERE `entry` = 114339;
UPDATE `creature_template` SET `ScriptName` = 'npc_rtk_monkey_king'               WHERE `entry` = 115022;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_galindre'                 WHERE `entry` = 114251;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_elfyra'                   WHERE `entry` = 114284;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_toe_knee'                 WHERE `entry` = 114261;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_mrrgria'                  WHERE `entry` = 114260;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_coggleston'               WHERE `entry` = 114328;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_luminore'                 WHERE `entry` = 114329;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_babblet'                  WHERE `entry` = 114330;
UPDATE `creature_template` SET `ScriptName` = 'boss_rtk_cauldrons'                WHERE `entry` = 114522;
UPDATE `creature_template` SET `ScriptName` = 'npc_rtk_west_generic_trash'        WHERE `entry` IN (114265, 114266);