-- Kezan: four goblin-only quests are offered to every race.
-- Fourth and Goal (24503, 28414) and The Keys to the Hot Rod (28606, 28607) have no Goblin-only race mask, so other races are offered them;
--   the neighbouring Kezan quests (24488, 24502) already carry 256. Before: 24503=33555378, 28414=768, 28606=0, 28607=33555378.
-- Source: Wowhead quest 24503, 28414, 28606, 28607 (Race: Goblin); Warcraft Wiki "Quest:Fourth and Goal" and "Quest:The Keys to the Hot Rod"
--   (Race Goblin, patch 4.0.3a).
-- Rollback:
--   UPDATE `quest_template` SET `AllowableRaces`=33555378 WHERE `ID` IN (24503,28607);
--   UPDATE `quest_template` SET `AllowableRaces`=768 WHERE `ID`=28414;
--   UPDATE `quest_template` SET `AllowableRaces`=0 WHERE `ID`=28606;
UPDATE `quest_template` SET `AllowableRaces`=256 WHERE `ID` IN (24503,28414,28606,28607);
