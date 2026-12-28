-- Кампания 320 «Экскурс в историю Лоа» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- spell_script_names: 4 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (255371,255421,257407,257483);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(255371,'spell_rezan_terrifying_visage'),
(255421,'spell_rezan_devour'),
(257407,'spell_rezan_pursuit'),
(257483,'spell_rezan_pile_of_bones_slow');
