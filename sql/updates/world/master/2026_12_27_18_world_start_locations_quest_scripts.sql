-- Квесты стартовых локаций: привязка C++-скриптов (ScriptName) по правилам TrinityCore
-- Файл: sql/updates/world/master/2026_12_27_18_world_start_locations_quest_scripts.sql
-- World DB: quest_template_addon (QuestScript), creature (spawn ScriptName)
SET NAMES utf8mb4;

-- Wandering Isle (Pandaria): Huo chain и The Challenger's Fires
UPDATE `quest_template_addon` SET `ScriptName`='quest_29422_huo_the_spirit_of_fire' WHERE `ID`=29422;
UPDATE `quest_template_addon` SET `ScriptName`='quest_29423_the_passion_of_shen_zin_su' WHERE `ID`=29423;
UPDATE `quest_template_addon` SET `ScriptName`='quest_the_challengers_fires' WHERE `ID`=29664;

-- Wandering Isle: NPC 60248 Chia-hui Autumnleaf (spawn guid 450386)
UPDATE `creature` SET `ScriptName`='npc_chia_hui_autumnleaf' WHERE `guid`=450386 AND `id`=60248;

-- Kezan (Maelstrom): Rolling with my Homies
UPDATE `quest_template_addon` SET `ScriptName`='quest_rolling_with_my_homies' WHERE `ID`=14071;

-- AlliedRaces: цепочка вульпер
UPDATE `quest_template_addon` SET `ScriptName`='quest_vulpera_chain' WHERE `ID` IN (58122, 58124);
