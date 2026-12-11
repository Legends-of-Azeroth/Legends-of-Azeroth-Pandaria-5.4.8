--
-- MoP 5.4.0 smart heal: heal the 6 most injured friendly targets (minor guardians excluded).
DELETE FROM `spell_script_names` WHERE `spell_id` = 119952;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (119952, 'spell_pal_arcing_light_heal');
DELETE FROM `spell_script_names` WHERE `spell_id` = 82327;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (82327, 'spell_pal_holy_radiance');
