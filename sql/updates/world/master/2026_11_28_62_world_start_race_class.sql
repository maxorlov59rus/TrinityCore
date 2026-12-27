-- VERIFY: SELECT race, class, map, intro_movie_id, intro_scene_id FROM playercreateinfo WHERE (race, class) IN ((24,6),(29,12));
-- Источники: клиент DB2 12.1.5 (CharBaseInfo, ChrClasses, ChrRaces, dbc/ruRU),
-- Warcraft Wiki "Class" (13 игровых классов) и живая БД world TDB 1210.26091.
--
-- В class_expansion_requirement оба сочетания уже разрешены (6/24 и 12/29),
-- но строк playercreateinfo нет, поэтому Player::Create отказывает в создании персонажа.
-- Шаблоны взяты из той же живой БД:
--   24:6  (нейтральный пандарен — рыцарь смерти) копирует 26:6;
--   29:12 (эльф Бездны — охотник на демонов) копирует 10:12.
-- Классы 14 (Adventurer) и 15 (Traveler) присутствуют в клиентской таблице,
-- но не входят в CLASSMASK_ALL_PLAYABLE ядра и не являются игровыми — намеренно не добавляются.

-- Удаление делает повторное применение файла идемпотентным.
DELETE FROM `playercreateinfo` WHERE (`race`, `class`) IN ((24, 6), (29, 12));
DELETE FROM `playercreateinfo_action` WHERE (`race`, `class`) IN ((24, 6), (29, 12));
DELETE FROM `playercreateinfo_item` WHERE (`race`, `class`) IN ((24, 6), (29, 12));

-- Стартовые точки, вступительные сцены и кинематографические ролики.
INSERT INTO `playercreateinfo`
    (`race`, `class`, `map`, `position_x`, `position_y`, `position_z`, `orientation`,
     `npe_map`, `npe_position_x`, `npe_position_y`, `npe_position_z`, `npe_orientation`,
     `npe_transport_guid`, `intro_movie_id`, `intro_scene_id`, `npe_intro_scene_id`)
VALUES
    (24, 6, 2297, 481.803, -2124.66, 840.857, 3.11049, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 2394, NULL),
    (29, 12, 1481, 1180.64, 3284.96, 70.3484, 4.76134, NULL, NULL, NULL, NULL, NULL, NULL, 469, NULL, NULL);

-- Стартовые панели действий: те же спеллы, что у остальных рыцарей смерти и охотников на демонов.
INSERT INTO `playercreateinfo_action` (`race`, `class`, `button`, `action`, `type`) VALUES
    (24, 6, 0, 316239, 0),
    (24, 6, 1, 47541, 0),
    (24, 6, 2, 53428, 0),
    (24, 6, 3, 43265, 0),
    (24, 6, 5, 49576, 0),
    (24, 6, 9, 107079, 0),
    (29, 12, 0, 344865, 0),
    (29, 12, 1, 344859, 0),
    (29, 12, 2, 344862, 0),
    (29, 12, 9, 202719, 0),
    (29, 12, 10, 188501, 0),
    (29, 12, 11, 200175, 0);

-- VERIFY ожидается: 2 строки playercreateinfo и по 6 действий для 24:6 и 29:12.
-- VERIFY: SELECT race, class, COUNT(*) FROM playercreateinfo_action WHERE (race, class) IN ((24,6),(29,12)) GROUP BY race, class;
