-- Кампания 157 «Шкатулка многих тайн вступление» — точки интереса квестов (world.quest_poi + quest_poi_points)
-- quest_poi: 5 строк (world 5 + из листа POI_квестов 0); quest_poi_points: 5 строк (world 5 + 0)
-- Квестов: 3. Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (64210,64216,64557);
DELETE FROM `quest_poi` WHERE `QuestID` IN (64210,64216,64557);
INSERT INTO `quest_poi` (`QuestID`,`BlobIndex`,`Idx1`,`ObjectiveIndex`,`QuestObjectiveID`,`QuestObjectID`,`MapID`,`UiMapID`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`NavigationPlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,`VerifiedBuild`) VALUES
(64210,0,0,-1,0,0,2453,1912,0,0,0,0,94565,2083422,0,66384),
(64210,0,1,-1,0,0,2453,1912,0,0,0,0,94565,2026717,0,66384),
(64216,0,0,-1,0,0,2453,1911,0,0,0,0,0,2071396,0,66384),
(64216,0,1,32,0,0,2453,1912,0,0,0,0,0,2026717,0,66384),
(64557,0,0,32,0,0,2222,1961,0,0,0,0,0,2064599,0,66384);
INSERT INTO `quest_poi_points` (`QuestID`,`Idx1`,`Idx2`,`X`,`Y`,`Z`,`VerifiedBuild`) VALUES
(64210,0,0,2704,2099,317,66384),
(64210,1,0,2704,2099,317,66384),
(64216,0,0,1644,2222,375,66384),
(64216,1,0,2704,2099,317,66384),
(64557,0,0,3217,5811,4938,66384);
