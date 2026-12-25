SET NAMES utf8mb4;

-- The Promise of Tomorrow campaign: first quest "The Aqir Swarm" (95533)
-- Starts and ends at Lor'themar Theron (16802).
-- PrevQuestID 94531 is intentionally not required: the previous campaign is not yet playable on the server.
-- Base fields are cloned from 94531 and adjusted to the Midnight 12.1.5 campaign quest data.

DELETE FROM `quest_template` WHERE `ID` = 95533;
DROP TEMPORARY TABLE IF EXISTS `tmp_quest_95533`;
CREATE TEMPORARY TABLE `tmp_quest_95533` AS SELECT * FROM `quest_template` WHERE `ID` = 94531;
UPDATE `tmp_quest_95533` SET `ID` = 95533;
INSERT INTO `quest_template` SELECT * FROM `tmp_quest_95533`;
DROP TEMPORARY TABLE `tmp_quest_95533`;
UPDATE `quest_template` SET
    `QuestType` = 2,
    `QuestLevel` = 90,
    `MinLevel` = 90,
    `ContentTuningID` = 5381,
    `QuestSortID` = 15968,
    `Expansion` = 11,
    `VerifiedBuild` = 69497,
    `LogTitle` = 'The Aqir Swarm',
    `LogDescription` = 'Investigate the aqir skirmishes within Eversong Forest.',
    `QuestDescription` = 'I\'ve received reports of skirmishes with the aqir, of all things, in Eversong Forest.\n\nIt is unheard of for these insectoid swarms to ever come close to our city.\n\nThis must be the sign that Kith\'ix, the Old God general that Arator warned us of, has risen.\n\nWe must prepare our forces. Halduron and his Farstriders have taken to the field. Liadrin and her Blood Knights shall follow.\n\nMake contact with Halduron in Eversong and do whatever you can to help. Arator will meet you there.',
    `QuestCompletionLog` = 'Return to Lor\'themar Theron in Silvermoon.'
WHERE `ID` = 95533;

DELETE FROM `quest_template_addon` WHERE `ID` = 95533;
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`, `AcceptConversationID`, `RewardConversationID`, `ScriptName`)
VALUES (95533, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, '');

DELETE FROM `quest_template_locale` WHERE `ID` = 95533 AND `Locale` = 'ruRU';
INSERT INTO `quest_template_locale` (`ID`, `Locale`, `LogTitle`, `LogDescription`, `QuestDescription`, `QuestCompletionLog`)
VALUES (95533, 'ruRU',
    'Рой акиров',
    'Исследуйте стычки с акирами в лесах Вечной Песни.',
    'До меня дошли донесения о стычках с акирами — подумать только, в лесах Вечной Песни!\n\nНеслыханно, чтобы эти насекомоподобные рои когда-либо приближались к нашему городу.\n\nЭто верный знак: Кит\'икс, генерал Древних богов, о котором предупреждал Аратор, пробудился.\n\nМы должны подготовить силы. Халдурон и его следопыты уже в поле, Лиадрин и её рыцари крови последуют за ними.\n\nСвяжитесь с Халдуроном в лесах Вечной Песни и помогите, чем сможете. Аратор встретит вас там.',
    'Вернитесь к Лор\'темару Терону в Луносвет.');

DELETE FROM `creature_queststarter` WHERE `id` = 16802 AND `quest` = 95533;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES (16802, 95533, 69497);
DELETE FROM `creature_questender` WHERE `id` = 16802 AND `quest` = 95533;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES (16802, 95533, 69497);
