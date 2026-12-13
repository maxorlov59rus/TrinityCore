-- Helmi Cooper (255126, Dye Crafter): options 1 and 2 had no ActionMenuID, so selecting them did nothing.
DELETE FROM `npc_text` WHERE `ID` IN (50000101, 50000102);
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(50000101, 1, 9500001, 70961),
(50000102, 1, 9500002, 0);

DELETE FROM `gossip_menu` WHERE `MenuID` IN (50001, 50002);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(50001, 50000101, 70961),
(50002, 50000102, 0);

UPDATE `gossip_menu_option` SET `ActionMenuID` = 50001 WHERE `MenuID` = 41379 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `ActionMenuID` = 50002 WHERE `MenuID` = 41379 AND `OptionID` = 2;
