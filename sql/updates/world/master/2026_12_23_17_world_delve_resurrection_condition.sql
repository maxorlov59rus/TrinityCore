-- Bountiful Coffer (413590) life gate.
-- ConditionScript is intentionally not used: the coffer uses a GameObjectScript instead.
-- The C++ script checks DelveRes::Manager::CanOpenBountifulCoffer(player) on player use.

DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 4
  AND `SourceGroup` = 3692
  AND `ScriptName` = 'DelveBountifulCofferCondition';

UPDATE `gameobject_template`
SET `ScriptName` = 'go_bountiful_coffer'
WHERE `entry` = 413590;
