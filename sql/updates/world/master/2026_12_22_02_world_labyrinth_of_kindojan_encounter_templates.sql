DELETE FROM `creature_template_difficulty` WHERE `Entry` IN (264183, 264203, 262930, 273713, 272655, 274331, 274554, 275050, 269822, 275274);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (264183, 264203, 262930, 273713, 272655, 274331, 274554, 275050, 269822, 275274);
DELETE FROM `creature_template` WHERE `entry` IN (264183, 264203, 262930, 273713, 272655, 274331, 274554, 275050, 269822, 275274);

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `faction`, `Classification`, `unit_class`, `type`, `ScriptName`, `VerifiedBuild`) VALUES
(264183, 'Jun\'ala', 'The Vile Necromancer', 1890, 1, 2, 7, '', 69497),
(264203, 'Sullied Revenant', '', 1890, 1, 1, 6, '', 69497),
(262930, 'Sha\'Kuro', 'Vile Wraith', 1890, 1, 2, 6, '', 69497),
(273713, 'Drill Driver', 'Relic Raiders', 1890, 1, 1, 7, '', 69497),
(272655, 'The Undead Trollbunal', '', 1890, 1, 1, 6, '', 69497),
(274331, 'Grukk', '', 1890, 1, 1, 7, '', 69497),
(274554, 'Treasure Hunter Taltrois', 'Relic Raiders', 1890, 1, 1, 7, '', 69497),
(275050, 'Shadowhunter Jo\'din', '', 1890, 1, 1, 7, '', 69497),
(269822, 'King of Souls', '', 1890, 1, 2, 6, '', 69497),
(275274, 'Cynthra Buttonsmasher', 'Relic Raiders', 1890, 1, 1, 7, '', 69497);

INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(264183, 0, 131715, 1, 1, 69497);

INSERT INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `VerifiedBuild`) VALUES
(264183, 0, 4898, 11, 1, 1, 1, 1, 69497),
(264183, 208, 4898, 11, 1, 1, 1, 1, 69497),
(264203, 0, 4898, 11, 1, 1, 1, 1, 69497),
(264203, 208, 4898, 11, 1, 1, 1, 1, 69497),
(262930, 0, 4898, 11, 1, 1, 1, 1, 69497),
(262930, 208, 4898, 11, 1, 1, 1, 1, 69497),
(273713, 0, 4898, 11, 1, 1, 1, 1, 69497),
(273713, 208, 4898, 11, 1, 1, 1, 1, 69497),
(272655, 0, 4898, 11, 1, 1, 1, 1, 69497),
(272655, 208, 4898, 11, 1, 1, 1, 1, 69497),
(274331, 0, 4898, 11, 1, 1, 1, 1, 69497),
(274331, 208, 4898, 11, 1, 1, 1, 1, 69497),
(274554, 0, 4898, 11, 1, 1, 1, 1, 69497),
(274554, 208, 4898, 11, 1, 1, 1, 1, 69497),
(275050, 0, 4898, 11, 1, 1, 1, 1, 69497),
(275050, 208, 4898, 11, 1, 1, 1, 1, 69497),
(269822, 0, 4898, 11, 1, 1, 1, 1, 69497),
(269822, 208, 4898, 11, 1, 1, 1, 1, 69497),
(275274, 0, 4898, 11, 1, 1, 1, 1, 69497),
(275274, 208, 4898, 11, 1, 1, 1, 1, 69497);
