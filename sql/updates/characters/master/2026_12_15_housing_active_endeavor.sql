-- Per-character choice of the endeavor (neighborhood initiative) the character contributes to
-- ("Set as Active Endeavor" in the Housing Dashboard).
CREATE TABLE IF NOT EXISTS `character_housing_active_endeavor` (
  `guid` int unsigned NOT NULL,
  `neighborhoodGuid` bigint unsigned NOT NULL DEFAULT '0',
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
