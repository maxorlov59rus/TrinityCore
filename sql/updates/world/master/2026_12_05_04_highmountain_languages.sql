-- Highmountain Tauren racial skill line 124 (Racial - Tauren) is not granted by
-- SkillRaceClassInfo for race 28: the only row (ID 71) is limited to race mask 32 (Tauren).
-- As a result spell 79746 (Languages) from SkillLineAbility 124 is never learned.
-- Race mask 134217728 = Highmountain Tauren (bit 27).

INSERT INTO `playercreateinfo_spell_custom` (`racemask`, `classmask`, `Spell`, `Note`) VALUES
(134217728, 0, 79746, 'Highmountain Tauren - Languages')
ON DUPLICATE KEY UPDATE
  `Note` = VALUES(`Note`);
