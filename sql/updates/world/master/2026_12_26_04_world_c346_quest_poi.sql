-- Кампания 346 «Лазурный Простор» — точки интереса квестов (world.quest_poi + quest_poi_points)
-- quest_poi: 9 строк (world 9 + из листа POI_квестов 0); quest_poi_points: 9 строк (world 9 + 0)
-- Квестов: 2. Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся
SET NAMES utf8mb4;

DELETE FROM `quest_poi_points` WHERE `QuestID` IN (91691,91695);
DELETE FROM `quest_poi` WHERE `QuestID` IN (91691,91695);
INSERT IGNORE INTO `quest_poi` (`QuestID`,`BlobIndex`,`Idx1`,`ObjectiveIndex`,`QuestObjectiveID`,`QuestObjectID`,`MapID`,`UiMapID`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`NavigationPlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,`VerifiedBuild`) VALUES
(91691,0,0,-1,0,0,2444,2112,0,0,0,0,0,2183896,0,66384),
(91691,0,5,32,0,0,2444,2025,0,2,0,0,0,0,0,66384),
(91691,1,1,-1,0,0,2444,2112,0,0,0,0,0,2332059,0,66384),
(91691,2,2,-1,0,0,2444,2112,0,0,0,0,0,2345616,0,66384),
(91691,3,3,-1,0,0,2444,2112,0,0,0,0,0,2323633,0,66384),
(91691,4,4,-1,0,0,2444,2112,0,0,0,0,0,2292973,0,66384),
(91695,0,0,-1,0,0,2444,2112,0,0,0,0,0,2342665,0,66384),
(91695,0,1,32,0,0,2444,2112,0,0,0,0,0,0,0,66384),
(91695,1,2,32,0,0,2444,2025,0,2,0,0,0,0,0,66384);
INSERT IGNORE INTO `quest_poi_points` (`QuestID`,`Idx1`,`Idx2`,`X`,`Y`,`Z`,`VerifiedBuild`) VALUES
(91691,0,0,271,-1093,1436,66384),
(91691,1,0,277,-1063,1436,66384),
(91691,2,0,278,-1067,1436,66384),
(91691,3,0,279,-1066,1436,66384),
(91691,4,0,283,-1062,1436,66384),
(91691,5,0,331,-204,1230,66384),
(91695,0,0,137,-929,837,66384),
(91695,1,0,137,-929,837,66384),
(91695,2,0,331,-204,1230,66384);
