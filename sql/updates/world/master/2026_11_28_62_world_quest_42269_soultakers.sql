-- VERIFY: SELECT ID,SpecialFlags,AcceptConversationID,RewardConversationID FROM quest_template_addon WHERE ID=42269; SELECT ID,LEFT(CompletionText,80),VerifiedBuild FROM quest_request_items WHERE ID=42269; SELECT ID,LEFT(RewardText,80),VerifiedBuild FROM quest_offer_reward WHERE ID=42269;
-- Источники: Warcraft Wiki "The Soultakers (quest)" (ID 42269, start=Automatic, +500 Valarjar,
-- цели 106981/106984/106982) и "The Soultakers" (реплики Ashildir), клиент 12.1.5.70961
-- (QuestV2CliTask 42269, QuestObjective 283998/283999/284000, QuestPOIBlob 42928/47332 на map 1220),
-- живая БД TDB 1210.26091 (quest_template 42269 уже содержит награду репутацией: faction 1948, value 7 = 500).
--
-- Ядро new-content не умеет раздавать world quest автоматически, поэтому серверная адаптация
-- даёт квест игроку рядом с подтверждённой точкой спавна трёх NPC. Никаких новых NPC,
-- выдуманных координат и новых BroadcastText не добавляется: используются готовые BT 111177/111179.
-- Тексты exist в hotfixes.broadcast_text и их RU-версии в broadcast_text_locale; дублей в
-- quest_request_items/quest_offer_reward и их *_locale нет.
-- SpecialFlags=4 (AUTO_ACCEPT) отражает Automatic из вики; Accept/RewardConversationID оставлены NULL,
-- потому что номеров диалогов в доступных DB2 нет.
-- VerifiedBuild=69497 — маркер источника, как и в остальных _62-обновлениях.

DELETE FROM `quest_template_addon` WHERE `ID` = 42269;
DELETE FROM `quest_request_items` WHERE `ID` = 42269;
DELETE FROM `quest_request_items_locale` WHERE `ID` = 42269;
DELETE FROM `quest_offer_reward` WHERE `ID` = 42269;
DELETE FROM `quest_offer_reward_locale` WHERE `ID` = 42269;

INSERT INTO `quest_template_addon`
    (`ID`, `SpecialFlags`, `AcceptConversationID`, `RewardConversationID`, `ScriptName`)
VALUES
    (42269, 4, NULL, NULL, '');

INSERT INTO `quest_request_items`
    (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`)
VALUES
    (42269, 0, 0, 0, 0, 'These wretches defile our sacred ground collecting souls for their cursed queen! Finish them!', 69497);

INSERT INTO `quest_request_items_locale`
    (`ID`, `locale`, `CompletionText`, `VerifiedBuild`)
VALUES
    (42269, 'ruRU', 'Эти нечестивцы оскверняют святыни, собирая души для Хелии! Убей их!', 69497);

INSERT INTO `quest_offer_reward`
    (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`)
VALUES
    (42269, 0, 0, 0, 0, 0, 0, 0, 0, 'Thank you, champion! The sanctity of this place is preserved thanks to your help.', 69497);

INSERT INTO `quest_offer_reward_locale`
    (`ID`, `locale`, `RewardText`, `VerifiedBuild`)
VALUES
    (42269, 'ruRU', 'Спасибо тебе! Больше никто не потревожит это святое место.', 69497);

-- VERIFY ожидается: 1 строка quest_template_addon с SpecialFlags=4 и NULL-диалогами;
-- 1 базовая enUS-строка запроса и 1 базовая enUS-строка награды; по 1 строке ruRU в обоих locale.
-- VERIFY: SELECT ID,locale,LEFT(CompletionText,80) FROM quest_request_items_locale WHERE ID=42269 AND locale='ruRU'; SELECT ID,locale,LEFT(RewardText,80) FROM quest_offer_reward_locale WHERE ID=42269 AND locale='ruRU';
