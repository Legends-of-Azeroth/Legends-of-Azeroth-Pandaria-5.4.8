-- Lost Isles (goblin start), "The Fastest Way to His Heart" (25202, female goblin): PrevQuestID is 25184 (Mine Cart ride), so Izzy (38647)
--   offers it right after the cart ride, before the player has done the two quests of Assistant Greely.
--   The male counterpart 25203 already requires 25200. 25200 and 25201 share ExclusiveGroup -25200, so PrevQuestID 25200 needs both.
-- Source: Wow-Pro and ding85.com goblin guides (25202, 25203 and 25204 all follow 25200 and 25201).
-- Rollback: UPDATE `quest_template_addon` SET `PrevQuestID`=25184 WHERE `ID`=25202;
UPDATE `quest_template_addon` SET `PrevQuestID`=25200 WHERE `ID`=25202 AND `PrevQuestID`=25184;
