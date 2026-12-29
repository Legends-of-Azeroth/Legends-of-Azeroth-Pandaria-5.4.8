-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 8: undo the gyrocopter-seat experiment
-- ----------------------------------------------------------------------------
-- The player rides the turret's control seat again, so the gyrocopter itself
-- does not need the torpedo/machine-gun spells.
-- ============================================================================

UPDATE `creature_template`
SET `spell1` = 0,
    `spell2` = 0,
    `spell3` = 0
WHERE `entry` = 66297;
