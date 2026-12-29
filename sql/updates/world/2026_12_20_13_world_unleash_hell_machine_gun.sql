-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 13
-- ----------------------------------------------------------------------------
-- Restore the turret's machine gun. The round now always receives a valid
-- impact destination (core fix in Spell::SelectImplicitCasterDestTargets), so
-- it no longer fails and leaves the vehicle's spells unusable.
-- ============================================================================

UPDATE `creature_template` SET `spell1` = 130630 WHERE `entry` = 66299;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(130629, 'spell_skyfire_machine_gun');
