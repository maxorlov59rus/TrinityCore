-- Кампания 111 «Владыка Ревендрета» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- spell_script_names: 2 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (326707,329181);
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(326707,'spell_cleansing_pain'),
(329181,'spell_wracking_pain');
