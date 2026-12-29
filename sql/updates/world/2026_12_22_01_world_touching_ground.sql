-- ============================================================================
-- Quest 31733 "Touching Ground" - follow-up
-- ----------------------------------------------------------------------------
-- * The Skyfire Parachute was a teleport hack. It now only applies the
--   slow-fall aura; the player glides down normally.
-- * Phase 1780 (the Skyfire crew, including Sully) is activated again while
--   "Touching Ground" is in progress, so turning in 31732 visibly updates the
--   phase.
-- * Add a ground Sully at the parachute landing point for turn-in.
-- ============================================================================

-- 1) Parachute: no teleport, just slow fall -----------------------------------
DELETE FROM `smart_scripts` WHERE `entryorguid` = 215682 AND `source_type` = 1;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(215682, 1, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 85, 44795, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Skyfire Parachute - On Gossip Hello - Cast Parachute (slow fall) on invoker');

-- 2) Phase 1780 again while Touching Ground is active -------------------------
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` = 1780 AND `ElseGroup` = 1;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 1780, 0, 0, 1, 8, 0, 31732, 0, 0, 0, 0, 0, '', 'Player has quest Unleash Hell (31732) rewarded'),
(26, 1780, 0, 0, 1, 8, 0, 31733, 0, 0, 1, 0, 0, '', 'Player has not quest Touching Ground (31733) rewarded');

-- 3) Ground Sully at the landing point ---------------------------------------
DELETE FROM `creature` WHERE `guid` = 590000;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `VerifiedBuild`) VALUES
(590000, 54616, 870, 5785, 5853, 1, 1780, 0, 0, 0, -672.305, -1535.07, 3.69223, 4.39005, 120, 0, 0, 0, 0, 0, 0, 55960);
