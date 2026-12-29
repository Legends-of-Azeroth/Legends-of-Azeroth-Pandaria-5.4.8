-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - barricade placement
-- ----------------------------------------------------------------------------
-- Wow-Pro's retail map pins for the two barricades are 45.51,95.20 and
-- 45.94,95.83. Converting with the Jade Forest WorldMapArea bounds
-- (x -1002.084..3652.083, y -5531.25..1452.083) gives:
--   barricade 1: -778.684, -1726.383
--   barricade 2: -808.011, -1755.460
-- The same conversion reproduces the known Rell and Sully positions.
-- ============================================================================

UPDATE `gameobject` SET `position_x` = -778.684, `position_y` = -1726.383, `position_z` = 10.0 WHERE `guid` IN (600000, 600002);
UPDATE `gameobject` SET `position_x` = -808.011, `position_y` = -1755.460, `position_z` = 9.5 WHERE `guid` IN (600001, 600003);
