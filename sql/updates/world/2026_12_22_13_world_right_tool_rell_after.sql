-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - Rell after Ga'trul
-- ----------------------------------------------------------------------------
-- Rell runs in after Ga'trul teleports away and says his line before turn-in.
-- The Naval Finale cutscene remains the quest's RewardDisplaySpell (131014),
-- so it plays on turn-in.
-- ============================================================================

DELETE FROM `creature_text` WHERE `CreatureID` = 66407 AND `GroupID` = 0;
INSERT INTO `creature_text`
(`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(66407, 0, 0, 'A warlock! He couldn''t have ported far - there must be another base.', 12, 0, 100, 0, 0, 0, 0, 67593, 0, 'q31735 - Rell after Ga''trul');

UPDATE `quest_template_addon` SET `ScriptName` = 'quest_right_tool_for_the_job' WHERE `ID` = 31735;
