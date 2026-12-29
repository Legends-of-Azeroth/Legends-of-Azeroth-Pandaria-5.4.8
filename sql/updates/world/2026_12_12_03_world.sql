-- Death Knight: Icebound Fortitude (48792) + Rune Tap Party (59754)
DELETE FROM `spell_script_names` WHERE `spell_id` IN (48792, 59754) AND `ScriptName` IN ('spell_dk_icebound_fortitude', 'spell_dk_rune_tap_party');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(48792, 'spell_dk_icebound_fortitude'),
(59754, 'spell_dk_rune_tap_party');
