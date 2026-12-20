-- Use the pilgrim's existing SmartAI escort route for The Road to Falcon Watch (9375).
UPDATE `creature_template`
SET `ScriptName` = ''
WHERE `entry` = 16993 AND `AIName` = 'SmartAI' AND `ScriptName` = 'npc_wounded_blood_elf';
