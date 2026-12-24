-- 2026_12_24_04_world_parhelion_plaza_lights_arsenal_rewards.sql
-- Quest 86848 "Light's Arsenal": fix RewardChoiceItemID slots.
--
-- Retail offers 11 Recovered Sanctum weapons filtered by class spec, so a
-- player never sees all 11 at once (Wowhead: spec-based visibility).
-- TC schema has only 6 choice slots, so we pick the 6 that cover all classes:
--   str:  251252 Axe (1H), 251255 Greatsword (2H)      -> Paladin/Warrior/DK
--   agi:  251250 Hacker (1H), 251258 Pole (2H staff)   -> Rogue/Shaman/Monk/DH, Druid/Hunter/Monk
--   rng:  251259 Bow                                   -> Hunter
--   int:  251257 Stave (2H staff)                      -> Mage/Priest/Warlock/Druid/Shaman/Evoker
-- Unused (covered above), kept for reference:
--   251251 Hatchet, 251253 Rapier, 251254 Sword, 251256 Blade, 251260 Dirk.

UPDATE `quest_template` SET
  `RewardChoiceItemID1` = 251250, `RewardChoiceItemQuantity1` = 1, -- Hacker (agi)
  `RewardChoiceItemID2` = 251252, `RewardChoiceItemQuantity2` = 1, -- Axe (str)
  `RewardChoiceItemID3` = 251255, `RewardChoiceItemQuantity3` = 1, -- Greatsword (str, 2H)
  `RewardChoiceItemID4` = 251257, `RewardChoiceItemQuantity4` = 1, -- Stave (int, 2H)
  `RewardChoiceItemID5` = 251258, `RewardChoiceItemQuantity5` = 1, -- Pole (agi, 2H)
  `RewardChoiceItemID6` = 251259, `RewardChoiceItemQuantity6` = 1  -- Bow (Hunter)
WHERE `ID` = 86848;

-- Optional upgrade path (variant B, not implemented here): replace choice with
-- a PlayerChoice menu modeled on playerchoice_delve_variant to show all 11
-- items (or spec-filtered list) via script on quest completion.
