-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - follow-up
-- ----------------------------------------------------------------------------
-- * Delay Ga'trul's despawn to 6 seconds so his teleport visuals finish.
-- * Bind Rell's creature script; he speaks on arrival from MovementInform.
-- * Restore the post-cutscene Rell (66581) that offers 31736 / 31737.
-- ============================================================================

UPDATE `smart_scripts` SET `action_param1` = 6000
WHERE `entryorguid` = 6639600 AND `source_type` = 9 AND `id` = 4;

UPDATE `creature_template` SET `ScriptName` = 'npc_rell_right_tool' WHERE `entry` = 66407;

DELETE FROM `creature` WHERE `guid` = 600184;
INSERT INTO `creature`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `VerifiedBuild`) VALUES
(600184, 66581, 870, 5785, 5853, 1, 1727, 0, 0, 0, -828.0, -1793.0, 4.5, 1.6, 120, 0, 0, 0, 0, 0, 0, 55960);

DELETE FROM `phase_area` WHERE `AreaId` = 5853 AND `PhaseId` = 1727;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(5853, 1727, 'The Right Tool For The Job - Rell offers the next quests');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` = 1727;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 1727, 0, 0, 0, 8, 0, 31735, 0, 0, 0, 0, 0, '', 'Player has quest The Right Tool For The Job (31735) rewarded'),
(26, 1727, 0, 0, 0, 8, 0, 31736, 0, 0, 1, 0, 0, '', 'Player has not quest Envoy of the Alliance (31736) rewarded');
