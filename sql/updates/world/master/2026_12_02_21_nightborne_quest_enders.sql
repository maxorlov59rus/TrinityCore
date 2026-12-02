-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Раса 27 (Ночнорождённые): эндеры и стартеры квестов стартовой зоны.
-- Ветка: nightborne-allied-race (не master).
--
-- Проблема: в зоне Сурамар (QuestSortID 7637) 0 квестов имеют стартера,
-- а 257 имеют только эндера. У ключевых эндеров нет спавнов:
--   98312  First Arcanist Thalyssra  — эндер 40009 (+4 квеста)
--   102600 Arcanist Valtrois         — эндер 40010
--   101499 Chief Telemancer Oculeth  — эндер 40011
-- Без них выполненный квест невозможно сдать.
--
-- Патч ставит этих НПС у стартовой точки (288.381 / 3352.23 / 145.444)
-- и добавляет стартеров для квестов, которые они же и принимают.
-- ============================================================

DELETE FROM `creature` WHERE `guid` IN
(
    3530000000004020,
    3530000000004021,
    3530000000004022
);

INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`,
 `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`,
 `position_x`, `position_y`, `position_z`, `orientation`,
 `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`,
 `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`,
 `ScriptName`, `StringId`, `VerifiedBuild`)
VALUES
-- Эндер 40009 — Первая арканистка Талайсра
(3530000000004020, 98312, 1220, 0, 0, 0, 0, NULL, NULL, -1, 0, 0,
 283.000, 3358.000, 145.444, 1.570000,
 300, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),

-- Эндер 40010 — Арканистка Валтор
(3530000000004021, 102600, 1220, 0, 0, 0, 0, NULL, NULL, -1, 0, 0,
 293.000, 3358.000, 145.444, 4.712000,
 300, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),

-- Эндер 40011 — Главный телепат Окулет
(3530000000004022, 101499, 1220, 0, 0, 0, 0, NULL, NULL, -1, 0, 0,
 297.000, 3352.000, 145.444, 4.712000,
 300, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0);

INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(98312, 40009, 0),
(102600, 40010, 0),
(101499, 40011, 0)
ON DUPLICATE KEY UPDATE `VerifiedBuild` = VALUES(`VerifiedBuild`);
