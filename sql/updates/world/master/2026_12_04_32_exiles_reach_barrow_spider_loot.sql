-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32187).
--
-- DB/Loot: Restore Barrow Spider and Barrow Spiderling loot on Exile's Reach.
-- Retail 12.1.7.71263 подтверждает пары источник/предмет и count=1.
-- Гарантированный мусор, мусор равного выбора и независимый шанс кольца —
-- ПРЕДЛОЖЕНИЯ НА РЕВЬЮ, а не измеренные вероятности Retail.
-- Шанс 10% для 175244 сохраняет прежнюю локальную правку; в захватах
-- одно кольцо на 23 разных трупа Barrow Spider.
-- Кольцо оставлено отдельным роллом, чтобы могло выпасть вместе с мусором.
-- Существующие ненулевые LootID, строки предметов и деньги не трогаем.
-- ============================================================

INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160394,0,3167,0,0,1,1,1,1,'Barrow Spider - observed item 3167; proposed equal-choice junk group'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item`=3167);

INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160394,0,3931,0,0,1,1,1,1,'Barrow Spider - observed item 3931; proposed equal-choice junk group'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item`=3931);

INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160394,0,175244,10,0,1,0,1,1,'Barrow Spider - observed Spider-Eye Ring; PROPOSED 10 percent, not a measured Retail rate'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item`=175244);

INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT 160433,0,3167,100,0,1,0,1,1,'Barrow Spiderling - observed item 3167; proposed guaranteed junk'
WHERE NOT EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160433 AND `ItemType`=0 AND `Item`=3167);

UPDATE `creature_template_difficulty` SET `LootID`=160394
WHERE `Entry`=160394 AND `DifficultyID` IN (0,1) AND `LootID`=0
  AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160394 AND `ItemType`=0 AND `Item` IN (3167,3931));

UPDATE `creature_template_difficulty` SET `LootID`=160433
WHERE `Entry`=160433 AND `DifficultyID` IN (0,1) AND `LootID`=0
  AND EXISTS (SELECT 1 FROM `creature_loot_template` WHERE `Entry`=160433 AND `ItemType`=0 AND `Item`=3167);
