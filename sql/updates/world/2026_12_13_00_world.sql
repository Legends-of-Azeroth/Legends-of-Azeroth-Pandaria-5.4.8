
-- Glyph of Bladed Judgment: re-anchor the AuraScript from the custom driver
-- spell 203782 to the real glyph spell 115934 (taught by glyph 989).
DELETE FROM `spell_script_names` WHERE `spell_id` = 203782 AND `ScriptName` = 'spell_pal_glyph_of_bladed_judgement';
DELETE FROM `spell_script_names` WHERE `spell_id` = 115934 AND `ScriptName` = 'spell_pal_glyph_of_bladed_judgement';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (115934, 'spell_pal_glyph_of_bladed_judgement');

-- Warlock: drop script bindings for the removed custom driver spells. The
-- verdant sphere visual is now driven directly from the 56241 glyph aura.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (117197, 116860, 122736);

-- Druid: anchor the solar/lunar eclipse marker toggle to the real Eclipse
-- Mastery Driver Passive aura 79577 (was hardcoded in Unit core).
DELETE FROM `spell_script_names` WHERE `spell_id` = 79577 AND `ScriptName` = 'spell_dru_eclipse_mastery_driver';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (79577, 'spell_dru_eclipse_mastery_driver');
