-- Challenge At The Temple of the Red Crane (31378 Alliance, 31379 Horde) and Trial At The Temple of the White Tiger (31380 Alliance, 31381 Horde)
--   have no quest giver and no quest ender, so they cannot be accepted. Sage Whiteheart 64032 (Alliance) and Sage Lotusbloom 64001 (Horde)
--   start them; Challenge ends at Thelonius 60506, Trial ends at Xuen 60968. All four NPCs are spawned and carry the quest-giver npcflag.
-- Source: Wowhead quest 31378 and 31379 (Start Sage Whiteheart / Sage Lotusbloom, End Thelonius); Warcraft Wiki "Quest:Challenge At The Temple
--   of the Red Crane" and "Quest:Trial At The Temple of the White Tiger" (start Sage Whiteheart, end Thelonius / Xuen, patch 5.0.4).
--   The Trial quests (31380, 31381) rest on the wiki page only.
-- Rollback:
--   DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((64032,31378),(64001,31379),(64032,31380),(64001,31381));
--   DELETE FROM `creature_questender` WHERE (`id`,`quest`) IN ((60506,31378),(60506,31379),(60968,31380),(60968,31381));
DELETE FROM `creature_queststarter` WHERE `quest` IN (31378,31379,31380,31381);
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES (64032,31378),(64001,31379),(64032,31380),(64001,31381);
DELETE FROM `creature_questender` WHERE `quest` IN (31378,31379,31380,31381);
INSERT INTO `creature_questender` (`id`,`quest`) VALUES (60506,31378),(60506,31379),(60968,31380),(60968,31381);
