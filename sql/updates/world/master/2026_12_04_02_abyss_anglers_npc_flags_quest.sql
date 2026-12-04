-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: abyss_anglers (Midnight 12.0.x — Abyss Anglers).
--
-- «Abyss Anglers» (Ловцы Бездны) — подводное дело у берегов Зуламана.
-- Стартовый NPC: Depthdiver Jeju (240195), квест 96388
-- «Joining the Abyss Anglers». Вендор наград: Depthdiver Tu'nakit
-- (260180), валюта — Angler Pearls (3373).
--
-- Этап 1 (основа, без координат):
--   - флаги NPC (квестгивер/вендор);
--   - привязка квеста 96388 к Depthdiver Jeju.
--
-- Этап 2 (нужны данные из игры/клиента):
--   - спавн 240195/260180 на острове у Зуламана (/way #2437 68.2 20.0)
--     — нужны мировые координаты (.gps);
--   - ассортимент вендора 260180 (цена в Angler Pearls 3373), нужны
--     item_extended_cost для валюты 3373, которой нет в серверной БД;
--   - механика погружений (кислород, гарпун, очки, рыба, реликвии) —
--     это клиентские спеллы/ачивки (Dash 1224693, Fire Harpoon 1253023,
--     Surface! 1260426 и т.д.), требуют написания скриптов/AI.
-- ============================================================

-- 1. Флаги NPC: Jeju — квестгивер (2) + вендор апгрейдов (128);
--    Tu'nakit — вендор наград (128).
UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 | 128 WHERE `entry` = 240195;
UPDATE `creature_template` SET `npcflag` = `npcflag` | 128       WHERE `entry` = 260180;

-- 2. Привязка квеста 96388 к Depthdiver Jeju (240195)
DELETE FROM `creature_queststarter` WHERE `id` = 240195 AND `quest` = 96388;
INSERT INTO `creature_queststarter` (`id`,`quest`,`VerifiedBuild`) VALUES (240195, 96388, 0);

DELETE FROM `creature_questender` WHERE `id` = 240195 AND `quest` = 96388;
INSERT INTO `creature_questender` (`id`,`quest`,`VerifiedBuild`) VALUES (240195, 96388, 0);
