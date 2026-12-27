-- Кампания 160 «Наверстываем!» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `ScriptName`='npc_highlord_darion_mograine_165918' WHERE `entry`=165918;
UPDATE `creature_template` SET `ScriptName`='npc_lady_jaina_proudmoore_166980' WHERE `entry`=166980;

-- spell_script_names: 15 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (361815,361989,362055,362405,362543,362771,362862,364247,365120,365293,365816,365958,366848,367769,368913);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(361815,'spell_anduin_wrynn_hopebreaker'),
(361989,'spell_anduin_wrynn_blasphemy'),
(362055,'spell_anduin_wrynn_lost_soul'),
(362405,'spell_anduin_wrynn_kingsmourne_hungers'),
(362543,'spell_remnant_of_a_fallen_king_remorseless_winter_periodic'),
(362771,'spell_remnant_of_a_fallen_king_soul_reaper'),
(362862,'spell_remnant_of_a_fallen_king_army_of_the_dead'),
(364247,'spell_anduin_wrynn_dark_zeal'),
(365120,'spell_anduin_wrynn_grim_reflections'),
(365293,'spell_anduin_wrynn_befouled_barrier_absorb'),
(365816,'spell_anduin_wrynn_fragment_of_hope'),
(365958,'spell_anduin_wrynn_hopelessness'),
(366848,'spell_anduin_wrynn_energize_willpower_lfr'),
(367769,'spell_anduin_wrynn_severed_soul'),
(368913,'spell_anduin_wrynn_force_of_will');
