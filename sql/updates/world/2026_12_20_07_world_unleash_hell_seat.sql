-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 7
-- ----------------------------------------------------------------------------
-- The player now rides the gyrocopter's normal passenger seat (3rd person)
-- instead of the fixed-position turret seat. The torpedo and machine gun are
-- therefore granted by the gyrocopter itself; the turret remains as a visual.
-- ============================================================================

UPDATE `creature_template`
SET `spell1` = 130396, -- Torpedo Rocket
    `spell2` = 130630, -- Full Autofire
    `spell3` = 131284  -- Torpedo Rocket
WHERE `entry` = 66297;
