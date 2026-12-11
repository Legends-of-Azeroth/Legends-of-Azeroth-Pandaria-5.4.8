-- The Jade Forest, "Road Rations" (29885, Rell Nightwind 66949): the prerequisite is the visible quest "Jailbreak" (29562).
-- Before: PrevQuestID 29884, the tracking quest "Tracking Event: Spies Leave". It has no starter, no ender and no script, condition or
--         area trigger that grants or completes it, so 29885 could never be offered.
-- Source: Wowhead quest 29885 (5.1.0 comment: "This quest becomes available after completing Jailbreak") and quest 29883, which shows the
--         same prerequisite; 29884 is a tracking quest that is never a visible step. NextQuestID 32356 and the row of 29884 are left unchanged.
-- Rollback: UPDATE `quest_template_addon` SET `PrevQuestID`=29884 WHERE `ID`=29885;
UPDATE `quest_template_addon` SET `PrevQuestID`=29562 WHERE `ID`=29885 AND `PrevQuestID` IN (29884,29562);
