-- Lost Isles (goblin start): "Release the Valves" (25204) is the follow-up of both "Shredder Shutdown" (25200)
-- and "The Ultimate Footbomb Uniform" (25201), which Assistant Greely (38124) offers together.
-- Only 25200 has NextQuestID 25204 and both quests have ExclusiveGroup 0, so 25204 is offered as soon as 25200 is turned in,
-- and 25201 has no follow-up at all.
-- A negative exclusive group makes every quest of the group a requirement for the NextQuestID quest.
-- Before: ExclusiveGroup 0 on 25200 and 25201, NextQuestID 0 on 25201. After: ExclusiveGroup -25200 on both, NextQuestID 25204 on 25201.
-- Source: Cataclysm 4.3.4 world data (25201 has ExclusiveGroup -25200 and NextQuestID 25204); 7.3.5 LegionCore world data
--         (25200 and 25201 both have ExclusiveGroup -25200 and NextQuestID 25204).
-- Rollback: UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` IN (25200, 25201);
--           UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` = 25201;
UPDATE `quest_template_addon` SET `ExclusiveGroup` = -25200 WHERE `ID` IN (25200, 25201);
UPDATE `quest_template_addon` SET `NextQuestID` = 25204 WHERE `ID` = 25201;
