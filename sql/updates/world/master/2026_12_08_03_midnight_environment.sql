-- ============================================================================
-- 2026_12_08_03_midnight_environment.sql (2026-12-08)
-- Environment for Midnight starting zones: Harandar (map 2694, zone 15355)
-- and Earthen awakening world (map 2739, zone 15342):
--   [1] mob loot and gold,
--   [2] zone weather,
--   [3] cutscenes/scenes (scene_template),
--   [4] teleports for key quest points,
--   [5] dialogs/gossips (npc_text + gossip_menu + gossip_menu_option),
--   [6] conditions (conditions) gating the chain.
-- Fork schema: creature_template_difficulty (LootID/GoldMin/GoldMax),
-- npc_text (BroadcastTextID), gossip_menu_option (OptionNpc/SpellID),
-- scene_template (SceneId/ScriptName), game_weather (zone), conditions.
-- Hotfix rows (broadcast_text/locale) live in sql/updates/hotfixes/master/
-- 2026_12_08_04_midnight_broadcast_text.sql.
-- Idempotent: INSERT IGNORE by key anchors.
-- ============================================================================

-- ---------------------------------------------------------------------------
-- [1] Mob loot and gold
-- ---------------------------------------------------------------------------
-- Harandar mobs (entry from map 2694 spawns):
--   predators/spores: 237201 Agitated Thorntalon, 237330 Frenzied Potatoad,
--                        237036/253251 Lashroom Bud, 237068 Spore-Covered Firefly,
--                        241751 Thorntalon, 245114 Vicious Saptor, 245117 Pesky Sludger,
--                        245118 Invasive Drifter, 246467 Potatoad, 253881 Glimmering Petalwing
--   Har'mara residents/guards: 248895 Sporeguard, 248900 Mycomancer, 248901 Grove Protector,
--                        248902 Blossomsinger, 248904 Elder Root, 248905 Grovewarden,
--                        249690 Root-darting Firefly, 251982 Plodding Potadling
-- Earthen mobs (map 2739): 221912 Awakened Stormhand, 227273 Awakened Machinist,
--                        222024 Diagnostics Scanner
-- Set LootID = entry and modest gold.

-- 1a. Harandar: predators/spores
UPDATE `creature_template_difficulty` SET `LootID` = `Entry`, `GoldMin` = 2500, `GoldMax` = 6500
WHERE `DifficultyID` = 0 AND `Entry` IN (237201,237330,241751,245114,245117,245118,246467,237036,237068,253251,253881,249690,251982);

-- 1b. Harandar: Har'mara residents/guards (light drop, less gold)
UPDATE `creature_template_difficulty` SET `LootID` = `Entry`, `GoldMin` = 1500, `GoldMax` = 4000
WHERE `DifficultyID` = 0 AND `Entry` IN (248895,248900,248901,248902,248904,248905);

-- 1c. Earthen (starting world, small gold)
UPDATE `creature_template_difficulty` SET `LootID` = `Entry`, `GoldMin` = 1000, `GoldMax` = 3000
WHERE `DifficultyID` = 0 AND `Entry` IN (221912,227273,222024);

-- 1d. Basic loot (Midnight meat + classic organs/cloth)
-- ItemID 242639 = Meat from various creatures in Midnight zones (hotfixes.item_sparse)
INSERT IGNORE INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
-- predators
(237201,0,242639,45,0,1,0,1,2,'Agitated Thorntalon - meat'),
(237201,0,4306,10,0,1,1,1,2,'Agitated Thorntalon - silk cloth'),
(237330,0,242639,45,0,1,0,1,2,'Frenzied Potatoad - meat'),
(237330,0,4306,10,0,1,1,1,2,'Frenzied Potatoad - silk cloth'),
(241751,0,242639,50,0,1,0,1,2,'Thorntalon - meat'),
(241751,0,4306,12,0,1,1,1,2,'Thorntalon - silk cloth'),
(245114,0,242639,45,0,1,0,1,2,'Vicious Saptor - meat'),
(245114,0,4306,10,0,1,1,1,2,'Vicious Saptor - silk cloth'),
(245117,0,242639,40,0,1,0,1,2,'Pesky Sludger - meat'),
(245117,0,4306,8,0,1,1,1,2,'Pesky Sludger - silk cloth'),
(245118,0,242639,45,0,1,0,1,2,'Invasive Drifter - meat'),
(245118,0,4306,10,0,1,1,1,2,'Invasive Drifter - silk cloth'),
(246467,0,242639,40,0,1,0,1,2,'Potatoad - meat'),
(246467,0,4306,8,0,1,1,1,2,'Potatoad - silk cloth'),
-- spores/insects
(237036,0,242639,25,0,1,0,1,2,'Lashroom Bud - meat'),
(237068,0,242639,25,0,1,0,1,2,'Spore-Covered Firefly - meat'),
(253251,0,242639,25,0,1,0,1,2,'Lashroom Bud - meat'),
(253881,0,242639,25,0,1,0,1,2,'Glimmering Petalwing - meat'),
(249690,0,242639,25,0,1,0,1,2,'Root-darting Firefly - meat'),
(251982,0,242639,30,0,1,0,1,2,'Plodding Potadling - meat'),
-- Har'mara residents/guards
(248895,0,242639,30,0,1,0,1,2,'Har\'mara Sporeguard - meat'),
(248900,0,242639,30,0,1,0,1,2,'Har\'mara Mycomancer - meat'),
(248901,0,242639,30,0,1,0,1,2,'Har\'mara Grove Protector - meat'),
(248902,0,242639,30,0,1,0,1,2,'Har\'mara Blossomsinger - meat'),
(248904,0,242639,35,0,1,0,1,2,'Har\'mara Elder Root - meat'),
(248905,0,242639,30,0,1,0,1,2,'Har\'mara Grovewarden - meat'),
-- earthen (starting world)
(221912,0,242639,30,0,1,0,1,2,'Awakened Stormhand - meat'),
(221912,0,7909,12,0,1,1,1,1,'Awakened Stormhand - iron stone'),
(227273,0,242639,30,0,1,0,1,2,'Awakened Machinist - meat'),
(227273,0,7909,12,0,1,1,1,1,'Awakened Machinist - iron stone'),
(222024,0,242639,5,0,1,0,1,1,'Diagnostics Scanner - residual meat');

