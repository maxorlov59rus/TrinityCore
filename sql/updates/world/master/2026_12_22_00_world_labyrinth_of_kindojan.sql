DELETE FROM `instance_template` WHERE `map` = 3043;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(3043, 0, 'instance_labyrinth_of_kindojan');

DELETE FROM `scenarios` WHERE `map` = 3043 AND `difficulty` = 208;
INSERT INTO `scenarios` (`map`, `difficulty`, `scenario_A`, `scenario_H`) VALUES
(3043, 208, 3444, 3444);
