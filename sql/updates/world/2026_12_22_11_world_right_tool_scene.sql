-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - scene corrections
-- ----------------------------------------------------------------------------
-- * Taran Zhu should only appear when the Ga'trul confrontation completes,
--   not while the player is still walking the dock.
-- * Ga'trul teleports away (visual + phase shift) when confronted.
-- * Move the barricades between the player approach pins and the target
--   bunnies, oriented across the dock.
-- ============================================================================

-- Taran Zhu: hide until 31735 objectives complete ---------------------------------
UPDATE `creature` SET `PhaseId` = 1726 WHERE `guid` = 600036;

DELETE FROM `phase_area` WHERE `AreaId` = 5853 AND `PhaseId` = 1726;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(5853, 1726, 'The Right Tool For The Job - Taran Zhu appears after Ga\'trul');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` = 1726;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 1726, 0, 0, 0, 8, 0, 31732, 0, 0, 0, 0, 0, '', 'Player has quest Unleash Hell (31732) rewarded'),
(26, 1726, 0, 0, 0, 28, 0, 31735, 0, 0, 0, 0, 0, '', 'Player has completed The Right Tool For The Job (31735)');

-- Ga'trul teleport-out visuals -----------------------------------------------------
DELETE FROM `smart_scripts` WHERE `entryorguid` = 6639600 AND `source_type` = 9 AND `id` IN (1, 2);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6639600, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 130625, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ga''trul - Teleport visual'),
(6639600, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 130954, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ga''trul - Phase shift away');

-- Barricade placement: between the approach pin and the target bunny ---------------
UPDATE `gameobject` SET `position_x` = -776.6, `position_y` = -1734.1, `position_z` = 10.0,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.385, `rotation3` = 0.923
WHERE `guid` IN (600000, 600002);

UPDATE `gameobject` SET `position_x` = -813.9, `position_y` = -1759.2, `position_z` = 9.5,
    `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.385, `rotation3` = 0.923
WHERE `guid` IN (600001, 600003);
