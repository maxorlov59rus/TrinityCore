-- Hold the Line v3 SQL (adapted to branch schema).
-- Controller 990600 insert is intentionally omitted: this branch's creature_template
-- has no modelid1/displayid1 columns expected by the package and C++ does not reference it.

DELETE FROM `smart_scripts` WHERE `entryorguid` = 990600;
UPDATE `gameobject_template` SET `ScriptName` = 'htl_void_pylon' WHERE `entry` = 629064;
