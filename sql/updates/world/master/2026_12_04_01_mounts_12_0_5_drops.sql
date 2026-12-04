-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: mounts_12_0_5 (Midnight patch 12.0.5 — mounts).
--
-- Новые маунты патча 12.0.5. Источники по гайду Wowhead:
--   Ritual Sites (инстансы Daggerspine Point 2594, Broken Throne 2585),
--   Void Assaults, Decor Duels, Mythic+ (Keystone Myth).
--
-- ЭТАП 1: маунты-ДРОПЫ с существ (функционально).
--   void-touched snapdragon  (item 270041) <- NPC 263617 (Daggerspine Point)
--   void-corrupted hex eagle (item 269828) <- NPC 263527 (Broken Throne)
--   witherbark warbear mother(item 260421) <- NPC 263381 (Broken Throne)
--
-- ЭТАП 2 (нужны данные клиентского DB2, в серверной БД отсутствуют):
--   Сержант Ворнин (255503), Ritual Sites Renown:
--     void-touched hawkstrider (item 268578) — 4500 Voidlight Marl (curr 3316), renown 8
--     unbound manawyrm        (item 264348) — 6000 Voidlight Marl (3316)
--   Организатор Флойриан (256084), Decor Duels:
--     magister's spell bee    (item 268481) — 500 Illusionary Coin (curr 3393)
--   Линдорми (259053), Keystone Myth (item 275436):
--     azure deathwalker 275440, amethyst mechsuit 275442,
--     "blue-chip" 275444, "profit-green" 275445, high-yield 275446,
--     speculative 275447 — по 1 Keystone Myth Saddle
--   Крафт: void-corrupted lynx (item 270058), кожевничество (рецепт 272391/272392).
--   Причина блокера: npc_vendor.ExtendedCost ссылается на item_extended_cost,
--   а в серверной БД есть лишь 6 записей, валюты 3316/3393/275436 отсутствуют.
-- ============================================================

-- ------------------------------------------------------------
-- ЭТАП 1: дропы маунтов с существ Ritual Sites
-- ------------------------------------------------------------

-- Void-Touched Snapdragon (263617) -> Void-Touched Snapdragon (270041)
DELETE FROM `creature_loot_template` WHERE `Entry` = 263617 AND `Item` = 270041;
INSERT INTO `creature_loot_template`
(`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(263617,0,270041,100,0,1,0,1,1,'Void-Touched Snapdragon - mount drop');

-- Void-Corrupted Hex Eagle (263527) -> Void-Corrupted Hex Eagle claw (269828)
DELETE FROM `creature_loot_template` WHERE `Entry` = 263527 AND `Item` = 269828;
INSERT INTO `creature_loot_template`
(`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(263527,0,269828,100,0,1,0,1,1,'Void-Corrupted Hex Eagle - mount drop');

-- Angry Amani Warbear (263381) -> Witherbark Warbear Mother (260421)
DELETE FROM `creature_loot_template` WHERE `Entry` = 263381 AND `Item` = 260421;
INSERT INTO `creature_loot_template`
(`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(263381,0,260421,100,0,1,0,1,1,'Angry Amani Warbear - Witherbark Warbear Mother mount drop');
