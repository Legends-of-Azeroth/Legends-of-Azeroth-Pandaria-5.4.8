-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 10: slow the ship passes down
-- ============================================================================

UPDATE `creature_template` SET `speed_run` = 3.0 WHERE `entry` = 66297;

UPDATE `waypoint_data` SET `delay` = 20000 WHERE `id` = 3173201 AND `point` IN (81, 111);
UPDATE `waypoint_data` SET `delay` = 10000 WHERE `id` = 3173201 AND `point` IN (90, 120);
