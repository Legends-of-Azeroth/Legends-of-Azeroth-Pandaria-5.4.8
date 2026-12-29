-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - Ga'trul exit and Rell turn-in
-- ----------------------------------------------------------------------------
-- * Ga'trul now credits the objective and despawns after his teleport visuals.
-- * The end-of-dock Rell has the questgiver flag, so he can accept the turn-in.
-- ============================================================================

UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` = 66407;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 6639600 AND `source_type` = 9 AND `id` IN (3, 4);
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(6639600, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 33, 66396, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ga''trul - Credit Ga''trul Confronted'),
(6639600, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Ga''trul - Despawn after teleport');
