-- PR #32233: Cork Fizzlepob was invisible for Horde during "Down with the Quilboar".
-- Geolord Grek'og ritual bunnies carried Alliance-only PhaseId 15276, hiding the summoned prisoner.

UPDATE `creature` SET `PhaseId` = 0 WHERE `guid` IN (1051256, 1051265) AND `id` = 155371;

UPDATE `creature_template_addon` SET `visibilityDistanceType` = 4 WHERE `entry` = 167008;
