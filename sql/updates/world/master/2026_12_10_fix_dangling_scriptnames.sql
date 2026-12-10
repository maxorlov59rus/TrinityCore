-- Clear script names that are referenced by 2026_12_09 updates but never registered in code.
-- 45219 (Caretaker Smithers) kept npc_silverpine_caretaker_smithers from #28349 SQL,
-- but that AI class does not exist in the script module.

UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 45219 AND `ScriptName` = 'npc_silverpine_caretaker_smithers';
