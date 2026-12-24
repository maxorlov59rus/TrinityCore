-- PlayerChoice menu for delve variant selection (DelveMode)
-- ChoiceId 86849 (first free after existing max 86848)

DELETE FROM `playerchoice_response` WHERE `ChoiceId` = 86849;
DELETE FROM `playerchoice` WHERE `ChoiceId` = 86849;

INSERT INTO `playerchoice`
(`ChoiceId`, `UiTextureKitId`, `SoundKitId`, `CloseSoundKitId`, `Duration`, `PendingChoiceText`, `Question`,
 `HideWarboardHeader`, `KeepOpenAfterChoice`, `ShowChoicesAsList`, `RequiresSelection`, `ShowChoicesAsGrid`,
 `HideAnswerArt`, `ShowChoicesAsColumns`, `MaxResponses`, `ScriptName`, `InfiniteRange`, `VerifiedBuild`)
VALUES
(86849, 0, 0, 0, NULL, '', 'Испытание: выберите вариант', 0, 0, 1, 1, 0, 0, 0, NULL, 'playerchoice_delve_variant', 0, 69497);

INSERT INTO `playerchoice_response`
(`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Flags`, `WidgetSetID`, `UiTextureAtlasElementID`,
 `SoundKitID`, `GroupID`, `UiTextureKitID`, `Header`, `SubHeader`, `ButtonTooltip`, `Answer`, `Description`,
 `Confirmation`, `RewardQuestID`, `VerifiedBuild`)
VALUES
(86849, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Держать строй', '', '', 'Выбрать', 'Держать строй', '', NULL, 69497),
(86849, 2, 1, 0, 0, 0, 0, 0, 0, 0, 'Марш чародейской дружины', '', '', 'Выбрать', 'Марш чародейской дружины', '', NULL, 69497);
