-- VERIFY: колонки AcceptConversationID и RewardConversationID для диалогов приёма и награды квестов.
-- Источник: запрос Quest::LoadQuestTemplateAddon в src/server/game/Globals/ObjectMgr.cpp
-- (fields 18 и 19 после SpecialFlags) и проверки Player.cpp для Conversation::CreateConversation.
--
-- Ядро new-content ожидает эти колонки, но в живой БД TDB 1210.26091 их нет:
-- запрос quest_template_addon падает и загрузка всех квестов/диалогов невозможна.
-- Значения по умолчанию NULL: без ConversationID разговор не создаётся,
-- поэтому существующие квестовые цепочки не изменяются.
-- MySQL 8.4 не поддерживает ADD COLUMN IF NOT EXISTS, поэтому проверка идёт через information_schema.

SET @sql = IF(
    EXISTS (SELECT 1 FROM information_schema.COLUMNS
            WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'quest_template_addon'
              AND COLUMN_NAME = 'AcceptConversationID'),
    'SELECT 1',
    'ALTER TABLE `quest_template_addon` ADD COLUMN `AcceptConversationID` int unsigned NULL DEFAULT NULL AFTER `SpecialFlags`'
);
PREPARE stmt FROM @sql;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;

SET @sql = IF(
    EXISTS (SELECT 1 FROM information_schema.COLUMNS
            WHERE TABLE_SCHEMA = DATABASE() AND TABLE_NAME = 'quest_template_addon'
              AND COLUMN_NAME = 'RewardConversationID'),
    'SELECT 1',
    'ALTER TABLE `quest_template_addon` ADD COLUMN `RewardConversationID` int unsigned NULL DEFAULT NULL AFTER `AcceptConversationID`'
);
PREPARE stmt FROM @sql;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;

-- VERIFY ожидается: по одной колонке AcceptConversationID и RewardConversationID, обе nullable.
-- VERIFY: SELECT COLUMN_NAME, IS_NULLABLE FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = 'world' AND TABLE_NAME = 'quest_template_addon' AND COLUMN_NAME IN ('AcceptConversationID', 'RewardConversationID');
