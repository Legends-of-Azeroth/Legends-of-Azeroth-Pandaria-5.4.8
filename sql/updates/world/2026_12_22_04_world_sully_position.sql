-- ============================================================================
-- Quest 31733 "Touching Ground" - move Sully out of the busted shredder prop
-- ----------------------------------------------------------------------------
-- The base spawn at -564.589,-1595.41 sits inside the shredder debris
-- (Nut/Spring gameobjects around -568,-1593). Move him 6 yards south.
-- ============================================================================

UPDATE `creature`
SET `position_x` = -564.589, `position_y` = -1601.41, `position_z` = 14.30
WHERE `guid` = 600172;
