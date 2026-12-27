-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32176).
--
-- DB/Creature: Restore repair service for Exile's Reach quartermasters.
-- Quartermaster Richter (156800) и Provisioner Jin'hake (167213) имеют роль
-- «припасы и ремонт», но в шаблоне нет флага UNIT_NPC_FLAG_REPAIR (0x1000),
-- поэтому в окне торговли нет кнопки ремонта.
--
-- В аудированной БД issue значения были: Richter 641 -> 4737,
-- Jin'hake 640 -> 4736 (641 | 0x1000 = 4737, 640 | 0x1000 = 4736).
-- На нашей БД значения совпадают с аудитом (641 и 640), поэтому
-- используем побитовое ИЛИ, чтобы не затереть прочие флаги.
-- ============================================================

UPDATE `creature_template` SET `npcflag` = `npcflag` | 0x1000 WHERE `entry` = 156800;
UPDATE `creature_template` SET `npcflag` = `npcflag` | 0x1000 WHERE `entry` = 167213;
