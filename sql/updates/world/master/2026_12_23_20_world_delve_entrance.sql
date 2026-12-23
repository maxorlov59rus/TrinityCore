SET NAMES utf8mb4;

UPDATE `gameobject_template`
SET `ScriptName` = 'delve_entrance_door'
WHERE `entry` IN (404550, 408111, 408132);
