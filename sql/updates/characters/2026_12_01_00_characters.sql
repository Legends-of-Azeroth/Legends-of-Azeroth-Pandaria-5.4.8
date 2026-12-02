-- Fishing skill-up step progress, aligned with TrinityCore's character_fishingsteps table
CREATE TABLE IF NOT EXISTS `character_fishingsteps` (
  `guid` int unsigned NOT NULL,
  `fishingSteps` tinyint unsigned NOT NULL DEFAULT 0,
  PRIMARY KEY (`guid`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
