-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 4: boarding window on the deck
-- ----------------------------------------------------------------------------
-- The attack run now runs continuously and loops, so the first waypoint keeps
-- the gyrocopter on the Skyfire deck long enough for a player to board.
-- ============================================================================

UPDATE `waypoint_data` SET `delay` = 15000 WHERE `id` = 3173201 AND `point` = 1;
