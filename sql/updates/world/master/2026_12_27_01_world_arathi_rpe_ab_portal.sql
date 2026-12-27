-- Arathi RPE / Hammerfall (map 2927): make the Arathi Basin portal visual usable.
-- Horde Arathi Basin Portal battlemaster NPC (battlemaster_entry -> battleground template 3).
-- Position is just in front of the portal visual where the player stood at logout.

SET @g := (SELECT MAX(`guid`) FROM `creature`);

INSERT INTO `creature` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `VerifiedBuild`) VALUES
(@g + 1, 29673, 2927, -956.6, -3489.7, 54.4, 0.0, 300, 71586);
