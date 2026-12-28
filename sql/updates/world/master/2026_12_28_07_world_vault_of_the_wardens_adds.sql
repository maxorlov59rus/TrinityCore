-- Vault of the Wardens: add scripts and interaction objects
SET NAMES utf8mb4;

UPDATE creature_template SET ScriptName='npc_vault_prison_add' WHERE entry IN (99675,99676,99655,99657,99651,99678,99644,99645,99704);
UPDATE creature_template SET ScriptName='npc_living_ember_vow' WHERE entry IN (99233,99233);
UPDATE creature_template SET ScriptName='npc_avatar_of_shadow_vow' WHERE entry IN (104293,109077);
UPDATE creature_template SET ScriptName='npc_avatar_of_vengeance_vow' WHERE entry=100351;
UPDATE creature_template SET ScriptName='npc_glazer_lens_vow' WHERE entry=98118;
UPDATE gameobject_template SET ScriptName='go_elune_light_vow' WHERE entry=243907;
