-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: decor_duels (Decor Duels — Midnight 12.0.5).
--
-- «Decor Duels» (Декоративные дуэли) — казуальный prop-hunt PvP
-- в Луносвете (площадь Соколиных Крыльев). Патч 12.0.5; в 12.1
-- режим закрыт, но NPC/валюта/товары остались в клиенте.
--
-- Этап 1 (основа): привязка дейли-квеста к NPC.
--   Квест 93870 «The Ephemeron Masquerade» выдаёт/сдаёт
--   Propagandist Naicira (NPC 256697).
--
-- Спавны NPC (Gamesmaster Fleurian 256084, Displaced Decor Duel
-- Vendor 264056, Propagandist Naicira 256697) — этап 2: нужны
-- мировые координаты из игры (.gps на площади Соколиных Крыльев),
-- т.к. в гайде только UI-координаты (31.6, 76.7, зона 2393).
-- Валюта 3393 (Illusionary Coin) и товары вендора — этап 3:
-- данные грузятся из клиентского DB2 (sparse в серверной БД).
-- ============================================================

-- Привязка квеста 93870 к Propagandist Naicira (256697)
DELETE FROM `creature_queststarter` WHERE `id` = 256697 AND `quest` = 93870;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(256697, 93870, 0);

DELETE FROM `creature_questender` WHERE `id` = 256697 AND `quest` = 93870;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(256697, 93870, 0);
