SET NAMES utf8mb4;

CREATE TABLE IF NOT EXISTS `chat_profanity` (
  `ID` BIGINT NULL,
  `Language` LONGTEXT NULL,
  `Text` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `chat_profanity_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `chr_customization_material` (
  `ChrModelTextureTargetID` BIGINT NULL,
  `ID` BIGINT NULL,
  `MaterialResourcesID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `chr_race_racial_ability` (
  `ChrRacesID` BIGINT NULL,
  `Description` LONGTEXT NULL,
  `DescriptionShort` LONGTEXT NULL,
  `Icon` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `Order` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `chr_race_racial_ability_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `crafting_data` (
  `CraftedItemID` BIGINT NULL,
  `CraftedTreasureID` BIGINT NULL,
  `CraftingDifficulty` LONGTEXT NULL,
  `CraftingDifficultyID` BIGINT NULL,
  `CraftSkillBonusPercent` LONGTEXT NULL,
  `Field_10_0_0_44649_005` BIGINT NULL,
  `Field_10_0_0_44649_009` BIGINT NULL,
  `Field_10_0_0_45141_011` BIGINT NULL,
  `Field_10_2_5_52432_014` BIGINT NULL,
  `FirstCraftFlagQuestID` BIGINT NULL,
  `FirstCraftTreasureID` BIGINT NULL,
  `ID` BIGINT NULL,
  `InspirationSkillBonusPercent` LONGTEXT NULL,
  `ItemBonusTreeID` BIGINT NULL,
  `ReCraftSkillBonusPercent` LONGTEXT NULL,
  `Type` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `crafting_data_item_quality` (
  `CraftingDataID` BIGINT NULL,
  `ID` BIGINT NULL,
  `ItemID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `crafting_difficulty` (
  `ConcentrationDifficultyCurveID` BIGINT NULL,
  `ConcentrationSkillCurveID` BIGINT NULL,
  `CraftSkillBonusPercent` LONGTEXT NULL,
  `Field_10_0_0_44649_004` BIGINT NULL,
  `ID` BIGINT NULL,
  `InspirationSkillBonusPercent` LONGTEXT NULL,
  `MaxRandomSkillBonusPercent` LONGTEXT NULL,
  `ReCraftSkillBonusPercent` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `crafting_difficulty_quality` (
  `CraftingDifficultyID` BIGINT NULL,
  `CraftingQualityID` BIGINT NULL,
  `Field_10_0_0_44895_004` BIGINT NULL,
  `ID` BIGINT NULL,
  `Order` BIGINT NULL,
  `QualityPercentage` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `crafting_reagent_quality` (
  `CurrencyTypesID` BIGINT NULL,
  `Field_12_0_0_64124_006` BIGINT NULL,
  `ID` BIGINT NULL,
  `ItemID` BIGINT NULL,
  `MaxDifficultyAdjustment` LONGTEXT NULL,
  `ModifiedCraftingCategoryID` BIGINT NULL,
  `OrderIndex` LONGTEXT NULL,
  `ReagentEffectPct` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `creature_display_info_option` (
  `ChrCustomizationChoiceID` BIGINT NULL,
  `ChrCustomizationOptionID` BIGINT NULL,
  `CreatureDisplayInfoExtraID` BIGINT NULL,
  `ID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `drive_capability` (
  `BackwardAcceleration` LONGTEXT NULL,
  `BackwardMaxSpeed` LONGTEXT NULL,
  `Field_10` BIGINT NULL,
  `Field_11` BIGINT NULL,
  `Field_12` BIGINT NULL,
  `Field_13` BIGINT NULL,
  `Field_14` BIGINT NULL,
  `Field_15` BIGINT NULL,
  `Field_16` BIGINT NULL,
  `Field_5` BIGINT NULL,
  `Field_6` BIGINT NULL,
  `Field_7` BIGINT NULL,
  `Field_8` BIGINT NULL,
  `Field_9` BIGINT NULL,
  `ForwardAcceleration` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `IdleFriction` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `drive_capability_tier` (
  `Acceleration` LONGTEXT NULL,
  `DriveCapabilityID` BIGINT NULL,
  `ID` BIGINT NULL,
  `MaxSpeed` LONGTEXT NULL,
  `OrderIndex` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `game_tips` (
  `ContentTuningID` BIGINT NULL,
  `ID` BIGINT NULL,
  `MaxLevel` LONGTEXT NULL,
  `MinLevel` LONGTEXT NULL,
  `SortIndex` LONGTEXT NULL,
  `Text` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `game_tips_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `global_strings` (
  `BaseTag` LONGTEXT NULL,
  `Flags` BIGINT NULL,
  `ID` BIGINT NULL,
  `TagText` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `global_strings_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `guild_tabard_background` (
  `Color` LONGTEXT NULL,
  `Component` LONGTEXT NULL,
  `FileDataID` BIGINT NULL,
  `ID` BIGINT NULL,
  `Tier` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `guild_tabard_border` (
  `BorderID` BIGINT NULL,
  `Color` LONGTEXT NULL,
  `Component` LONGTEXT NULL,
  `FileDataID` BIGINT NULL,
  `ID` BIGINT NULL,
  `Tier` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `guild_tabard_emblem` (
  `Color` LONGTEXT NULL,
  `Component` LONGTEXT NULL,
  `EmblemID` BIGINT NULL,
  `FileDataID` BIGINT NULL,
  `ID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `item_display_info` (
  `AttachmentGeosetGroup1` LONGTEXT NULL,
  `AttachmentGeosetGroup2` LONGTEXT NULL,
  `AttachmentGeosetGroup3` LONGTEXT NULL,
  `AttachmentGeosetGroup4` LONGTEXT NULL,
  `AttachmentGeosetGroup5` LONGTEXT NULL,
  `AttachmentGeosetGroup6` LONGTEXT NULL,
  `Flags` BIGINT NULL,
  `GeosetGroup1` LONGTEXT NULL,
  `GeosetGroup2` LONGTEXT NULL,
  `GeosetGroup3` LONGTEXT NULL,
  `GeosetGroup4` LONGTEXT NULL,
  `GeosetGroup5` LONGTEXT NULL,
  `GeosetGroup6` LONGTEXT NULL,
  `GeosetGroupOverride` LONGTEXT NULL,
  `HelmetGeosetVis1` LONGTEXT NULL,
  `HelmetGeosetVis2` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `ItemRangedDisplayInfoID` BIGINT NULL,
  `ItemVisual` LONGTEXT NULL,
  `ModelMaterialResourcesID1` LONGTEXT NULL,
  `ModelMaterialResourcesID2` LONGTEXT NULL,
  `ModelResourcesID1` LONGTEXT NULL,
  `ModelResourcesID2` LONGTEXT NULL,
  `ModelType1` LONGTEXT NULL,
  `ModelType2` LONGTEXT NULL,
  `OverrideSwooshSoundKitID` BIGINT NULL,
  `ParticleColorID` BIGINT NULL,
  `SheathedSpellVisualKitID` BIGINT NULL,
  `SheatheTransformMatrixID` BIGINT NULL,
  `StateSpellVisualKitID` BIGINT NULL,
  `UnsheathedSpellVisualKitID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `light_params` (
  `CloudTypeID` BIGINT NULL,
  `Field_12_0_1_65617_016` BIGINT NULL,
  `Field_12_0_1_65617_017` BIGINT NULL,
  `Field_12_0_1_65617_018` BIGINT NULL,
  `Field_12_0_1_65617_019` BIGINT NULL,
  `Field_12_0_1_65617_020` BIGINT NULL,
  `Field_12_0_1_65617_021` BIGINT NULL,
  `Field_12_0_1_65617_022` BIGINT NULL,
  `Field_12_0_1_65617_023` BIGINT NULL,
  `Field_12_0_1_65617_024` BIGINT NULL,
  `Field_12_0_1_65617_025` BIGINT NULL,
  `Field_12_0_1_65617_026` BIGINT NULL,
  `Field_12_0_1_65617_027` BIGINT NULL,
  `Field_12_0_1_65617_028` BIGINT NULL,
  `Field_12_0_1_65617_029` BIGINT NULL,
  `Field_12_0_1_65617_030` BIGINT NULL,
  `Field_12_0_1_65617_031` BIGINT NULL,
  `Field_1_60_1_69876_032` BIGINT NULL,
  `Field_1_60_1_69876_033` BIGINT NULL,
  `Field_1_60_1_69876_034` BIGINT NULL,
  `Field_1_60_1_69876_035` BIGINT NULL,
  `Field_1_60_1_69876_036` BIGINT NULL,
  `Field_1_60_1_69876_037` BIGINT NULL,
  `Field_1_60_1_69876_038` BIGINT NULL,
  `Flags` BIGINT NULL,
  `Glow` LONGTEXT NULL,
  `HighlightSky` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `LightSkyboxID` BIGINT NULL,
  `OceanDeepAlpha` LONGTEXT NULL,
  `OceanShallowAlpha` LONGTEXT NULL,
  `OverrideCelestialSphere1` LONGTEXT NULL,
  `OverrideCelestialSphere2` LONGTEXT NULL,
  `OverrideCelestialSphere3` LONGTEXT NULL,
  `OverrideSunPosition1` LONGTEXT NULL,
  `OverrideSunPosition2` LONGTEXT NULL,
  `OverrideSunPosition3` LONGTEXT NULL,
  `SsaoSettingsID` BIGINT NULL,
  `SunAttenuationEnd` LONGTEXT NULL,
  `SunAttenuationStart` LONGTEXT NULL,
  `SunAzimuth` LONGTEXT NULL,
  `SunPolar` LONGTEXT NULL,
  `VerifiedBuild` INT NULL,
  `WaterDeepAlpha` LONGTEXT NULL,
  `WaterShallowAlpha` LONGTEXT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `light_skybox` (
  `CelestialSkyboxFileDataID` BIGINT NULL,
  `Flags` BIGINT NULL,
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `SkyboxFileDataID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `mcr_slot_x_mcr_category` (
  `ID` BIGINT NULL,
  `ModifiedCraftingCategoryID` BIGINT NULL,
  `ModifiedCraftingReagentSlotID` BIGINT NULL,
  `Order` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `model_file_data` (
  `Flags` BIGINT NULL,
  `Geobox1` LONGTEXT NULL,
  `Geobox2` LONGTEXT NULL,
  `Geobox3` LONGTEXT NULL,
  `Geobox4` LONGTEXT NULL,
  `Geobox5` LONGTEXT NULL,
  `Geobox6` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `LogCount` LONGTEXT NULL,
  `ModelResourcesID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_category` (
  `Description` LONGTEXT NULL,
  `DisplayName` LONGTEXT NULL,
  `Field_10_0_0_44649_004` BIGINT NULL,
  `Field_9_0_1_33978_001` BIGINT NULL,
  `ID` BIGINT NULL,
  `MatQualityWeight` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_category_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_reagent_item` (
  `Description` LONGTEXT NULL,
  `Field_9_1_0_38511_004` BIGINT NULL,
  `Flags` BIGINT NULL,
  `ID` BIGINT NULL,
  `ItemBonusTreeID` BIGINT NULL,
  `ItemContextOffset` LONGTEXT NULL,
  `ModifiedCraftingCategoryID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_reagent_item_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_reagent_slot` (
  `Field_11_2_0_61476_006` BIGINT NULL,
  `Field_12_0_0_63534_007` BIGINT NULL,
  `Flags` BIGINT NULL,
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `PlayerConditionID` BIGINT NULL,
  `ReagentSource` LONGTEXT NULL,
  `ReagentType` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_reagent_slot_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `modified_crafting_spell_slot` (
  `Field_9_0_1_35679_003` BIGINT NULL,
  `ID` BIGINT NULL,
  `ModifiedCraftingReagentSlotID` BIGINT NULL,
  `ReagentCount` LONGTEXT NULL,
  `ReagentReCraftCount` LONGTEXT NULL,
  `Slot` BIGINT NULL,
  `SpellID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `npc_model_item_slot_display_info` (
  `DisplayID` BIGINT NULL,
  `ExtendedDisplayID` BIGINT NULL,
  `ID` BIGINT NULL,
  `Slot` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `npc_sounds` (
  `ack` LONGTEXT NULL,
  `goodbye` LONGTEXT NULL,
  `hello` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `pissed` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_condition` (
  `Field_002` BIGINT NULL,
  `ID` BIGINT NULL,
  `PerksActivityID` BIGINT NULL,
  `PlayerConditionID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_tag` (
  `ID` BIGINT NULL,
  `TagName` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_tag_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_threshold` (
  `CurrencyAmount` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `PerksActivityCount` LONGTEXT NULL,
  `ThresholdGroupID` BIGINT NULL,
  `Unknown` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_threshold_group` (
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `Unknown` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_threshold_group_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_x_holidays` (
  `HolidayID` BIGINT NULL,
  `ID` BIGINT NULL,
  `PerksActivityID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_x_interval` (
  `ID` BIGINT NULL,
  `IntervalID` BIGINT NULL,
  `PerksActivityID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_activity_x_tag` (
  `ID` BIGINT NULL,
  `PerksActivityID` BIGINT NULL,
  `PerksActivityTagID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_ui_theme` (
  `Field_002` BIGINT NULL,
  `ID` BIGINT NULL,
  `UiTextureKitID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_category` (
  `DefaultUIModelSceneID` BIGINT NULL,
  `DisplayName` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `PerksVendorType` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_category_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_item` (
  `Cost` LONGTEXT NULL,
  `CreatureDisplayInfoID` BIGINT NULL,
  `Field_10_0_5_47118_002` BIGINT NULL,
  `Field_10_0_5_47118_004` BIGINT NULL,
  `ID` BIGINT NULL,
  `ItemID` BIGINT NULL,
  `PerksVendorCategoryID` BIGINT NULL,
  `UiGroupInfo` LONGTEXT NULL,
  `UiModelSceneID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_item_ui_group` (
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `Priority` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_item_ui_group_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_item_ui_info` (
  `CreatureDisplayInfoID` BIGINT NULL,
  `Field_10_0_5_47118_001` BIGINT NULL,
  `Field_10_2_5_52206_003` BIGINT NULL,
  `ID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `perks_vendor_item_x_interval` (
  `ID` BIGINT NULL,
  `PerksActivityThresholdID` BIGINT NULL,
  `PerksVendorItemID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `pvp_bracket_types` (
  `BracketID` BIGINT NULL,
  `ID` BIGINT NULL,
  `VerifiedBuild` INT NULL,
  `WeeklyQuestID_0` LONGTEXT NULL,
  `WeeklyQuestID_1` LONGTEXT NULL,
  `WeeklyQuestID_2` LONGTEXT NULL,
  `WeeklyQuestID_3` LONGTEXT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `quest_p_o_i_point` (
  `ID` BIGINT NULL,
  `QuestPOIBlobID` BIGINT NULL,
  `VerifiedBuild` INT NULL,
  `X` LONGTEXT NULL,
  `Y` LONGTEXT NULL,
  `Z` LONGTEXT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_branch` (
  `BigTextureFileID` BIGINT NULL,
  `CurrencyID` BIGINT NULL,
  `ID` BIGINT NULL,
  `ItemID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `ResearchFieldID` BIGINT NULL,
  `TextureFileID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_branch_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_field` (
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `Slot` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_field_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_project` (
  `Description` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `NumSockets` LONGTEXT NULL,
  `Rarity` LONGTEXT NULL,
  `RequiredWeight` LONGTEXT NULL,
  `ResearchBranchID` BIGINT NULL,
  `SpellID` BIGINT NULL,
  `TextureFileID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_project_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_site` (
  `AreaPOIIconEnum` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `MapID` BIGINT NULL,
  `Name` LONGTEXT NULL,
  `QuestPOIBlobID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `research_site_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `screen_effect` (
  `DisplayName` LONGTEXT NULL,
  `Effect` BIGINT NULL,
  `EffectMask` BIGINT NULL,
  `FullScreenEffectID` BIGINT NULL,
  `ID` BIGINT NULL,
  `LightFlags` BIGINT NULL,
  `LightParamsFadeIn` BIGINT NULL,
  `LightParamsFadeOut` BIGINT NULL,
  `LightParamsID` BIGINT NULL,
  `Param1` LONGTEXT NULL,
  `Param2` LONGTEXT NULL,
  `Param3` LONGTEXT NULL,
  `Param4` LONGTEXT NULL,
  `SoundAmbienceID` BIGINT NULL,
  `TimeOfDayOverride` BIGINT NULL,
  `VerifiedBuild` INT NULL,
  `ZoneMusicID` BIGINT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `sound_ambience` (
  `AmbienceID1` LONGTEXT NULL,
  `AmbienceID2` LONGTEXT NULL,
  `AmbienceStartID1` LONGTEXT NULL,
  `AmbienceStartID2` LONGTEXT NULL,
  `AmbienceStopID1` LONGTEXT NULL,
  `AmbienceStopID2` LONGTEXT NULL,
  `Flags` BIGINT NULL,
  `FlavorSoundFilterID` BIGINT NULL,
  `ID` BIGINT NULL,
  `SoundFilterID` BIGINT NULL,
  `SoundKitID1` LONGTEXT NULL,
  `SoundKitID2` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `sound_kit_advanced` (
  `ChanceToPlay` LONGTEXT NULL,
  `DelayMax` LONGTEXT NULL,
  `DelayMin` LONGTEXT NULL,
  `DuckToAmbience` LONGTEXT NULL,
  `DuckToCinematicMusic` LONGTEXT NULL,
  `DuckToCinematicSFX` LONGTEXT NULL,
  `DuckToDialog` LONGTEXT NULL,
  `DuckToMusic` LONGTEXT NULL,
  `DuckToSFX` LONGTEXT NULL,
  `DuckToSuppressors` LONGTEXT NULL,
  `Field_11_2_0_61476_021` BIGINT NULL,
  `Field_8_2_0_30080_045` BIGINT NULL,
  `Field_8_2_0_30080_046` BIGINT NULL,
  `Field_8_2_0_30080_047` BIGINT NULL,
  `Field_8_2_0_30080_048` BIGINT NULL,
  `Field_8_2_0_30080_049` BIGINT NULL,
  `Field_8_2_0_30080_050` BIGINT NULL,
  `Field_8_2_0_30080_051` BIGINT NULL,
  `Field_8_2_0_30080_052` BIGINT NULL,
  `Field_8_2_0_30080_053` BIGINT NULL,
  `Field_8_2_0_30080_054` BIGINT NULL,
  `Field_9_1_0_38312_055` BIGINT NULL,
  `Field_9_1_0_38312_056` BIGINT NULL,
  `ID` BIGINT NULL,
  `InnerRadius2D` LONGTEXT NULL,
  `InnerRadiusOfInfluence` LONGTEXT NULL,
  `InsideAngle` LONGTEXT NULL,
  `MaxInstancesBehavior` LONGTEXT NULL,
  `MaxRandomPosOffset` LONGTEXT NULL,
  `MinRandomPosOffset` LONGTEXT NULL,
  `MsOffset` LONGTEXT NULL,
  `OuterRadius2D` LONGTEXT NULL,
  `OuterRadiusOfInfluence` LONGTEXT NULL,
  `OutsideAngle` LONGTEXT NULL,
  `OutsideVolume` LONGTEXT NULL,
  `RandomOffsetRange` LONGTEXT NULL,
  `RolloffParam0` LONGTEXT NULL,
  `RolloffType` LONGTEXT NULL,
  `SoundKitID` BIGINT NULL,
  `TimeA` LONGTEXT NULL,
  `TimeB` LONGTEXT NULL,
  `TimeC` LONGTEXT NULL,
  `TimeCooldownMax` LONGTEXT NULL,
  `TimeCooldownMin` LONGTEXT NULL,
  `TimeD` LONGTEXT NULL,
  `TimeIntervalMax` LONGTEXT NULL,
  `TimeIntervalMin` LONGTEXT NULL,
  `TimeToDuck` LONGTEXT NULL,
  `TimeToUnduck` LONGTEXT NULL,
  `Usage` LONGTEXT NULL,
  `VerifiedBuild` INT NULL,
  `VolumeControlType` LONGTEXT NULL,
  `VolumeFadeInCurveID` BIGINT NULL,
  `VolumeFadeInTimeMax` LONGTEXT NULL,
  `VolumeFadeInTimeMin` LONGTEXT NULL,
  `VolumeFadeOutCurveID` BIGINT NULL,
  `VolumeFadeOutTimeMax` LONGTEXT NULL,
  `VolumeFadeOutTimeMin` LONGTEXT NULL,
  `VolumeSliderCategory` LONGTEXT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `sound_kit_entry` (
  `FileDataID` BIGINT NULL,
  `Frequency` BIGINT NULL,
  `ID` BIGINT NULL,
  `PlayerConditionID` BIGINT NULL,
  `SoundKitID` BIGINT NULL,
  `VerifiedBuild` INT NULL,
  `Volume` BIGINT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `specialization_spells_display` (
  `ID` BIGINT NULL,
  `SpecializationID` BIGINT NULL,
  `SpecllID1` LONGTEXT NULL,
  `SpecllID2` LONGTEXT NULL,
  `SpecllID3` LONGTEXT NULL,
  `SpecllID4` LONGTEXT NULL,
  `SpecllID5` LONGTEXT NULL,
  `SpecllID6` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `spell` (
  `AuraDescription` LONGTEXT NULL,
  `Description` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `NameSubtext` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `spell_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `texture_file_data` (
  `ID` BIGINT NULL,
  `TextureID` BIGINT NULL,
  `UsageType` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `ui_chromie_time_expansion_info` (
  `AllianceOverrideDesc` LONGTEXT NULL,
  `CompletedPlayerConditionID` BIGINT NULL,
  `ContentTuningID` BIGINT NULL,
  `Description` LONGTEXT NULL,
  `ExpansionMask` BIGINT NULL,
  `HordeOverrideDesc` LONGTEXT NULL,
  `ID` BIGINT NULL,
  `MapAtlasElement` LONGTEXT NULL,
  `Name` LONGTEXT NULL,
  `PreviewAtlasElement` LONGTEXT NULL,
  `RecommendPlayerConditionID` BIGINT NULL,
  `ShowPlayerConditionID` BIGINT NULL,
  `SortPriority` BIGINT NULL,
  `SpellID` BIGINT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `ui_chromie_time_expansion_info_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `vehicle_poi_type` (
  `Flags` BIGINT NULL,
  `ID` BIGINT NULL,
  `OccupiedTexture` LONGTEXT NULL,
  `TextureHeight` BIGINT NULL,
  `TextureWidth` BIGINT NULL,
  `UnoccupiedTexture` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `zone_music` (
  `ID` BIGINT NULL,
  `SetName` LONGTEXT NULL,
  `SilenceIntervalMax1` LONGTEXT NULL,
  `SilenceIntervalMax2` LONGTEXT NULL,
  `SilenceIntervalMin1` LONGTEXT NULL,
  `SilenceIntervalMin2` LONGTEXT NULL,
  `Sounds1` LONGTEXT NULL,
  `Sounds2` LONGTEXT NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `zone_music_locale` (
  `ID` BIGINT NULL,
  `locale` VARCHAR(16) NULL,
  `VerifiedBuild` INT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
