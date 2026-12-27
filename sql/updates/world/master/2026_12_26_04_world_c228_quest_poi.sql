-- Кампания 228 «Искра пламени Тьмы» — точки интереса квестов (world.quest_poi + quest_poi_points)
-- quest_poi: 2 строк (world 2 + из листа POI_квестов 0); quest_poi_points: 2 строк (world 2 + 0)
-- Квестов: 1. Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (75641);
DELETE FROM `quest_poi` WHERE `QuestID` IN (75641);
INSERT IGNORE INTO `quest_poi` (`QuestID`,`BlobIndex`,`Idx1`,`ObjectiveIndex`,`QuestObjectiveID`,`QuestObjectID`,`MapID`,`UiMapID`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`NavigationPlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,`VerifiedBuild`) VALUES
(75641,0,0,-1,0,0,2454,2133,0,0,0,0,0,2339066,0,66384),
(75641,0,1,32,0,0,2454,2133,0,0,0,0,0,2339066,0,66384);
INSERT IGNORE INTO `quest_poi_points` (`QuestID`,`Idx1`,`Idx2`,`X`,`Y`,`Z`,`VerifiedBuild`) VALUES
(75641,0,0,-325,1940,-66,66384),
(75641,1,0,-325,1940,-66,66384);
