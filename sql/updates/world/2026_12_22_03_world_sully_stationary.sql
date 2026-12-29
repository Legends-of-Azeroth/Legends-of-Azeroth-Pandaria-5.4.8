-- ============================================================================
-- Quest 31733 "Touching Ground" - Sully is tinkering in place, not wandering
-- ============================================================================

UPDATE `creature`
SET `MovementType` = 0, `wander_distance` = 0
WHERE `guid` = 600172; -- ground Sully "The Pickle" McLeary
