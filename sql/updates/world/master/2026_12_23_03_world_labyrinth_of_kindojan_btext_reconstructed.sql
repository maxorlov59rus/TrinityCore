-- ============================================================
-- Лабиринт Киндо'джана: расстановка реплик (AUTHOR RECONSTRUCTION)
-- Спикеры/события — авторская реконструкция, НЕ подтверждены источниками.
-- Связанная карта: _kindojan_btext_map (SQL 2026_12_23_02).
-- ============================================================

-- creature_text: одна запись на BroadcastText; comment начинается с обязательной метки
DELETE FROM `creature_text` WHERE `comment` LIKE 'kindojan: reconstructed (author)%';

INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(248567, 0, 0, '', 16, 0, 100, 0, 0, 0, 0, 303772, 0, 'kindojan: reconstructed (author) - Valeera sigh (intro / between chambers)'),
(268152, 0, 0, '', 12, 0, 100, 0, 0, 0, 0, 304152, 0, 'kindojan: reconstructed (author) - Halazzi ready to speak (Halazzi Lair / loa phase)'),
(246409, 0, 0, '', 12, 0, 100, 0, 0, 0, 0, 304160, 0, 'kindojan: reconstructed (author) - Zul''Aman under siege (temple questline)'),
(268237, 0, 0, '', 12, 0, 100, 0, 0, 0, 0, 305115, 0, 'kindojan: reconstructed (author) - Face of Akil''zon (Akil''zon phase / temple quest)'),
(246409, 1, 0, '', 12, 0, 100, 0, 0, 0, 0, 305248, 0, 'kindojan: reconstructed (author) - Nalorakk defeated (phase line)'),
(246409, 1, 1, '', 12, 0, 100, 0, 4000, 0, 0, 305259, 0, 'kindojan: reconstructed (author) - Nalorakk defeated (continuation, one monologue)'),
(271397, 0, 0, '', 12, 0, 100, 0, 0, 0, 0, 305262, 0, 'kindojan: reconstructed (author) - Jan''alai reborn'),
(246409, 2, 0, '', 12, 0, 100, 0, 0, 0, 0, 305271, 0, 'kindojan: reconstructed (author) - Forgive us, Jan''alai'),
(246409, 3, 0, '', 12, 0, 100, 0, 0, 0, 0, 309236, 0, 'kindojan: reconstructed (author) - Uncle Kinduru line (flooded hall)');

-- SmartAI-триггеры для NPC, у которых уже есть SmartAI (и для Валиры включаем SmartAI)
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 248567;

DELETE FROM `smart_scripts` WHERE `comment` LIKE 'kindojan: reconstructed (author)%';

INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
 `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
 `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
 `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(248567, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'kindojan: reconstructed (author) - Valeera on aggro: sigh (BText 303772)'),
(268152, 0, 2, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'kindojan: reconstructed (author) - Halazzi on aggro: ready to speak (BText 304152)'),
(268237, 0, 2, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'kindojan: reconstructed (author) - Face of Akil''zon on aggro (BText 305115)'),
(271397, 0, 1, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'kindojan: reconstructed (author) - Jan''alai flame on aggro (BText 305262)');

-- Примечание: 246409 (Zul'jarra) имеет ScriptName='npc_zuljarra_den', поэтому его
-- creature_text (GroupID 0/1/2/3) нужно вызывать из C++-скрипта через Talk().

-- ============================================================
-- ROLLBACK: раскомментировать и выполнить, когда появятся подтверждённые данные
-- ============================================================
-- DELETE FROM `creature_text` WHERE `comment` LIKE 'kindojan: reconstructed (author)%';
-- DELETE FROM `smart_scripts` WHERE `comment` LIKE 'kindojan: reconstructed (author)%';
-- UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 248567;
