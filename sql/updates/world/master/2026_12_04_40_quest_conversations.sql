--
-- Quest conversations: AcceptConversationID / RewardConversationID
--

SET @has_accept := (SELECT COUNT(*) FROM `information_schema`.`columns`
    WHERE `table_schema` = DATABASE() AND `table_name` = 'quest_template_addon' AND `column_name` = 'AcceptConversationID');
SET @has_reward := (SELECT COUNT(*) FROM `information_schema`.`columns`
    WHERE `table_schema` = DATABASE() AND `table_name` = 'quest_template_addon' AND `column_name` = 'RewardConversationID');

SET @ddl := IF(@has_accept = 0,
    'ALTER TABLE `quest_template_addon` ADD COLUMN `AcceptConversationID` INT UNSIGNED NULL DEFAULT NULL AFTER `SpecialFlags`',
    'SELECT 1');
PREPARE stmt FROM @ddl; EXECUTE stmt; DEALLOCATE PREPARE stmt;

SET @ddl := IF(@has_reward = 0,
    'ALTER TABLE `quest_template_addon` ADD COLUMN `RewardConversationID` INT UNSIGNED NULL DEFAULT NULL AFTER `AcceptConversationID`',
    'SELECT 1');
PREPARE stmt FROM @ddl; EXECUTE stmt; DEALLOCATE PREPARE stmt;
