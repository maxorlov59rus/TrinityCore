-- Housing DB2 tables (12.1.5 layouts) for the DB2 storages added in DB2Structure/DB2LoadInfo.

CREATE TABLE IF NOT EXISTS `data_tag_x_house_decor_record` (
  `ID` int,
  `DataTagID` int,
  `HouseDecorID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `decor_category` (
  `Name_lang` longtext,
  `ID` int,
  `UiTextureAtlasElementID` int,
  `OrderIndex` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `decor_dye_slot` (
  `ID` int,
  `DyeColorCategoryID` int,
  `HouseDecorID` int,
  `OrderIndex` int,
  `Channel` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `decor_subcategory` (
  `Name_lang` longtext,
  `ID` int,
  `UiTextureAtlasElementID` int,
  `DecorCategoryID` int,
  `OrderIndex` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `decor_x_decor_subcategory` (
  `ID` int,
  `HouseDecorID` int,
  `DecorSubcategoryID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_decor` (
  `Name_lang` longtext,
  `InitialRotationX` float,
  `InitialRotationY` float,
  `InitialRotationZ` float,
  `ID` int,
  `GameObjectID` int,
  `Flags` int,
  `Type` tinyint,
  `ModelType` tinyint,
  `ModelFileDataID` int,
  `ThumbnailFileDataID` int,
  `WeightCost` int,
  `ItemID` int,
  `InitialScale` float,
  `FirstTimeAcquisitionXP` int,
  `OrderIndex` int,
  `Field_12_0_0_63534_015` tinyint,
  `StartingQuantity` int,
  `UiModelSceneID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_decor_material` (
  `ID` int NOT NULL,
  `WMOMaterialReference` int,
  `MaterialTextureIndex` int,
  `HouseThemeID` int,
  `TextureAFileDataID` int,
  `TextureBFileDataID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_decor_theme_set` (
  `ID` int NOT NULL,
  `Name_lang` longtext,
  `Field_12_0_0_63534_001` int,
  `Field_12_0_0_63534_002` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_level_data` (
  `ID` int,
  `Level` int,
  `QuestID` int,
  `Field_12_0_7_67808_003` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_level_reward_info` (
  `Name_lang` longtext,
  `Description_lang` longtext,
  `ID` int,
  `HouseLevelDataID` int,
  `Field_12_0_0_63967_004` int,
  `IconFileDataID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_room` (
  `Name_lang` longtext,
  `ID` int,
  `Field_12_0_0_63967_001` tinyint,
  `Flags` int,
  `Field_12_0_0_63724_002` int,
  `RoomWmoDataID` int,
  `UiTextureAtlasElementID` int,
  `WeightCost` int,
  `ItemID` int,
  `SortPriority` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `house_theme` (
  `Name_lang` longtext,
  `ID` int,
  `Flags` int,
  `ParentThemeID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_cycle` (
  `ID` int,
  `TimeEventID` int,
  `Field_12_0_0_63534_002` int,
  `Field_12_0_0_63534_003` int,
  `HouseXPCap` int,
  `NextCycleID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_cycle_priority` (
  `ID` int,
  `CycleID` int,
  `Priority` int,
  `Field_12_0_0_63534_003` int,
  `InitiativeID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_milestone` (
  `ID` int,
  `MilestoneOrderIndex` int,
  `RequiredContributionAmount` float,
  `Field_12_0_0_63534_003` int,
  `NeighborhoodInitiativeID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_reward` (
  `Money` int,
  `Title_lang` longtext,
  `Description_lang` longtext,
  `ID` int,
  `DecorID` int,
  `DecorQuantity` int,
  `Field_12_0_0_63534_006` int,
  `Favor` int,
  `RewardQuestID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_reward_x_milestone` (
  `ID` int NOT NULL,
  `InitiativeRewardID` int,
  `InitiativeMilestoneID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_task` (
  `TaskName_lang` longtext,
  `Description_lang` longtext,
  `ID` int,
  `CriteriaTreeID` int,
  `QuestID` int,
  `ProgressContributionAmount` int,
  `RepetitionContributionDampeningCurve` int,
  `Supersedes` int,
  `Field_12_0_0_63534_008` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `initiative_x_task` (
  `ID` int NOT NULL,
  `InitiativeTaskID` int,
  `OrderIndex` int,
  `NeighborhoodInitiativeID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `neighborhood_initiative` (
  `Name_lang` longtext,
  `Description_lang` longtext,
  `ID` int,
  `Flags` int,
  `Field_12_0_0_63534_004` int,
  `Field_12_0_0_63534_005` int,
  `Field_12_0_0_63534_006` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `neighborhood_map` (
  `EntryPositionX` float,
  `EntryPositionY` float,
  `EntryPositionZ` float,
  `ID` int,
  `MapID` int,
  `EntryRotation` float,
  `UiTextureKitID` int,
  `Flags` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `neighborhood_name_gen` (
  `ID` int NOT NULL,
  `Prefix_lang` longtext,
  `Middle_lang` longtext,
  `Suffix_lang` longtext,
  `NeighborhoodMapID` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

CREATE TABLE IF NOT EXISTS `neighborhood_plot` (
  `Cost` int,
  `Name` int,
  `Field_12_0_0_63534_004X` float,
  `Field_12_0_0_63534_004Y` float,
  `Field_12_0_0_63534_004Z` float,
  `Field_12_0_0_63534_005X` float,
  `Field_12_0_0_63534_005Y` float,
  `Field_12_0_0_63534_005Z` float,
  `CornerstonePositionX` float,
  `CornerstonePositionY` float,
  `CornerstonePositionZ` float,
  `CornerstoneRotationX` float,
  `CornerstoneRotationY` float,
  `CornerstoneRotationZ` float,
  `TeleportPositionX` float,
  `TeleportPositionY` float,
  `TeleportPositionZ` float,
  `ID` int,
  `NeighborhoodMapID` int,
  `Field_12_0_0_63534_010` int,
  `CornerstoneGameObjectID` int,
  `PlotIndex` int,
  `WorldState` int,
  `PlotGameObjectID` int,
  `Field_12_0_0_65028_014` float,
  `Field_12_0_0_64741_016` int,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`)
);

-- Localized string tables

CREATE TABLE IF NOT EXISTS `decor_category_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `decor_subcategory_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `house_decor_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `house_decor_theme_set_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `house_level_reward_info_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `Description_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `house_room_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `house_theme_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `initiative_reward_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Title_lang` text NULL,
  `Description_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `initiative_task_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `TaskName_lang` text NULL,
  `Description_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `neighborhood_initiative_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Name_lang` text NULL,
  `Description_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);

CREATE TABLE IF NOT EXISTS `neighborhood_name_gen_locale` (
  `ID` int unsigned NOT NULL DEFAULT 0,
  `Prefix_lang` text NULL,
  `Middle_lang` text NULL,
  `Suffix_lang` text NULL,
  `locale` varchar(4) NOT NULL,
  `VerifiedBuild` int NOT NULL DEFAULT 0,
  PRIMARY KEY (`ID`,`locale`)
);
