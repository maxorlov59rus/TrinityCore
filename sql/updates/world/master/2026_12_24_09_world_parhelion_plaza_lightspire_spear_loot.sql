-- 2026_12_24_09_world_parhelion_plaza_lightspire_spear_loot.sql
-- Parhelion Plaza (map 2953) — Lightspire Spear object (518640) loot.
-- In this branch GameObjectTemplate::GetLootId() for GAMEOBJECT_TYPE_CHEST (3)
-- returns chest.chestLoot = Data1, while Data0 = open/lockId (43).
-- Therefore set Data1 = 518640 (not Data0), and use the actual
-- gameobject_loot_template schema (no Reference column).

DELETE FROM `gameobject_loot_template` WHERE `Entry` = 518640 AND `Item` = 237140;

INSERT INTO `gameobject_loot_template`
  (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
VALUES
  (518640, 0, 237140, 100, 0, 1, 0, 1, 1, 'Lightspire Spear (Parhelion Plaza)');

UPDATE `gameobject_template`
  SET `data1` = 518640
WHERE `entry` = 518640 AND `type` = 3;

-- ROLLBACK:
-- UPDATE gameobject_template SET data1 = 0 WHERE entry = 518640 AND type = 3;
-- DELETE FROM gameobject_loot_template WHERE Entry = 518640 AND Item = 237140;