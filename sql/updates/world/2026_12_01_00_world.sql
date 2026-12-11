-- Blackrock Depths (map 230)

-- The doors were saved as a late visitor saw them: open. Closed until their key, lever or event opens them, as in
-- AzerothCore. Left open: ArenaGate04 (161523), Tomb entrance (170576), Giant Doors (157923), Ironfel (164688).
UPDATE `gameobject` SET `state` = 1 WHERE `map` = 230 AND `state` = 0 AND `id` IN
(161522, 161524, 161525,                                              -- Arena gates
170571, 170561, 170570, 170558,                                       -- Bar, Supply Room, East Garrison, Lyceum
170559, 170560, 170577,                                               -- Shadowforge Gates, Tomb exit
170562, 170563, 170565, 170566, 170567, 170568, 170569,               -- Cell Doors
174554, 174555, 174556, 174557, 174558, 174559, 174560, 174561, 174562, 174563, 174564, 174566); -- Relic Coffer Doors

-- The Lyceum's lock (1634) needs no key since Cataclysm, so the locked flag left nothing that opens the door
UPDATE `gameobject_template_addon` SET `flags` = `flags` & ~2 WHERE `entry` = 170558;

-- Ring of Law: the event summons its boss, no permanent Eviscerator and Ok'thor behind the gate
DELETE FROM `creature_addon` WHERE `guid` IN (322265, 327507);
DELETE FROM `creature` WHERE (`guid` = 322265 AND `id` = 9029) OR (`guid` = 327507 AND `id` = 9030);

-- Pyromancer Loregrain, Warder Stilgiss and Verek: no second copy from the old rare pools
DELETE FROM `pool_creature` WHERE `guid` IN (52998, 52999, 53012);
DELETE FROM `creature_addon` WHERE `guid` IN (52998, 52999, 53012);
DELETE FROM `creature` WHERE (`guid` = 52998 AND `id` = 9024) OR (`guid` = 52999 AND `id` = 9041) OR (`guid` = 53012 AND `id` = 9042);

-- Kevin Dawson, Mayara Brightwing, Mountaineer Orfus and Marshal Maxwell stood inside their Horde counterparts.
-- The instance script turns the Horde spawns into them for an Alliance group.
DELETE FROM `creature_addon` WHERE `guid` IN (327477, 327478, 327481, 327482);
DELETE FROM `creature` WHERE (`guid` = 327477 AND `id` = 45888) OR (`guid` = 327478 AND `id` = 45898)
OR (`guid` = 327481 AND `id` = 45899) OR (`guid` = 327482 AND `id` = 45890);

-- Pyromancer Loregrain: Loregrain's Grimoire (quests 28398 and 28458) always drops for those who need it
UPDATE `creature_loot_template` SET `ChanceOrQuestChance` = -100 WHERE `entry` = 9024 AND `item` = 64305;

-- Private Rocknot can be selected
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~33554432 WHERE `entry` = 9503;

-- "%s attempts to run away in fear!" and the like are emotes, not speech
UPDATE `creature_text` SET `Type` = 16 WHERE `Type` IN (12, 14) AND `Text` LIKE '\%s %';
