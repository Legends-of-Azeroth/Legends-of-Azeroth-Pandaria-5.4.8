-- Bind the Bloodthirst spell script to Bloodthirst (23881).
-- spell_warr_bloodthirst is a SpellScriptLoader registered in
-- AddSC_warrior_spell_scripts() in src/server/scripts/Spells/spell_warrior.cpp.
-- Its HandleOnHit casts the Bloodthirst heal (117313) on a damaging hit and,
-- while the Bloodsurge talent (46915) is active, rolls a 20% chance to cast the
-- Bloodsurge effect (46916). That effect makes the next 3 Wild Strikes free and
-- reduces their GCD to 1 second (MoP Fury mechanic).
DELETE FROM `spell_script_names` WHERE `spell_id` = 23881 AND `ScriptName` = 'spell_warr_bloodthirst';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (23881, 'spell_warr_bloodthirst');
