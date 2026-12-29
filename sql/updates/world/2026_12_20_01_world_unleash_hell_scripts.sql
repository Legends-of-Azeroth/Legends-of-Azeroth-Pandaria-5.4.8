-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up: bind the C++ scripts
-- ============================================================================

UPDATE `creature_template` SET `ScriptName` = 'npc_skyfire_gyrocopter' WHERE `entry` = 66297;
UPDATE `creature_template` SET `ScriptName` = 'npc_gyrocopter_turret'  WHERE `entry` = 66299;
