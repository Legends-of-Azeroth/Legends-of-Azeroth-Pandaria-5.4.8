-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 9
-- ----------------------------------------------------------------------------
-- * Pause the attack run over the Bladefist Reaper (nodes ~81-100) and the
--   Stygian Scar (nodes ~111-126) so the player can bomb them.
-- * Bind the Torpedo Rocket impact script that sets the ship on fire and
--   credits the ship objective when its explosives are hit.
-- ============================================================================

UPDATE `waypoint_data` SET `delay` = 12000 WHERE `id` = 3173201 AND `point` IN (81, 111);
UPDATE `waypoint_data` SET `delay` = 6000  WHERE `id` = 3173201 AND `point` IN (90, 120);

DELETE FROM `spell_script_names` WHERE `spell_id` = 130721;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(130721, 'spell_skyfire_torpedo');
