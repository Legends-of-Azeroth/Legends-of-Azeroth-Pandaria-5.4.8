-- Resource visual refactor: spell_script_names changes.
-- AuraScripts (priest 77487, shaman 53817, druid 79577) attach to their aura
-- automatically and need no spell_script_names row.

-- Paladin: Glyph of Bladed Judgment. The glyph 115934 applies no aura, so an
-- AuraScript cannot anchor to it. Drive it as a SpellScript on Bladed Judgment.
DELETE FROM `spell_script_names` WHERE `spell_id` = 203782 AND `ScriptName` = 'spell_pal_glyph_of_bladed_judgement';
DELETE FROM `spell_script_names` WHERE `spell_id` = 115934 AND `ScriptName` = 'spell_pal_glyph_of_bladed_judgement';
DELETE FROM `spell_script_names` WHERE `spell_id` = 115936 AND `ScriptName` = 'spell_pal_glyph_of_bladed_judgement';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (115936, 'spell_pal_glyph_of_bladed_judgement');

-- Warlock: drop script bindings for the removed custom driver spells. The
-- ember/fury/soul-shard visuals are now driven from Unit::SetPower core logic.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (117197, 116860, 122736);
