-- 2026_12_23_20_world_delve_checkpoint.sql
-- Чекпойнт дельвы: привязка ScriptName к камню и Explorer's Supplies.
-- ВНИМАНИЕ: entry камней — КЛИЕНТ-ЧЕК. Пока entry не сняты с клиента,
-- оба UPDATE закомментированы: ScriptName без существующего entry не навредит,
-- но применять файл осмысленно только после заполнения.

-- ? Заменить 0 на фактический entry камня чекпойнта (GO рядом с точкой респавна):
-- UPDATE `gameobject_template` SET `ScriptName` = 'go_delve_checkpoint'
--   WHERE `entry` = 0;

-- ? Заменить 0 на фактический entry Explorer's Supplies:
-- UPDATE `gameobject_template` SET `ScriptName` = 'go_delve_supplies'
--   WHERE `entry` = 0;

-- Проверка после применения:
-- SELECT entry, ScriptName FROM `gameobject_template`
--   WHERE `ScriptName` IN ('go_delve_checkpoint', 'go_delve_supplies');
