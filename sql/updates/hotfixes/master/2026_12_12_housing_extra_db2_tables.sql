-- Housing extras: DyeColor*, ExteriorComponent*, House, Room* DB2 tables (12.1.5 layouts).
-- Recreated with the server's own layout; replaces the RoleplayCore variants for these 16 tables.

DROP TABLE IF EXISTS `dye_color`;
CREATE TABLE `dye_color` (
  `Name` longtext,
  `ID` int,
  `DyeColorCategoryID` int,
  `GradientTextureIndex` int,
  `ItemID` int,
  `SwatchColorStart` int,
  `SwatchColorEnd` int,
  `SortOrder` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `dye_color_category`;
CREATE TABLE `dye_color_category` (
  `Name` longtext,
  `ID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component`;
CREATE TABLE `exterior_component` (
  `Name` longtext,
  `EntryOffsetX` float,
  `EntryOffsetY` float,
  `EntryOffsetZ` float,
  `ID` int,
  `Size` tinyint,
  `HouseExteriorWmoDataID` int,
  `ParentComponentID` int,
  `ModelFileDataID` int,
  `Flags` int,
  `Field_12_0_0_63534_007` tinyint,
  `Type` tinyint,
  `Field_12_0_0_63534_009` int,
  `GameObjectID` int,
  `Field_11_2_7_64044_011` int,
  `ItemID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component_exit_point`;
CREATE TABLE `exterior_component_exit_point` (
  `OffsetPosX` float,
  `OffsetPosY` float,
  `OffsetPosZ` float,
  `OffsetRotX` float,
  `OffsetRotY` float,
  `OffsetRotZ` float,
  `ID` int,
  `ExteriorComponentID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component_group`;
CREATE TABLE `exterior_component_group` (
  `Field_11_2_7_64044_000X` float,
  `Field_11_2_7_64044_000Y` float,
  `Field_11_2_7_64044_000Z` float,
  `ID` int,
  `HouseExteriorWmoDataID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component_group_x_hook`;
CREATE TABLE `exterior_component_group_x_hook` (
  `ID` int,
  `ExteriorComponentGroupID` int,
  `ExteriorComponentHookID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component_hook`;
CREATE TABLE `exterior_component_hook` (
  `OffsetPosX` float,
  `OffsetPosY` float,
  `OffsetPosZ` float,
  `OffsetRotX` float,
  `OffsetRotY` float,
  `OffsetRotZ` float,
  `ID` int,
  `ComponentType` int,
  `ExteriorComponentID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component_type`;
CREATE TABLE `exterior_component_type` (
  `Name` longtext,
  `ID` int,
  `ParentComponentType` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `exterior_component_x_group`;
CREATE TABLE `exterior_component_x_group` (
  `ID` int,
  `ExteriorComponentGroupID` int,
  `ExteriorComponentID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `house`;
CREATE TABLE `house` (
  `ID` int NOT NULL,
  `Name` longtext,
  `Field_12_0_0_63534_001` int,
  `Field_12_0_0_63534_002` int,
  `Field_12_0_0_63534_003` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `room_component`;
CREATE TABLE `room_component` (
  `OffsetPosX` float,
  `OffsetPosY` float,
  `OffsetPosZ` float,
  `OffsetRotX` float,
  `OffsetRotY` float,
  `OffsetRotZ` float,
  `ID` int,
  `RoomWmoDataID` int,
  `ModelFileDataID` int,
  `Type` tinyint,
  `MeshStyleFilterID` int,
  `ConnectionType` tinyint,
  `Flags` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `room_component_option`;
CREATE TABLE `room_component_option` (
  `ID` int,
  `Type` tinyint,
  `Field_12_0_0_63534_002` tinyint,
  `ModelFileDataID` int,
  `SubType` int,
  `MeshStyleFilterID` int,
  `Theme` int,
  `Flags` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `room_component_option_texture`;
CREATE TABLE `room_component_option_texture` (
  `ID` int NOT NULL,
  `Field_12_0_0_63534_000` int,
  `Field_12_0_0_63534_001` int,
  `Field_12_0_0_63534_002` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `room_component_texture`;
CREATE TABLE `room_component_texture` (
  `Name` longtext,
  `ID` int,
  `Flags` int,
  `RoomComponentType` int,
  `TextureFileDataID` int,
  `Field_11_2_7_64438_005` int,
  `HouseThemeID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `room_grid_line`;
CREATE TABLE `room_grid_line` (
  `Field_12_0_0_63534_000X` float,
  `Field_12_0_0_63534_000Y` float,
  `Field_12_0_0_63534_000Z` float,
  `ID` int,
  `Field_12_0_0_63534_002` float,
  `Field_12_0_0_63534_003` float,
  `Field_12_0_0_63534_004` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

DROP TABLE IF EXISTS `room_wmo_data`;
CREATE TABLE `room_wmo_data` (
  `ID` int NOT NULL,
  `BoundingBox1X` float,
  `BoundingBox1Y` float,
  `BoundingBox1Z` float,
  `BoundingBox2X` float,
  `BoundingBox2Y` float,
  `BoundingBox2Z` float,
  `Height` float,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);