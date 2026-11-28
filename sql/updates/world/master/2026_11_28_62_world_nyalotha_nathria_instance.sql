-- VERIFY: регистрация инстансов и spell-скриптов портированных рейдов Ny'alotha и Castle Nathria.
-- Источник: Garona0125/Shadowlands-source-9.1; схема приведена к master (TDB 1210.26091).
-- Метка VerifiedBuild = 69497 используется как идентификатор источника порта.

-- Регистрация InstanceMapScript для карт 2217 и 2296.
DELETE FROM `instance_template` WHERE `map` IN (2217, 2296);
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(2217, 0, 'instance_nyalotha'),
(2296, 0, 'instance_castle_nathria');

-- SpellScript, которые регистрируются через RegisterSpellScript() и требуют записей в БД.
-- Остальные скрипты registered через RegisterSpellAndAuraScriptPair() и БД не требуют.
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN
((343995, 'spell_blood_shroud'), (334939, 'spell_vicious_lunge_damage'),
 (326707, 'spell_cleansing_pain'), (329181, 'spell_wracking_pain'),
 (340499, 'spell_smoldering_plumage'), (306111, 'spell_wrathion_incineration_targets'),
 (306949, 'spell_wrathion_burning_cataclysm_teleport'), (313973, 'spell_wrathion_searing_breath_targets'),
 (313253, 'spell_wrathion_creeping_madness_targets'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(343995, 'spell_blood_shroud'),
(334939, 'spell_vicious_lunge_damage'),
(326707, 'spell_cleansing_pain'),
(329181, 'spell_wracking_pain'),
(340499, 'spell_smoldering_plumage'),
(306111, 'spell_wrathion_incineration_targets'),
(306949, 'spell_wrathion_burning_cataclysm_teleport'),
(313973, 'spell_wrathion_searing_breath_targets'),
(313253, 'spell_wrathion_creeping_madness_targets');

-- VERIFY: SELECT map, parent, script FROM instance_template WHERE map IN (2217, 2296);
-- VERIFY: SELECT spell_id, ScriptName FROM spell_script_names WHERE spell_id IN
-- (343995, 334939, 326707, 329181, 340499, 306111, 306949, 313973, 313253);