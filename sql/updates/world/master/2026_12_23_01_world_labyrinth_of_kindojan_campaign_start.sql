-- Лабиринт Киндо'джана: выдача первой кампании и стоковые квестовые NPC
-- Источник: Wowhead (quest=98832 start NPC 274915; quest=98833/98834/98836 NPC 248567, 265173, 277031)
-- QuestLineXQuest (6301, 6221) и CampaignXQuestLine (349 -> 6221) уже присутствуют в клиентских DB2.

UPDATE `creature_template`
SET `npcflag` = 2
WHERE `entry` IN (274915, 248567, 265173, 277031)
  AND (`npcflag` IS NULL OR `npcflag` = 0);

DELETE FROM `creature_queststarter` WHERE `id` = 274915 AND `quest` = 98832;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(274915, 98832, 69497);

DELETE FROM `creature` WHERE `guid` IN (30430038, 30430039);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`, `VerifiedBuild`) VALUES
(30430038, 274915, 0, 15968, 15968, '0', 8407.012, -3358.474, 61.6949, 0, 120, 0, 69497),
(30430039, 248567, 3043, 16913, 16913, '208', 976, 811, 0, 0, 120, 0, 69497);
