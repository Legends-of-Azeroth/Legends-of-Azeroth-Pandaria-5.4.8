-- Silverpine Forest, Fenris Keep: No Escape (27099) starts its meeting scene at both doors of the main hall, and Agatha no longer
--   comes back after the quest is abandoned.
-- (a) Area trigger 6230 (south door of the main hall) has the script at_silverpine_no_escape; the north door is trigger 6231, the same box
--     (1.98 x 6.92 x 8 yd) 37 yd away at 983.0 707.6 77.9. A player who walks in from the north never starts the scene.
-- (b) spell_area 83979 (Bond of the Val'kyr) in area 130 is one row: start quest 27097 status 74 (rewarded|incomplete|complete) and end quest
--     27099 status 11 (incomplete|complete|none). Status "none" of 27099 fits again after an abandon, so the next area change gives the
--     bond back and Agatha returns. The row also requires 27097 to be rewarded/incomplete/complete, so a character that has 27099 without
--     the chain loses Agatha at the next area update.
--     Now two rows (any fitting row keeps the aura): while Rise, Forsaken runs (27097 incomplete/complete, 27099 not taken) and while
--     No Escape runs (27099 incomplete/complete, whatever 27097 is). 27099 is auto-accept, so there is no gap in between.
--     Only the rows of area 130 are changed; the rows of areas 172, 235, 927, 1338 and 5369 are left as they are.
-- Source: AreaTrigger.dbc 5.4.8 (6230 at 984.373 670.884 77.87, 6231 at 983.007 707.627 77.915, same box); SpellMgr.cpp
--   SpellArea::IsFitToRequirements (any fitting row keeps the aura); Wowhead comments on quest 27099 (the scene also plays when you
--   leave the room and re-enter; after an abandon the Val'kyr is gone until the quest is taken again from Sylvanas).
-- Rollback:
--   DELETE FROM `areatrigger_scripts` WHERE `entry` = 6231;
--   DELETE FROM `spell_area` WHERE `spell` = 83979 AND `area` = 130;
--   INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
--   (83979, 130, 27097, 27099, 0, 0, 2, 1, 74, 11);

DELETE FROM `spell_area` WHERE `spell` = 83979 AND `area` = 130;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(83979, 130, 27097, 27099, 0, 0, 2, 1, 10, 1),
(83979, 130, 27099, 0, 0, 0, 2, 1, 10, 0);

DELETE FROM `areatrigger_scripts` WHERE `entry` = 6231;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(6231, 'at_silverpine_no_escape');
