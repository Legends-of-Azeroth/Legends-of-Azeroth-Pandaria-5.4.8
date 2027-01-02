-- The Wandering Isle: Corsac Fox (53704, 57797) and Mottled Rabbit (54133)
-- 57797 is the alternate Corsac Fox entry; make it wander like 53704 (9 yards).
UPDATE `creature_template` SET `MovementType` = 1 WHERE `entry` = 57797;
UPDATE `creature` SET `MovementType` = 1, `wander_distance` = 9 WHERE `id` = 57797;

-- 53704's faction (2200) is hostile to critter faction 28, so foxes continually kill
-- Mottled Rabbits. The stock 600 second respawn (plus 60 second corpse decay) left
-- whole areas empty; keep the rabbits cycling so the fox hunting behavior can be seen.
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 54133;

-- Several fox spawns were left with the dump default curhealth of 1; use max health instead.
UPDATE `creature` SET `curhealth` = 0 WHERE `id` IN (53704, 57797) AND `curhealth` = 1;
