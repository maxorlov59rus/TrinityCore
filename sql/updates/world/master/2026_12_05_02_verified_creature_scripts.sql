-- This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
--
-- BfA/Shadowlands scripts: attach AI scripts to creature entries that are confirmed
-- to exist in the current client data (12.1.7.71319 Creature DB2).
-- Entries that are absent from 12.1.x are deliberately not touched until they are remapped.

UPDATE `creature_template` SET `ScriptName` = 'npc_aeriel_unit' WHERE `entry` = 144248;
UPDATE `creature_template` SET `ScriptName` = 'npc_otoye' WHERE `entry` = 148372;

-- Entries remapped by name against 12.1.5.70961 and 12.1.7.71319 Creature DB2
UPDATE `creature_template` SET `ScriptName` = 'boss_mythrax'              WHERE `entry` = 187437;
UPDATE `creature_template` SET `ScriptName` = 'boss_opulence'            WHERE `entry` = 147564;
UPDATE `creature_template` SET `ScriptName` = 'npc_amarth'               WHERE `entry` = 168543;
UPDATE `creature_template` SET `ScriptName` = 'boss_lady_inerva_darkvein' WHERE `entry` = 167517;
UPDATE `creature_template` SET `ScriptName` = 'npc_remornia'             WHERE `entry` = 169855;
