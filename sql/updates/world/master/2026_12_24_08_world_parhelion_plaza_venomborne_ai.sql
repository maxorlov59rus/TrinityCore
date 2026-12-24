-- 2026_12_24_08_world_parhelion_plaza_venomborne_ai.sql
-- Replicating Venomborne (270824): switch from SmartAI to C++ script.
--
-- PREREQ: src/server/scripts/QuelThalas/ParhelionPlaza/boss_replicating_venomborne.cpp
--         compiled and registered in quel_thalas_script_loader.cpp
--         (AddSC_boss_replicating_venomborne() next to AddSC_parhelion_plaza_spells()).
--         Apply ONLY after the module recompiles; otherwise 270824 is left without AI.
--
-- History: SQL 2026_12_23_06 gave 270824 AIName='SmartAI' with 2 periodic casts;
--          corrected SQL 07 (source_type=0, event_type=0, target_type=2) added
--          Serpentogenesis 1303330. The C++ script supersedes all SmartAI casting;
--          creature_template_spell rows (1289224, 1303316) are kept — they do not
--          conflict with the C++ AI.

-- PRE-CHECK: expect 0 (script not yet attached)
SELECT COUNT(*) AS must_be_zero
FROM creature_template
WHERE entry = 270824 AND ScriptName = 'boss_replicating_venomborne';

-- PRE-CHECK: SmartAI rows to be replaced (informational)
SELECT id, source_type, event_type, action_type, action_param1
FROM smart_scripts
WHERE source_type = 0 AND entryorguid = 270824;

UPDATE creature_template
SET AIName = '', ScriptName = 'boss_replicating_venomborne'
WHERE entry = 270824;

DELETE FROM smart_scripts
WHERE source_type = 0 AND entryorguid = 270824;

-- POST-CHECK: expect 1
SELECT COUNT(*) AS must_be_one
FROM creature_template
WHERE entry = 270824 AND ScriptName = 'boss_replicating_venomborne'
  AND (AIName = '' OR AIName IS NULL);

-- ROLLBACK
-- UPDATE creature_template SET AIName='SmartAI', ScriptName='' WHERE entry=270824;
-- (SmartAI rows deleted above are not restored; re-apply SQL 2026_12_23_06/07 casts if needed.)
