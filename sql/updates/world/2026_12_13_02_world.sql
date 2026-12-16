-- Dread Wastes NPC fixes (Evie/Han/Kypari)

-- Evie Stormstout (31077): meet Chen and listen to his eulogy.
UPDATE `creature_template` SET `ScriptName`='npc_chen_evie_eulogy'
WHERE `entry`=67138 AND `AIName`='' AND `ScriptName`='';

-- Han Stormstout (31078): enable explicit inspection and objective credit.
UPDATE `creature_template` SET `npcflag`=`npcflag`|1, `ScriptName`='npc_han_stormstout_questAI'
WHERE `entry`=62776 AND `AIName`='' AND `ScriptName` IN ('','npc_han_stormstout_questAI');

-- Kypari Zar (31022): bind the Sonar Tower and the quest's summoned Korven.
-- Entry 63328 is unused in this DB (0 spawns), so renaming it to the summoned
-- Korven the Prime does not disturb any live spawn.
START TRANSACTION;
UPDATE gameobject_template SET ScriptName = 'go_kypari_zar_sonar_towerAI' WHERE entry = 212933;
UPDATE creature_template SET AIName = '', ScriptName = 'npc_korven_kypari_zarAI',
    name = 'Korven the Prime' WHERE entry = 63328;
COMMIT;

-- Korven the Prime (63328): creature_text referencing existing broadcast_text 62720-62723.
-- GroupID 0: 3 lines spoken when Korven begins examining the tree.
-- GroupID 1: 1 line spoken when the examination is complete.
DELETE FROM creature_text WHERE CreatureID = 63328;
INSERT INTO creature_text (CreatureID, GroupID, ID, Text, Type, Language, Probability, Emote, Duration, Sound, SoundType, BroadcastTextId, TextRange, comment) VALUES
(63328, 0, 0, 'Yes, it is true! This IS Kypari Zar!', 15, 0, 100, 0, 0, 0, 0, 62720, 0, 'Korven the Prime - identifies the tree (whisper)'),
(63328, 0, 1, 'But why do I sense no life emanating from within? Why do I sense no amber sap running through its veins?', 15, 0, 100, 0, 0, 0, 0, 62721, 0, 'Korven the Prime - senses no life (whisper)'),
(63328, 0, 2, 'I must examine the tree. Guard me while I perform this task, Wakener!', 15, 0, 100, 0, 0, 0, 0, 62722, 0, 'Korven the Prime - begins examination (whisper)'),
(63328, 1, 0, 'It is done. Kypari Zar... cries out in unbearable agony.', 15, 0, 100, 0, 0, 0, 0, 62723, 0, 'Korven the Prime - examination complete (whisper)');
