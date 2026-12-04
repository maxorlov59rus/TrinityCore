--
-- Quest conversations: AcceptConversationID / RewardConversationID
--

ALTER TABLE `quest_template_addon`
    ADD COLUMN `AcceptConversationID` INT UNSIGNED NULL DEFAULT NULL AFTER `SpecialFlags`,
    ADD COLUMN `RewardConversationID` INT UNSIGNED NULL DEFAULT NULL AFTER `AcceptConversationID`;
