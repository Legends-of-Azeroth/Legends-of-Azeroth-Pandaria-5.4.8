-- Wandering Isle, The Way of the Tushui (29414): the cave Aysa Cloudsinger (59642) still had the old
-- ScriptName 'npc_aysa', but the Wandering Island script refactor replaced that CreatureScript with
-- the registered AI script 'npc_aysaAI'. The server logged "ScriptName 'npc_aysa' exists in database,
-- but no core script found!", so the cave Aysa had no AI and the meditation event never started.
-- Point her at the existing AI script; the event then starts automatically when a player on 29414
-- enters the Cave of Meditation, as in retail (no gossip option is needed).
UPDATE `creature_template` SET `ScriptName` = 'npc_aysaAI' WHERE `entry` = 59642 AND `ScriptName` = 'npc_aysa';

-- Rollback:
-- UPDATE `creature_template` SET `ScriptName` = 'npc_aysa' WHERE `entry` = 59642 AND `ScriptName` = 'npc_aysaAI';
