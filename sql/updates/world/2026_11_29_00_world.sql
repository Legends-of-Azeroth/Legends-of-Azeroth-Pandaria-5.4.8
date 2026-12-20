-- Lost Isles (goblin start): "Light at the End of the Tunnel" (25125) is the follow-up of both "Morale Boost" (25122)
-- and "Throw It On the Ground!" (25123), which Assistant Greely's minion (39199) offers together.
-- Both quests have NextQuestID 25125 but ExclusiveGroup 0, so 25125 is offered as soon as either one is turned in.
-- A negative exclusive group makes every quest of the group a requirement for the NextQuestID quest.
-- Before: ExclusiveGroup 0 on 25122 and 25123. After: ExclusiveGroup -25122 on both.
-- Source: Wowhead Cataclysm Classic quest series of 25125 (step 1: Morale Boost and Throw It On the Ground!,
--         step 2: Light at the End of the Tunnel); the 7.3.5 LegionCore world data has ExclusiveGroup -25122 on both.
-- Rollback: UPDATE `quest_template_addon` SET `ExclusiveGroup` = 0 WHERE `ID` IN (25122, 25123);
UPDATE `quest_template_addon` SET `ExclusiveGroup` = -25122 WHERE `ID` IN (25122, 25123);
