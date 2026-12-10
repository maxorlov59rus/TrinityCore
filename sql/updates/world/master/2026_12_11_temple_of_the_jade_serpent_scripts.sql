-- Temple of the Jade Serpent (map 960): the instance script and the two ported boss AIs were never bound in the database.
-- instance_temple_of_the_jade_serpent, boss_wise_mari and boss_liu_flameheart are registered in the C++ loader.

UPDATE `instance_template` SET `script` = 'instance_temple_of_the_jade_serpent' WHERE `map` = 960;

UPDATE `creature_template` SET `ScriptName` = 'boss_wise_mari' WHERE `entry` = 56448;
UPDATE `creature_template` SET `ScriptName` = 'boss_liu_flameheart' WHERE `entry` = 56732;
