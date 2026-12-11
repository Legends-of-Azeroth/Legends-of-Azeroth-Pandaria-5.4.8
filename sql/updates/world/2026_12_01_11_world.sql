-- Tanaris, "Rescue OOX-17/TN!" (648): Homing Robot OOX-17/TN (7784) had both a SmartAI (28 rows, 17 waypoints in `waypoints`,
-- creature texts 0-3) and the C++ script npc_OOX17, which takes precedence over SmartAI and reads `script_waypoint` (no rows
-- for this entry), so the escort never walked. Clear the script name so the complete SmartAI runs: quest accept starts the
-- 17-point path, the ambush at its end summons two Scorpid Duneburrowers (7803), their deaths give the quest credit and the
-- robot lifts off; death fails the quest.
-- Rollback: UPDATE `creature_template` SET `ScriptName` = 'npc_OOX17' WHERE `entry` = 7784;
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 7784 AND `ScriptName` = 'npc_OOX17';
