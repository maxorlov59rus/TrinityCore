SET NAMES utf8mb4;

-- Площадь Паргелия (map 2953): способности, SmartAI, объекты и уточнение LFG-позиции

-- Способности NPC (Wowhead): 207167 у слизней/шаманов; 1289224 и 1303316 у Плодящегося ядорожденного
DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (259559,259561,259586,267011,270592,270788,270824);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(259559, 0, 207167, 69497),
(259561, 0, 207167, 69497),
(259586, 0, 207167, 69497),
(267011, 0, 207167, 69497),
(270592, 0, 207167, 69497),
(270788, 0, 207167, 69497),
(270824, 0, 1289224, 69497),
(270824, 1, 1303316, 69497);

-- SmartAI босса 270824 (авторская базовая ротация по способностям Wowhead)
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 270824;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 270824 AND `source_type` = 0 AND `comment` LIKE 'Площадь Паргелия:%';
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
 `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
 `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
 `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(270824, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 8000, 12000, 0, 11, 1289224, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Площадь Паргелия: Плодящийся ядорожденный - Удар гидры (1289224)'),
(270824, 0, 1, 0, 0, 0, 100, 0, 7000, 7000, 10000, 15000, 0, 11, 1303316, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 'Площадь Паргелия: Плодящийся ядорожденный - Ядовитые брызги (1303316)');

-- Объекты сценария: Импровизированное чародейское устройство (561160) и Пилон Бездны (629064)
DELETE FROM `gameobject_template` WHERE `entry` IN (561160, 629064);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(561160, 10, 103672, 'Импровизированное чародейское устройство', 1, 69497),
(629064, 10, 116620, 'Пилон Бездны', 1, 69497);

-- Варианты Story Площади Паргелия (справочная карта; scenarios хранит один активный сценарий на map/difficulty)
CREATE TABLE IF NOT EXISTS `_parhelion_plaza_scenarios` (
  `map` INT NOT NULL,
  `difficulty` INT NOT NULL,
  `scenario_id` INT NOT NULL,
  `variant` VARCHAR(8) NOT NULL,
  `note` VARCHAR(255) DEFAULT NULL,
  PRIMARY KEY (`map`, `difficulty`, `scenario_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

REPLACE INTO `_parhelion_plaza_scenarios` (`map`, `difficulty`, `scenario_id`, `variant`, `note`) VALUES
(2953, 208, 3074, 'V01', 'Базовый сценарий: Ксаяна / защита Площади Паргелия / Гладий Слаурна'),
(2953, 208, 3075, 'V02', 'Альтернативный Story: Ромуул / Bolts and Voidlumberers / Гладий Слаурна'),
(2953, 208, 3100, 'V03', 'Альтернативный Story: Ромуул / бомбы и порталы / Гладий Слаурна / эвакуация'),
(2953, 208, 3298, 'V04', 'Альтернативный Story: Ксаяна / слизни и шаманы Ула''тек / Плодящийся ядорожденный');

-- Уточнение LFG-позиции: область входа по кластеру NPC 253452/253350 (Wowhead zone 16542, 67-70 / 26-27)
UPDATE `lfg_dungeon_template` SET `position_x` = 10920.000, `position_y` = -4145.000, `position_z` = 0 WHERE `dungeonId` = 3018;
