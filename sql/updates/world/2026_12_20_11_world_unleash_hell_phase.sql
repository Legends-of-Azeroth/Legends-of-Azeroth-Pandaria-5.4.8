-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 11
-- ----------------------------------------------------------------------------
-- The retail taxi route crosses Paw'don Glade (5851) and Krasarang Cove
-- (6369). Phase 1708 (the spawned player gyrocopter) was only granted in
-- 5853/6533, so the gyrocopter and turret vanished for the player over those
-- areas and the vehicle stopped working.
-- ============================================================================

DELETE FROM `phase_area` WHERE `AreaId` IN (5851, 6369) AND `PhaseId` = 1708;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(5851, 1708, 'Cosmetic - Spawned Player Gyrocopter'),
(6369, 1708, 'Cosmetic - Spawned Player Gyrocopter');
