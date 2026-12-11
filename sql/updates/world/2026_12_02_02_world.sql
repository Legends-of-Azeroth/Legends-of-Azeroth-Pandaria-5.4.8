-- Isle of Thunder camp and Pandaren spirits: friendly faction instead of the all-hostile monster faction 14.
-- Entries: 68370 Lor'themar Theron (Isle of Thunder camp), 68384 Aenea <Blood Knight> and 68431 Blood Knight (his escort, same camp),
--          68462 Flowing, 68463 Burning and 68465 Thundering Pandaren Spirit (quest givers, npcflag 2).
-- Before: faction 14 on all six, so the quest givers could not be used by players and the Blood Knights attacked Horde players next to the
--         friendly Lor'themar.
-- Source: 5.4.8 client FactionTemplate 35 (friendly to all; 14 is the all-hostile monster template); Legion 7.3.5 world data creature_template
--         faction 35 for these entries; SkyFire 5.4.8 data faction 35 for the Pandaren spirits.
-- Rollback: UPDATE `creature_template` SET `faction`=14 WHERE `entry` IN (68370,68384,68431,68462,68463,68465);
UPDATE `creature_template` SET `faction`=35 WHERE `entry` IN (68370,68384,68431,68462,68463,68465) AND `faction`=14;
