SET NAMES utf8mb4;

-- Площадь Паргелия: в world отсутствуют gameobject_template для реальных
-- объектов 618113, 618275, 618287. Создаём их копированием проверенного
-- шаблона Sturdy Chest 618292 (type 3, displayId 84464, ContentTuning 4898)
-- и привязываем к ним лут-таблицы из SQL 09.

DELETE FROM `gameobject_template` WHERE `entry` IN (618113, 618275, 618287);

DROP TEMPORARY TABLE IF EXISTS `tmp_parhelion_chest`;
CREATE TEMPORARY TABLE `tmp_parhelion_chest` LIKE `gameobject_template`;

INSERT INTO `tmp_parhelion_chest`
SELECT * FROM `gameobject_template` WHERE `entry` = 618292;

UPDATE `tmp_parhelion_chest`
SET `entry` = 618113, `Data1` = 1430002, `VerifiedBuild` = 69497;
INSERT INTO `gameobject_template` SELECT * FROM `tmp_parhelion_chest`;

UPDATE `tmp_parhelion_chest`
SET `entry` = 618275, `Data1` = 1430003;
INSERT INTO `gameobject_template` SELECT * FROM `tmp_parhelion_chest`;

UPDATE `tmp_parhelion_chest`
SET `entry` = 618287, `Data1` = 1430004;
INSERT INTO `gameobject_template` SELECT * FROM `tmp_parhelion_chest`;

DROP TEMPORARY TABLE `tmp_parhelion_chest`;
