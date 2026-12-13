-- Helmi Cooper (255126, Dye Crafter) offered a trainer gossip option (41379/3) but no trainer was attached.
-- Combine the Inscription (833) and Alchemy (122) trainers into one trainer entry for her.
DELETE FROM `trainer_spell` WHERE `TrainerId` = 91001;
DELETE FROM `trainer` WHERE `Id` = 91001;
INSERT INTO `trainer` (`Id`, `Type`, `Greeting`, `VerifiedBuild`) VALUES
(91001, 2, 'Я обучу тебя основам начертания и алхимии.', 0);

INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`, `ReqAbility2`, `ReqAbility3`, `ReqLevel`, `VerifiedBuild`)
SELECT 91001, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`, `ReqAbility2`, `ReqAbility3`, `ReqLevel`, `VerifiedBuild`
FROM `trainer_spell` WHERE `TrainerId` IN (833, 122) GROUP BY `SpellId`;

DELETE FROM `creature_trainer` WHERE `CreatureID` = 255126 AND `MenuID` = 41379 AND `OptionID` = 3;
INSERT INTO `creature_trainer` (`CreatureID`, `TrainerID`, `MenuID`, `OptionID`) VALUES
(255126, 91001, 41379, 3);
