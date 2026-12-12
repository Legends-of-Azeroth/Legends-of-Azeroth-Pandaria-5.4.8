-- Druid: Rake AP scaling, Might of Ursoc, Killer Instinct form handling
DELETE FROM `spell_script_names` WHERE `spell_id` = 1822 AND `ScriptName` = 'spell_dru_rake';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (1822, 'spell_dru_rake');

DELETE FROM `spell_script_names` WHERE `spell_id` = 106922 AND `ScriptName` = 'spell_dru_might_of_ursoc';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (106922, 'spell_dru_might_of_ursoc');

DELETE FROM `spell_script_names` WHERE `spell_id` = 5487 AND `ScriptName` = 'spell_dru_killer_instinct_bear';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (5487, 'spell_dru_killer_instinct_bear');

DELETE FROM `spell_script_names` WHERE `spell_id` = 768 AND `ScriptName` = 'spell_dru_killer_instinct_cat';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (768, 'spell_dru_killer_instinct_cat');
