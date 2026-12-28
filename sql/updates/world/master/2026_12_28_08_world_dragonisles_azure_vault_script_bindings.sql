-- Azure Vault: script bindings for bosses, adds and objects
SET NAMES utf8mb4;

-- Boss scripts
UPDATE `creature_template` SET `ScriptName` = 'boss_azureblade' WHERE `entry` = 186739;
UPDATE `creature_template` SET `ScriptName` = 'boss_umbrelskul' WHERE `entry` = 186738;
UPDATE `creature_template` SET `ScriptName` = 'boss_telash_greywing' WHERE `entry` IN (186737, 199614);

-- Adds
UPDATE `creature_template` SET `ScriptName` = 'npc_azure_vault_add' WHERE `entry` IN (
    186740, 186741, 196115, 189555, 191313, 196102, 187160, 196116,
    187139, 196117, 187240, 187246, 187155, 191739, 187159, 188100,
    187242, 187154, 190510, 196205
);

-- Objects
UPDATE `gameobject_template` SET `ScriptName` = 'go_azure_vault_object' WHERE `entry` IN (
    377951, 377952, 380536, 380537, 246779,
    385528, 385529, 385530, 385531, 385532,
    194602, 194712, 194713, 194714, 194715,
    195432, 195434, 198422
);
