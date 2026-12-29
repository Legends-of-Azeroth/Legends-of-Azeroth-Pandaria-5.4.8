-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 14
-- ----------------------------------------------------------------------------
-- The ship-1 hover node was ~40 yards away from that ship's explosives, so the
-- Bladefist Reaper torpedo hits never landed close enough. Move both ship
-- hover nodes directly over the explosive clusters.
-- ============================================================================

UPDATE `waypoint_data` SET `position_x` = -974.0, `position_y` = -1625.0, `position_z` = 25.0 WHERE `id` = 3173201 AND `point` = 81;
UPDATE `waypoint_data` SET `position_x` = -1065.0, `position_y` = -1390.0, `position_z` = 25.0 WHERE `id` = 3173201 AND `point` = 111;
