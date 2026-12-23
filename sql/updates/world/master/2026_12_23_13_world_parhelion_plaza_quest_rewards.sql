SET NAMES utf8mb4;

-- 86780 Where Heroes Hold: награда на выбор по подтверждённым данным Wowhead/вики.
-- В этой ветке quest_template хранит только 6 слотов выбора:
-- RewardChoiceItemID1..6 / RewardChoiceItemQuantity1..6.
UPDATE `quest_template`
SET `RewardChoiceItemID1` = 251076,
    `RewardChoiceItemQuantity1` = 1,
    `RewardChoiceItemID2` = 251116,
    `RewardChoiceItemQuantity2` = 1
WHERE `ID` = 86780;
