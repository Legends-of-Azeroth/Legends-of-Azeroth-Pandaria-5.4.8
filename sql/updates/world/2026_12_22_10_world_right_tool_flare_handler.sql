-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - flaregun handler
-- ----------------------------------------------------------------------------
-- Bind the C++ flaregun script that invokes the barricade bunny's retail
-- SmartAI SPELLHIT event (credit + explosion) and swaps the barricade visual.
-- ============================================================================

DELETE FROM `spell_script_names` WHERE `spell_id` = 130546;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(130546, 'spell_sully_flaregun');
