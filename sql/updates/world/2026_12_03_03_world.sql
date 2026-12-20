-- Wandering Isle, Huojin Monk 65558 (starter of Balanced Perspective 29784, turn-in of 29779/29780/29781): his only spawn
--   (guid 563690, map 860, 1134.48 4154.32 190.60) has spawnMask 0, so he never spawns and the quest can only be started by Ji Firepaw.
--   Map 860 is open world (spawnMask 1 like every other spawn at the dock); no phase, condition or event row hides him.
-- Source: Wowhead MoP Classic quest 29784 (Start: Huojin Monk, End: Aysa Cloudsinger) and npc 65558 (Starts 29784, Ends 29779/29780/29781).
-- Rollback: UPDATE `creature` SET `spawnMask`=0 WHERE `guid`=563690 AND `id`=65558;
UPDATE `creature` SET `spawnMask`=1 WHERE `guid`=563690 AND `id`=65558 AND `spawnMask`=0;
