
-- 596 Prayer of Healing / 2060 Greater Heal / 2061 Flash Heal -> Inner Focus consumption
DELETE FROM `spell_script_names` WHERE `spell_id` IN (596, 2060, 2061) AND `ScriptName` IN ('spell_pri_prayer_of_healing', 'spell_pri_greater_heal', 'spell_pri_flash_heal');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(596,  'spell_pri_prayer_of_healing'),
(2060, 'spell_pri_greater_heal'),
(2061, 'spell_pri_flash_heal');
