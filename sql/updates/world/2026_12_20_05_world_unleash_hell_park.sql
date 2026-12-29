-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 5
-- ----------------------------------------------------------------------------
-- The gyrocopter now parks on the deck until a player is seated (handled by
-- npc_skyfire_gyrocopter), so the first waypoint no longer needs a delay.
-- ============================================================================

UPDATE `waypoint_data` SET `delay` = 0 WHERE `id` = 3173201 AND `point` = 1;
