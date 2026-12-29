-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - follow-up 2
-- ----------------------------------------------------------------------------
-- * Give the restored barricades the retail orientation/anim progress and add
--   the matching support model.
-- * Split Rell Nightwind into a start phase and an end phase:
--     1724: Rell at the dock entrance (quest not complete)
--     1725: Rell at the end of the dock (objectives complete)
--   The duplicate entrance Rell (66581) is removed.
-- ============================================================================

UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.795847, `rotation3` = 0.605498, `animprogress` = 255 WHERE `guid` = 600000;
UPDATE `gameobject` SET `rotation0` = 0, `rotation1` = 0, `rotation2` = 0.999088, `rotation3` = -0.042706, `animprogress` = 255 WHERE `guid` = 600001;

DELETE FROM `gameobject` WHERE `guid` IN (600002, 600003);
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`) VALUES
(600002, 215687, 870, 5785, 5853, 1, 1, 1702, 0, -772.682, -1748.490, 12.8537, 1.84081, 0, 0, 0.795847, 0.605498, 180, 255, 1, '', 18414),
(600003, 215687, 870, 5785, 5853, 1, 1, 1702, 0, -819.253, -1762.690, 11.2071, 3.22703, 0, 0, 0.999088, -0.042706, 180, 255, 1, '', 18414);

-- Rell start/end phasing
DELETE FROM `creature` WHERE `guid` = 600033; -- duplicate entrance Rell (66581)
UPDATE `creature` SET `PhaseId` = 1724 WHERE `guid` = 600159; -- Rell at dock entrance
UPDATE `creature` SET `PhaseId` = 1725 WHERE `guid` = 600040; -- Rell at the end of the dock

DELETE FROM `phase_area` WHERE `AreaId` = 5853 AND `PhaseId` IN (1724, 1725);
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(5853, 1724, 'The Right Tool For The Job - Rell at the dock entrance'),
(5853, 1725, 'The Right Tool For The Job - Rell at the end of the dock');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` IN (1724, 1725);
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 1724, 0, 0, 0, 8, 0, 31732, 0, 0, 0, 0, 0, '', 'Player has quest Unleash Hell (31732) rewarded'),
(26, 1724, 0, 0, 0, 28, 0, 31735, 0, 0, 1, 0, 0, '', 'Player has not completed The Right Tool For The Job (31735)'),
(26, 1724, 0, 0, 0, 8, 0, 31735, 0, 0, 1, 0, 0, '', 'Player has not quest The Right Tool For The Job (31735) rewarded'),
(26, 1725, 0, 0, 0, 8, 0, 31732, 0, 0, 0, 0, 0, '', 'Player has quest Unleash Hell (31732) rewarded'),
(26, 1725, 0, 0, 0, 28, 0, 31735, 0, 0, 0, 0, 0, '', 'Player has completed The Right Tool For The Job (31735)');

DELETE FROM `creature_questender` WHERE `id` = 66407 AND `quest` = 31735;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (66407, 31735);
