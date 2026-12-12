-- Mage: bind the ported/fixed spell scripts to their spells (idempotent).
-- These scripts are registered in AddSC_mage_spell_scripts(); this ensures they
-- are attached to the correct spells even if the base world.sql lacks the rows.

-- 118 + Polymorph variants -> spell_mage_polymorph (glyph of polymorph DoT removal + glyph models)
DELETE FROM `spell_script_names` WHERE `spell_id` IN (118, 12979, 12980, 12981, 12982, 12983, 12984) AND `ScriptName` = 'spell_mage_polymorph';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(118,   'spell_mage_polymorph'),
(12979, 'spell_mage_polymorph'),
(12980, 'spell_mage_polymorph'),
(12981, 'spell_mage_polymorph'),
(12982, 'spell_mage_polymorph'),
(12983, 'spell_mage_polymorph'),
(12984, 'spell_mage_polymorph');

-- 33395 Water Elemental Freeze -> spell_mage_water_elemental_freeze (grants FoF to summoner)
DELETE FROM `spell_script_names` WHERE `spell_id` = 33395 AND `ScriptName` = 'spell_mage_water_elemental_freeze';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (33395, 'spell_mage_water_elemental_freeze');

-- 44457 Living Bomb -> spell_mage_living_bomb (fixed 10% explosion, no 10x multiplier)
DELETE FROM `spell_script_names` WHERE `spell_id` = 44457 AND `ScriptName` = 'spell_mage_living_bomb';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (44457, 'spell_mage_living_bomb');

-- 30455 Ice Lance -> spell_mage_ice_lance (x4 vs frozen, FoF +25%)
DELETE FROM `spell_script_names` WHERE `spell_id` = 30455 AND `ScriptName` = 'spell_mage_ice_lance';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (30455, 'spell_mage_ice_lance');

-- 113724 Ring of Frost -> spell_mage_ring_of_frost (summon existence check)
DELETE FROM `spell_script_names` WHERE `spell_id` = 113724 AND `ScriptName` = 'spell_mage_ring_of_frost';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (113724, 'spell_mage_ring_of_frost');

-- 11113 Blast Wave -> spell_mage_blast_wave (Improved Flamestrike: chance to cast Flame Strike at blast location)
DELETE FROM `spell_script_names` WHERE `spell_id` = 11113 AND `ScriptName` = 'spell_mage_blast_wave';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (11113, 'spell_mage_blast_wave');

-- 44461 Living Bomb explosion -> spell_mage_living_bomb_explosion (prioritize original target + up to 3 others)
DELETE FROM `spell_script_names` WHERE `spell_id` = 44461 AND `ScriptName` = 'spell_mage_living_bomb_explosion';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (44461, 'spell_mage_living_bomb_explosion');

-- 30451 Arcane Blast -> spell_mage_arcane_blast (+50% damage per Arcane Charge)
DELETE FROM `spell_script_names` WHERE `spell_id` = 30451 AND `ScriptName` = 'spell_mage_arcane_blast';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (30451, 'spell_mage_arcane_blast');

-- 44425 Arcane Barrage -> spell_mage_arcane_barrage (+50% damage per charge, non-primary targets 50%)
DELETE FROM `spell_script_names` WHERE `spell_id` = 44425 AND `ScriptName` = 'spell_mage_arcane_barrage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (44425, 'spell_mage_arcane_barrage');
