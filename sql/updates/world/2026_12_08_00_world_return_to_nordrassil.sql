-- After Through the Dream, Alysra offers Return to Nordrassil in the Emerald Dream.
-- Accepting it removes the phase aura so the player can report to Ysera.
UPDATE `quest_template_addon`
SET `PrevQuestID` = 25325
WHERE `ID` = 25578 AND `PrevQuestID` = 25663;
