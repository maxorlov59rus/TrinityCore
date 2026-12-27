-- Кампания 345 «Лазурный Простор» — точки интереса квестов (world.quest_poi + quest_poi_points)
-- quest_poi: 3 строк (world 3 + из листа POI_квестов 0); quest_poi_points: 3 строк (world 3 + 0)
-- Квестов: 2. Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (91466,91467);
DELETE FROM `quest_poi` WHERE `QuestID` IN (91466,91467);
INSERT IGNORE INTO `quest_poi` (`QuestID`,`BlobIndex`,`Idx1`,`ObjectiveIndex`,`QuestObjectiveID`,`QuestObjectID`,`MapID`,`UiMapID`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`NavigationPlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,`VerifiedBuild`) VALUES
(91466,0,0,-1,0,0,2444,2023,0,0,0,0,0,2178666,0,66384),
(91466,0,1,32,0,0,2444,2023,0,0,0,0,0,0,0,66384),
(91467,0,0,32,0,0,2444,2024,0,0,0,0,0,2197204,0,66384);
INSERT IGNORE INTO `quest_poi_points` (`QuestID`,`Idx1`,`Idx2`,`X`,`Y`,`Z`,`VerifiedBuild`) VALUES
(91466,0,0,-1610,4565,287,66384),
(91466,1,0,-1610,4565,287,66384),
(91467,0,0,-5500,1194,758,66384);
