-- Лабиринт Киндо'джана: помеченная карта BroadcastText -> NPC/событие
-- conf: confirmed | guess | probable_zone_content
-- В creature_text/smart_scripts попадают только строки со статусом confirmed.

CREATE TABLE IF NOT EXISTS `_kindojan_btext_map` (
  `btext_id` INT NOT NULL,
  `npc_entry` INT NOT NULL,
  `event_hint` VARCHAR(64) NOT NULL,
  `conf` ENUM('confirmed','guess','probable_zone_content') DEFAULT 'guess',
  `note` VARCHAR(255) DEFAULT NULL,
  PRIMARY KEY (`btext_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

DELETE FROM `_kindojan_btext_map` WHERE `btext_id` IN
(303772, 309236, 304152, 304160, 305115, 305248, 305259, 305262, 305271);

INSERT INTO `_kindojan_btext_map` (`btext_id`, `npc_entry`, `event_hint`, `conf`, `note`) VALUES
(303772, 248567, 'intro / between chambers', 'guess', 'Валира (Valeera Sanguinar, Лабиринт); emote-текст; альт. entry 274915 (Valira, Eversong)'),
(309236, 246409, 'after Kinduru intro quest', 'guess', 'Реплика о Киндуру; спикер не подтверждён, кандидат — Зул''джарра (246409)'),
(304152, 268152, 'Halazzi Lair / loa phase', 'guess', 'Спорная: возможно, зонный квест; кандидат — Тень Халаззи (268152)'),
(304160, 246409, 'Zul''Aman temple questline', 'probable_zone_content', 'Не Лабиринт: зонный сюжет Зул''Амана; кандидат — Зул''джарра (246409)'),
(305115, 268237, 'Akil''zon phase / temple quest', 'guess', 'Спорная: возможно, зонный квест; кандидат — Лик Акил''зон (268237)'),
(305248, 246409, 'Nalorakk temple quest', 'probable_zone_content', '«Мы одолели Налоракка» — зонный сюжет; кандидат — Зул''джарра (246409)'),
(305259, 246409, 'Nalorakk temple quest', 'probable_zone_content', 'Продолжение 305248, один монолог с задержкой; кандидат — Зул''джарра (246409)'),
(305262, 271397, 'Jan''alai temple quest', 'probable_zone_content', '«Джан''алай... переродилась!» — зонный сюжет; кандидат — Пламя Джан''алай (271397)'),
(305271, 246409, 'Jan''alai temple quest', 'probable_zone_content', '«Прости нас, Джан''алай» — зонный сюжет; кандидат — Зул''джарра (246409)');
