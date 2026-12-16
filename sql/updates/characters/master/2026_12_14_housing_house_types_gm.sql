-- Real HouseExteriorWmoData ids (client DB2 12.1.5.70961): 9 Human, 55 Night Elf, 56 Blood Elf
-- (UnlockItemID 0 for these three, so they are available without an item).
INSERT IGNORE INTO `account_housing_house_type` (`bnetAccountId`, `houseExteriorWmoDataId`) VALUES
(1, 9), (1, 55), (1, 56);