-- ---------------------------------------------------------------------------
-- [2] Zone weather
-- ---------------------------------------------------------------------------
-- Harandar (zone 15355) - warm Amirdrassil woods: light rain, no snow.
-- Earthen (zone 15342) - closed titan halls: dry, no weather.
INSERT IGNORE INTO `game_weather` (`zone`,`spring_rain_chance`,`spring_snow_chance`,`spring_storm_chance`,`summer_rain_chance`,`summer_snow_chance`,`summer_storm_chance`,`fall_rain_chance`,`fall_snow_chance`,`fall_storm_chance`,`winter_rain_chance`,`winter_snow_chance`,`winter_storm_chance`,`ScriptName`) VALUES
(15355, 15, 0, 5, 10, 0, 5, 15, 0, 5, 20, 0, 5, '');

-- ---------------------------------------------------------------------------
-- [3] Cutscenes/scenes (scene_template)
-- ---------------------------------------------------------------------------
-- Main cutscenes are already implemented via conversation_template
-- (28444/29598/29720); add stub scenes for explicit quest scenes.
INSERT IGNORE INTO `scene_template` (`SceneId`,`Flags`,`ScriptPackageID`,`Encrypted`,`ScriptName`) VALUES
(3921, 16, 4887, 0, 'scene_harandar_enter_harathir'),
(3922, 16, 4888, 0, 'scene_harandar_den_of_echoes'),
(3923, 16, 4886, 0, 'scene_harandar_rootway');

-- ---------------------------------------------------------------------------
-- [4] Teleports for key chain points
-- ---------------------------------------------------------------------------
-- world_safe_locs already covers Harandar GYs; add portal points (MapID 2694).
INSERT IGNORE INTO `world_safe_locs` (`ID`,`MapID`,`LocX`,`LocY`,`LocZ`,`Facing`,`Comment`) VALUES
(100207, 2694, -24.0972, -1049.94, 832.852, 228.589, 'Harandar - Har\'athir portal'),
(100208, 2694, -7.32639, 710.413, 1204.33, 70.2804, 'Harandar - Den of Echoes portal'),
(100209, 2694, -184.984, -1762.41, 1045.0, 42.7885, 'Harandar - Rootway portal');

INSERT IGNORE INTO `areatrigger_teleport` (`ID`,`PortLocID`,`Name`) VALUES
(70001, 100207, 'Harandar - to Har\'athir'),
(70002, 100208, 'Harandar - to Den of Echoes'),
(70003, 100209, 'Harandar - to Rootway');

-- ---------------------------------------------------------------------------
-- [5] Dialogs/gossips
-- ---------------------------------------------------------------------------
-- Broadcast texts (hotfixes) added in 04_midnight_broadcast_text.sql:
-- IDs 324315..324335. npc_text references them.
INSERT IGNORE INTO `npc_text` (`ID`,`Probability0`,`BroadcastTextID0`,`VerifiedBuild`) VALUES
(901100, 100, 324315, 69497),
(901101, 100, 324316, 69497),
(901102, 100, 324317, 69497),
(901103, 100, 324318, 69497),
(901104, 100, 324319, 69497),
(901105, 100, 324320, 69497),
(901106, 100, 324321, 69497),
(901107, 100, 324322, 69497),
(901108, 100, 324323, 69497),
(901109, 100, 324324, 69497);

