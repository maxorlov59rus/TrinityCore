SET NAMES utf8mb4;

-- Labyrinth of Kindojan: quest credit and quest giver NPC templates

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (268619, 273571, 274915, 274919, 274925, 276206, 276207, 277031);
DELETE FROM `creature_template_difficulty` WHERE `Entry` IN (268619, 273571, 274915, 274919, 274925, 276206, 276207, 277031);
DELETE FROM `creature_template` WHERE `entry` IN (268619, 273571, 274915, 274919, 274925, 276206, 276207, 277031);

INSERT INTO `creature_template` (`entry`, `name`, `subname`, `faction`, `Classification`, `unit_class`, `type`, `ScriptName`, `VerifiedBuild`) VALUES
(268619, '[DNT] Kill Credit: Find all the Loa Figurines', '', 1890, 0, 1, 10, '', 69497),
(273571, 'Киндуру', 'Вестник лоа', 1890, 1, 1, 4, '', 69497),
(274915, 'Valira Sanguinar', '', 1890, 0, 1, 7, '', 69497),
(274919, '[DNT] Credit: Labyrinth Entered', '', 1890, 0, 1, 10, '', 69497),
(274925, '[[DNT] Credit: Path Chosen]', '', 1890, 0, 1, 10, '', 69497),
(276206, '[[DNT] Credit: Soul Jar Scenario Complete]', '', 1890, 0, 1, 10, '', 69497),
(276207, '[[DNT] Credit: Soul Jar Boss Scenario Complete]', '', 1890, 0, 1, 10, '', 69497),
(277031, 'Кул''амара Яростная', 'Племя Сухокожих', 1890, 0, 1, 7, '', 69497);

INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(268619, 0, 52318, 1, 1, 69497),
(273571, 0, 147341, 1, 1, 69497),
(274915, 0, 26365, 1, 1, 69497),
(274919, 0, 328, 1, 1, 69497),
(274925, 0, 328, 1, 1, 69497),
(276206, 0, 328, 1, 1, 69497),
(276207, 0, 328, 1, 1, 69497),
(277031, 0, 131290, 1, 1, 69497);

INSERT INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `VerifiedBuild`) VALUES
(268619, 0, 4898, 11, 1, 1, 1, 1, 69497),
(268619, 208, 4898, 11, 1, 1, 1, 1, 69497),
(273571, 0, 4898, 11, 1, 1, 1, 1, 69497),
(273571, 208, 4898, 11, 1, 1, 1, 1, 69497),
(274915, 0, 4898, 11, 1, 1, 1, 1, 69497),
(274915, 208, 4898, 11, 1, 1, 1, 1, 69497),
(274919, 0, 4898, 11, 1, 1, 1, 1, 69497),
(274919, 208, 4898, 11, 1, 1, 1, 1, 69497),
(274925, 0, 4898, 11, 1, 1, 1, 1, 69497),
(274925, 208, 4898, 11, 1, 1, 1, 1, 69497),
(276206, 0, 4898, 11, 1, 1, 1, 1, 69497),
(276206, 208, 4898, 11, 1, 1, 1, 1, 69497),
(276207, 0, 4898, 11, 1, 1, 1, 1, 69497),
(276207, 208, 4898, 11, 1, 1, 1, 1, 69497),
(277031, 0, 4898, 11, 1, 1, 1, 1, 69497),
(277031, 208, 4898, 11, 1, 1, 1, 1, 69497);

