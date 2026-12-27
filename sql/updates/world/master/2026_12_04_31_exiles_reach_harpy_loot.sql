-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32190).
--
-- DB/Loot: restore Harpy Roost creature loot and observed coin ranges.
-- Наблюдения Retail 12.1.7 (build 71263), Альянс и Орда:
--   152571 Harpy Snatcher  — 9 ответов: 4775x1 трижды, 4776x1 один раз, 5 без предмета; 3..16c
--   152843 Harpy Boltcaller — 3 ответа: 4775x1 один раз, два без предмета; 5/11/14c
--   152998 Hunting Worg    — 24 ответа: 3299x1 каждый, 0 меди
--   156986 Ogre Taskmaster — 2 ответа: 175240x1 каждый, 5c и 10c
-- Наличие предметов наблюдалось напрямую; все проценты и границы монет
-- ниже — явные предложения на ревью, а не измеренные распределения Retail.
-- ============================================================

START TRANSACTION;

UPDATE `creature_template_difficulty` SET `LootID`=`Entry`
WHERE `Entry` IN (152571,152843,152998,156986)
  AND `DifficultyID` IN (0,1) AND `LootID`=0;

UPDATE `creature_template_difficulty` SET `GoldMin`=3,`GoldMax`=16
WHERE `Entry`=152571 AND `DifficultyID` IN (0,1) AND `GoldMin`=0 AND `GoldMax`=0;

UPDATE `creature_template_difficulty` SET `GoldMin`=5,`GoldMax`=14
WHERE `Entry`=152843 AND `DifficultyID` IN (0,1) AND `GoldMin`=0 AND `GoldMax`=0;

UPDATE `creature_template_difficulty` SET `GoldMin`=5,`GoldMax`=10
WHERE `Entry`=156986 AND `DifficultyID` IN (0,1) AND `GoldMin`=0 AND `GoldMax`=0;

-- Не заменяем более широкие данные, только дополняем прежние локальные выборки.
UPDATE `creature_template_difficulty` SET `GoldMax`=16
WHERE `Entry`=152571 AND `DifficultyID` IN (0,1) AND `GoldMin`=3 AND `GoldMax`=15;

UPDATE `creature_template_difficulty` SET `GoldMin`=5
WHERE `Entry`=156986 AND `DifficultyID` IN (0,1) AND `GoldMin`=10 AND `GoldMax`=10;

INSERT INTO `creature_loot_template`
 (`Entry`,`Item`,`ItemType`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`)
SELECT `proposed`.`Entry`,`proposed`.`Item`,`proposed`.`ItemType`,`proposed`.`Chance`,
       `proposed`.`QuestRequired`,`proposed`.`LootMode`,`proposed`.`GroupId`,
       `proposed`.`MinCount`,`proposed`.`MaxCount`,`proposed`.`Comment`
FROM (
 SELECT 152571 AS `Entry`,4775 AS `Item`,0 AS `ItemType`,25 AS `Chance`,
        0 AS `QuestRequired`,1 AS `LootMode`,1 AS `GroupId`,1 AS `MinCount`,1 AS `MaxCount`,
        'Harpy Snatcher - observed item; proposed25pct, allows itemless loot' AS `Comment`
 UNION ALL SELECT 152571,4776,0,25,0,1,1,1,1,
        'Harpy Snatcher - observed item; proposed25pct, allows itemless loot'
 UNION ALL SELECT 152843,4775,0,25,0,1,1,1,1,
        'Harpy Boltcaller - observed item and itemless responses; proposed25pct'
 UNION ALL SELECT 152998,3299,0,100,0,1,0,1,1,
        'Hunting Worg - twenty-four observed single-item awards; proposed guaranteed drop'
 UNION ALL SELECT 156986,175240,0,100,0,1,0,1,1,
        'Ogre Taskmaster - observed single-item award; proposed guaranteed drop'
) AS `proposed`
WHERE NOT EXISTS (
 SELECT 1 FROM `creature_loot_template` AS `existing`
 WHERE `existing`.`Entry`=`proposed`.`Entry` AND `existing`.`Item`=`proposed`.`Item`
   AND `existing`.`ItemType`=`proposed`.`ItemType`
);

COMMIT;
