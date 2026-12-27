-- Dragonflight (DFF) world content — creature_loot.sql
-- Combined from 2 Midnight campaign SQL files (2026_12_26)
-- Generated for TrinityCore2; additive world release data; source campaigns: 192, 229
SET NAMES utf8mb4;


-- ===== Campaign 192: 2026_12_26_03_world_c192_creature_loot.sql =====
-- Кампания 192 «Важная цель» — дроп существ (world.creature_loot_template)
-- Строк: 16; entry: 1. Источник: лист «Дроп»
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `creature_loot_template` WHERE `Entry` IN (189729);
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(189729,0,193404,11,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193416,6,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193736,3,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193738,9,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193739,11,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193740,11,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193741,9,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193742,4,0,1,0,1,1,'Halls of Infusion'),
(189729,0,196975,10,0,1,0,1,1,'Halls of Infusion'),
(189729,0,197007,10,0,1,0,1,1,'Halls of Infusion'),
(189729,0,198056,5,0,1,0,1,1,'Halls of Infusion'),
(189729,0,198512,5,0,1,0,1,1,'Halls of Infusion'),
(189729,0,201471,4,0,1,0,1,1,'Halls of Infusion'),
(189729,0,202002,0.01,0,1,0,1,1,'Halls of Infusion'),
(189729,0,212682,1.2,0,1,0,1,1,'Halls of Infusion'),
(189729,0,220737,0.6,0,1,0,1,1,'Halls of Infusion');

-- ===== Campaign 229: 2026_12_26_03_world_c229_creature_loot.sql =====
-- Кампания 229 «Наверстываем!» — дроп существ (world.creature_loot_template)
-- Строк: 16; entry: 1. Источник: лист «Дроп»
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `creature_loot_template` WHERE `Entry` IN (189729);
INSERT INTO `creature_loot_template` (`Entry`,`ItemType`,`Item`,`Chance`,`QuestRequired`,`LootMode`,`GroupId`,`MinCount`,`MaxCount`,`Comment`) VALUES
(189729,0,193404,11,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193416,6,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193736,3,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193738,9,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193739,11,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193740,11,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193741,9,0,1,0,1,1,'Halls of Infusion'),
(189729,0,193742,4,0,1,0,1,1,'Halls of Infusion'),
(189729,0,196975,10,0,1,0,1,1,'Halls of Infusion'),
(189729,0,197007,10,0,1,0,1,1,'Halls of Infusion'),
(189729,0,198056,5,0,1,0,1,1,'Halls of Infusion'),
(189729,0,198512,5,0,1,0,1,1,'Halls of Infusion'),
(189729,0,201471,4,0,1,0,1,1,'Halls of Infusion'),
(189729,0,202002,0.01,0,1,0,1,1,'Halls of Infusion'),
(189729,0,212682,1.2,0,1,0,1,1,'Halls of Infusion'),
(189729,0,220737,0.6,0,1,0,1,1,'Halls of Infusion');
