-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 12
-- ----------------------------------------------------------------------------
-- Remove Full Autofire (130630) from the turret. Using it was leaving the
-- vehicle's other abilities unusable, and the turret UI is only supposed to
-- offer Torpedo Rocket.
-- ============================================================================

UPDATE `creature_template` SET `spell1` = 0 WHERE `entry` = 66299;
DELETE FROM `spell_script_names` WHERE `spell_id` = 130629;
