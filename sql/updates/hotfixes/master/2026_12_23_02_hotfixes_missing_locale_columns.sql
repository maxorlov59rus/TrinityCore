SET NAMES utf8mb4;

ALTER TABLE `chat_profanity_locale`
  ADD COLUMN `Text_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `chr_race_racial_ability_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `Description_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `DescriptionShort_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `game_tips_locale`
  ADD COLUMN `Text_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `global_strings_locale`
  ADD COLUMN `TagText_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `initiative_reward_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `initiative_task_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `modified_crafting_category_locale`
  ADD COLUMN `DisplayName_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `Description_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `modified_crafting_reagent_item_locale`
  ADD COLUMN `Description_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `modified_crafting_reagent_slot_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `neighborhood_name_gen_locale`
  ADD COLUMN `FullName_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `perks_activity_tag_locale`
  ADD COLUMN `TagName_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `perks_activity_threshold_group_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `perks_vendor_category_locale`
  ADD COLUMN `DisplayName_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `perks_vendor_item_ui_group_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `research_branch_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `research_field_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `research_project_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `Description_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `research_site_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `spell_locale`
  ADD COLUMN `NameSubtext_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `Description_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `AuraDescription_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `ui_chromie_time_expansion_info_locale`
  ADD COLUMN `Name_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `Description_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `AllianceOverrideDesc_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci,
  ADD COLUMN `HordeOverrideDesc_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

ALTER TABLE `zone_music_locale`
  ADD COLUMN `SetName_lang` text CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