INSERT IGNORE INTO `gossip_menu` (`MenuID`,`TextID`,`VerifiedBuild`) VALUES
(901100, 901100, 0),
(901101, 901101, 0),
(901102, 901102, 0),
(901103, 901103, 0),
(901104, 901104, 0),
(901105, 901105, 0),
(901106, 901106, 0),
(901107, 901107, 0),
(901108, 901108, 0),
(901109, 901109, 0);

-- GossipOptionID per TDB convention: -(MenuID*256 + OptionID)
INSERT IGNORE INTO `gossip_menu_option` (`MenuID`,`GossipOptionID`,`OptionID`,`OptionNpc`,`OptionText`,`OptionBroadcastTextID`,`Language`,`Flags`,`ActionMenuID`,`ActionPoiID`,`GossipNpcOptionID`,`BoxCoded`,`BoxMoney`,`BoxText`,`BoxBroadcastTextID`,`SpellID`,`OverrideIconID`,`VerifiedBuild`) VALUES
-- Kassamekh (238170): greeting + trial options
(901100, -230681600, 0, 0, 'You come at a peculiar time, <name>. The roots remember you.', 0, 0, 1, 901101, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901101, -230681856, 0, 0, 'First trial: the Echo of the Hunt. Prove your patience. Begin?', 0, 0, 1, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901101, -230681857, 1, 0, 'Second trial: rivaling, and then taming the fiercest predators. Begin?', 0, 0, 1, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901101, -230681858, 2, 0, 'Goodbye.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
-- Orweyna (239522): follow (credit 86899 via SpellID/GossipNpcOptionID)
(901102, -230682112, 0, 0, 'The rift will not seal itself. Come.', 0, 0, 1, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901102, -230682113, 1, 0, 'Goodbye.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
-- Hagar (245090/252494): split (stay/leave)
(901103, -230682368, 0, 0, 'My path is my own.', 0, 0, 1, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901103, -230682369, 1, 0, 'But I wish to stay.', 0, 0, 1, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901103, -230682370, 2, 0, 'Goodbye.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
-- Dawn (233340) / Kuldas (217128): greetings
(901104, -230682624, 0, 0, 'I am Dawn, and this is Foreman Uzjax. The Awakening Protocol continues.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901105, -230682880, 0, 0, 'Watch my back while I commune with the machine, <name>.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
-- Adhelda (224806) / Brunhold (224807)
(901106, -230683136, 0, 0, 'On behalf of the Alliance, welcome.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901107, -230683392, 0, 0, 'Our paths now belong to ourselves.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
-- Eonka / Keem
(901108, -230683648, 0, 0, 'This rataani has seen no lightbloom. But the Rift protects us. Always.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100),
(901109, -230683904, 0, 0, 'I feed... the ground.', 0, 0, 0, 0, 0, NULL, 0, 0, NULL, 0, NULL, NULL, 100);

-- Bind menu to NPC: gossip opens via npcflag (0x1 GOSSIP) and is linked through
-- `creature_template_gossip` (read by ObjectMgr::LoadCreatureTemplateGossipMenus).
-- No C++ ScriptName needed for these simple dialogs.

-- Flags: some NPCs have npcflag=0; set GOSSIP (0x1) + QUESTGIVER (0x2) where relevant.
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1 WHERE `entry` IN (238170, 239522, 237210, 245090, 252494);
UPDATE `creature_template` SET `npcflag` = 3 WHERE `entry` IN (233340, 221839, 224782, 217128, 224806, 224807, 240225, 243930);

INSERT IGNORE INTO `creature_template_gossip` (`CreatureID`,`MenuID`,`VerifiedBuild`) VALUES
(238170, 901100, 0),
(238170, 901101, 0),
(239522, 901102, 0),
(237210, 901102, 0),
(245090, 901103, 0),
(252494, 901103, 0),
(233340, 901104, 0),
(221839, 901104, 0),
(224782, 901104, 0),
(217128, 901105, 0),
(224806, 901106, 0),
(224807, 901107, 0),
(240225, 901108, 0),
(243930, 901109, 0);

-- ---------------------------------------------------------------------------
-- [6] Conditions: gating the chain
-- ---------------------------------------------------------------------------
-- Embassy starters by race/faction: Alliance only (589) / Horde only (434).
-- SourceTypeOrReferenceId=19 = QUEST_GIVER.
INSERT IGNORE INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(19, 224806, 81887, 0, 0, 25, 0, 589, 0, 0, 0, 0, 0, '', 'Adhelda - Alliance races only'),
(19, 224806, 81888, 0, 0, 25, 0, 589, 0, 0, 0, 0, 0, '', 'Adhelda - Alliance races only'),
(19, 224807, 81889, 0, 0, 25, 0, 434, 0, 0, 0, 0, 0, '', 'Brunhold - Horde races only');

-- ============================================================================
-- END
-- ============================================================================