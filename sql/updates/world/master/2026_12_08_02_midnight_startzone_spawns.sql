-- ============================================================================
-- spawns_startzones_final.sql  (2026-12-08)
-- Спавны NPC/GO стартовых зон Харандар (map 2694, zone 15355) и
-- стартового мира земельников (map 2739, zone 15342) + посольства.
-- Схема форка: creature.id (не id1), spawnDifficulties/phaseUseFlags/PhaseId/
-- PhaseGroup/terrainSwapMap/VerifiedBuild обязательны; без жёстких guid --
-- guid берутся через (SELECT MAX(guid)+1). Идемпотентно (INSERT ... SELECT
-- WHERE NOT EXISTS по (id,map,координаты)-якорю; допускает повторный запуск).
-- VERIFY: точные координаты миров 2694/2739 — после сборки ADT/.gps;
-- здесь стоят якоря существующих спавнов + свободные точки сценарного мира.
-- ============================================================================

-- [1] Перенос Кулдаса-земельника: конфиговый 210318 (рейдовый элитник TWW) -> 217128 (Speaker Kuldas)
DELETE FROM `creature_queststarter` WHERE `id` = 210318 AND `quest` IN (79203, 79204);
DELETE FROM `creature_questender`   WHERE `id` = 210318 AND `quest` IN (79203, 79204);
INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`) VALUES (217128, 79203), (217128, 79204);
INSERT IGNORE INTO `creature_questender`   (`id`, `quest`) VALUES (217128, 79203), (217128, 79204);

-- [2] Спавн NPC, которых нет в мире (все шаблоны уже в TDB).
-- Харандар (map 2694, zone 15355): якоря существующих спавнов 245090 (1268,943),
-- 239522 (-94,-2131), 237866/237865 — новые точки рядом с якорями.
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curHealthPct`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`)
SELECT COALESCE((SELECT MAX(`guid`)+1 FROM `creature` c),1) + n, t.entry, 2694, 15355, 0, '0', 0, 0, 0, -1, t.modelid1, 0,
  anchor_x + dx, anchor_y + dy, anchor_z, 0, 300, 2, 0, NULL, 0, t.npcflag, NULL, NULL, NULL, '', NULL, 69497
FROM (
  SELECT 217128 AS entry, 1268.13 AS anchor_x, 943.05 AS anchor_y, 1332.67 AS anchor_z, 3.5 AS dx, -2.5 AS dy, 1 AS n, 1 AS modelid1, 35 AS npcflag
  UNION ALL SELECT 252494, 1268.13, 943.05, 1332.67, -3.0, 2.0, 2, 1, 35
  UNION ALL SELECT 233340, -94.3247, -2131.44, 1172.85, 2.0, 2.0, 3, 1, 35
  UNION ALL SELECT 238170, -94.3247, -2131.44, 1172.85, -2.5, -1.5, 4, 1, 35
) t
LEFT JOIN `creature` ex ON ex.id = t.entry AND ex.map = 2694
WHERE ex.guid IS NULL;

-- [3] Стартовый мир земельников (map 2739, zone 15342): Заря (гивер/эндер 79200),
-- Кулдас (79203/79204), спарринг-мобы 221912x3 + 227273x3, сканер 222024.
-- Координаты свободные (сценарный мир; точные — после сборки 2739 / .gps).
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curHealthPct`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`)
SELECT COALESCE((SELECT MAX(`guid`)+1 FROM `creature` c),1) + n, t.entry, 2739, 15342, 0, '0', 0, 0, 0, -1, t.modelid, 0,
  t.x, t.y, t.z, t.o, 300, 0, 0, NULL, 0, t.npcflag, NULL, NULL, NULL, '', NULL, 69497
FROM (
  SELECT 233340 AS entry, 1 AS n, 0.0 AS x, 0.0 AS y, 0.0 AS z, 0 AS o, 1 AS modelid, 35 AS npcflag
  UNION ALL SELECT 217128, 2, 5.0, 5.0, 0.0, 0, 1, 35
  UNION ALL SELECT 222024, 3, -5.0, 5.0, 0.0, 0, 1, 35
  UNION ALL SELECT 221912, 4, 20.0, 0.0, 0.0, 1.5, 1, 35
  UNION ALL SELECT 221912, 5, 22.0, 2.0, 0.0, 1.5, 1, 35
  UNION ALL SELECT 221912, 6, 18.0, -2.0, 0.0, 1.5, 1, 35
  UNION ALL SELECT 227273, 7, -20.0, 0.0, 0.0, 4.5, 1, 35
  UNION ALL SELECT 227273, 8, -22.0, 2.0, 0.0, 4.5, 1, 35
  UNION ALL SELECT 227273, 9, -18.0, -2.0, 0.0, 4.5, 1, 35
) t
LEFT JOIN `creature` ex ON ex.id = t.entry AND ex.map = 2739
WHERE ex.guid IS NULL;

-- [4] Посольства: Adhelda (Alliance, Stormwind, map 0), Brunhold (Horde, Orgrimmar, map 1).
-- Шаблоны есть; спавнов нет. Точки — рядом со штатными послами (Мургард 133362 -8172,801; Blackguard 1570,-4191).
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`currentwaypoint`,`curHealthPct`,`MovementType`,`npcflag`,`unit_flags`,`unit_flags2`,`unit_flags3`,`ScriptName`,`StringId`,`VerifiedBuild`)
SELECT COALESCE((SELECT MAX(`guid`)+1 FROM `creature` c),1) + n, t.entry, t.map, t.zone, 0, '0', 0, 0, 0, -1, t.modelid, 0,
  t.x, t.y, t.z, t.o, 300, 0, 0, NULL, 0, t.npcflag, NULL, NULL, NULL, '', NULL, 69497
FROM (
  SELECT 224806 AS entry, 0 AS map, 1519 AS zone, 1 AS n, -8172.6 + 0.5 AS x, 801.1 - 0.5 AS y, 89.1782 AS z, 3.0 AS o, 1 AS modelid, 35 AS npcflag
  UNION ALL SELECT 224807, 1, 1637, 2, 1570.3 + 0.5, -4191.3 - 0.5, 89.0, 3.0, 1, 35
) t
LEFT JOIN `creature` ex ON ex.id = t.entry AND ex.map = t.map
WHERE ex.guid IS NULL;

-- [5] GO: 89402 берётся со Scouting Map. В шаблонах есть деко-карты (type 5) —
-- для квестгивера нужен type 2. Создаём кастомную заглушку в безопасном диапазоне
-- и вешаем gameobject_queststarter. GO-спавн — в Sanctum of Light Луносвета (map 530).
REPLACE INTO `gameobject_template`
  (`entry`,`type`,`displayId`,`name`,`IconName`,`castBarCaption`,`unk1`,`size`,
   `Data0`,`Data1`,`Data2`,`Data3`,`Data4`,`Data5`,`Data6`,`Data7`,`Data8`,`Data9`,
   `Data10`,`Data11`,`Data12`,`Data13`,`Data14`,`Data15`,`Data16`,`Data17`,`Data18`,`Data19`,
   `Data20`,`Data21`,`Data22`,`Data23`,`Data24`,`Data25`,`Data26`,`Data27`,`Data28`,`Data29`,
   `Data30`,`Data31`,`Data32`,`Data33`,`ContentTuningId`,`RequiredLevel`,`AIName`,`ScriptName`,`StringId`,`VerifiedBuild`)
VALUES (900001, 2, 65715, 'Scouting Map (Sanctum of Light)', '', '', '', 1.0,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 0, 0, '', '', NULL, 69497);
INSERT IGNORE INTO `gameobject_queststarter` (`id`, `quest`) VALUES (900001, 89402);
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnDifficulties`,`phaseUseFlags`,`PhaseId`,`PhaseGroup`,`terrainSwapMap`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`StringId`,`VerifiedBuild`)
SELECT COALESCE((SELECT MAX(`guid`)+1 FROM `gameobject` g),1), 900001, 530, 3430, 0, '0', 0, 0, 0, -1,
  45.34, 47.28, 4.0, 0, 0, 0, 0, 1, 300, 100, 1, '', NULL, 69497
WHERE NOT EXISTS (SELECT 1 FROM `gameobject` WHERE id = 900001);

-- [6] Контроль
-- SELECT id, map, COUNT(*) FROM creature WHERE id IN (217128,252494,233340,238170,224806,224807,221912,227273,222024) GROUP BY id, map ORDER BY id;
-- SELECT id, quest FROM creature_queststarter WHERE id IN (217128,252494,245090) ORDER BY id LIMIT 20;
-- SELECT id, quest FROM gameobject_queststarter WHERE quest = 89402;
-- SELECT COUNT(*) FROM creature WHERE map = 2739;  -- ожидаем 13
-- SELECT COUNT(*) FROM gameobject WHERE id = 900001;  -- ожидаем 1