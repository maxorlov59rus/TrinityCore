-- Answers for Helmi Cooper (255126) dye gossip options (placeholder wording, reword as needed).
DELETE FROM `broadcast_text` WHERE `ID` IN (9500001, 9500002);
INSERT INTO `broadcast_text` (`ID`, `Text`, `LanguageID`, `VerifiedBuild`) VALUES
(9500001, 'Да, станция свободна - пользуйся. Только пигменты принеси свои.', 0, 70961),
(9500002, 'Красители продают торговцы декора в районе, а ещё их можно поискать на аукционе.', 0, 70961);
