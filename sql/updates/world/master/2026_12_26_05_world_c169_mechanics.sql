-- Кампания 169 «Берега Пробуждения» — механики существ (world DB)
-- Секции: creature_template_spell, smart_scripts, creature_template (AIName/ScriptName), spell_script_names
-- Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;
-- creature_template: AIName / ScriptName
UPDATE `creature_template` SET `ScriptName`='npc_caretaker_azkra190155' WHERE `entry`=190155;

-- spell_script_names: 1 строк
DELETE FROM `spell_script_names` WHERE `spell_id` IN (306111);
INSERT IGNORE INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(306111,'spell_wrathion_incineration_targets');
