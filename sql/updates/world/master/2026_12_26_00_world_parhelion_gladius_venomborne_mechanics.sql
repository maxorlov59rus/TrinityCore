-- Parhelion Plaza: Gladius Slaurna / Sacrificial Voidcaller mechanics
-- 1251883 Void Bolt; 1254856 Devouring Nova; 1254457/1254456/1254455 Voidscar Raze family
-- 1303330 Serpentogenesis (Replicating Venomborne)

UPDATE `creature_template` SET `ScriptName` = 'npc_sacrificial_voidcaller'
WHERE `entry` = 252330;

DELETE FROM `creature_template_spell` WHERE `CreatureID` = 252330;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(252330, 0, 1251883, 71586);

-- 207167 is a player Death Knight talent (Blinding Sleet), not a Parhelion trash ability.
DELETE FROM `creature_template_spell`
WHERE `Spell` = 207167 AND `CreatureID` IN (259559, 259561, 259586, 267011, 270592, 270788);

-- Bind Lightspire Spear server-side dummy script.
INSERT IGNORE INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(1221692, 'spell_lightspire_spear');
