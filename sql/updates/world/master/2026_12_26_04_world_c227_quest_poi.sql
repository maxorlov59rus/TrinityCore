-- Кампания 227 «Драконьи камни» — точки интереса квестов (world.quest_poi + quest_poi_points)
-- quest_poi: 2 строк (world 2 + из листа POI_квестов 0); quest_poi_points: 2 строк (world 2 + 0)
-- Квестов: 1. Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (76101);
DELETE FROM `quest_poi` WHERE `QuestID` IN (76101);
INSERT IGNORE INTO `quest_poi` (`QuestID`,`BlobIndex`,`Idx1`,`ObjectiveIndex`,`QuestObjectiveID`,`QuestObjectID`,`MapID`,`UiMapID`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`NavigationPlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,`VerifiedBuild`) VALUES
(76101,0,0,-1,0,0,2454,2133,0,0,0,0,0,2330243,0,66384),
(76101,0,1,32,0,0,2454,2133,0,2,0,0,0,2303361,0,66384);
INSERT IGNORE INTO `quest_poi_points` (`QuestID`,`Idx1`,`Idx2`,`X`,`Y`,`Z`,`VerifiedBuild`) VALUES
(76101,0,0,-387,1962,-66,66384),
(76101,1,0,-322,2100,-62,66384);
