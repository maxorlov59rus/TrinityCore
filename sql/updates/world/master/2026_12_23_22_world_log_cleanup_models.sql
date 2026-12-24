-- Remove creature models based on display ids absent from 12.1.7 CreatureDisplayInfo.db2
DELETE FROM creature_template_model WHERE CreatureDisplayID IN (129668, 129034, 129036);

-- Ensure every referenced display id has a creature_model_info row
INSERT IGNORE INTO creature_model_info (DisplayID, BoundingRadius, CombatReach, DisplayID_Other_Gender, VerifiedBuild)
SELECT DISTINCT CreatureDisplayID, 0, 0, 0, 0
FROM creature_template_model ctm
LEFT JOIN creature_model_info cmi ON cmi.DisplayID = ctm.CreatureDisplayID
WHERE cmi.DisplayID IS NULL;