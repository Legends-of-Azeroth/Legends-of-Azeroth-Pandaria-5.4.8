-- Ghostlands, "The Forsaken" (9327 blood elf, 9329 other Horde races), Arcanist Vandril at Tranquillien.
--
-- 1) Once per player. Both quests were open to every Horde race and had no exclusive group, so Vandril offered both versions and
--    High Executor Mavren showed two hand-ins. 9327 is the blood elf version (race 10), 9329 the version for the other Horde races.
--    AllowableRaces 9327 = 512 (blood elf). AllowableRaces 9329 = 33554866 = orc 2 + undead 16 + tauren 32 + troll 128 + goblin 256
--    + Horde pandaren 33554432, as in ChrRaces.dbc. ExclusiveGroup 9327 on both: taking or finishing one blocks the other.
--    Before: AllowableRaces 33555378 and ExclusiveGroup 0 on both.
--
-- 2) Not behind the Warchief's Command breadcrumb. Both quests require "Warchief's Command: Ghostlands!" (28560) to be rewarded. 28560
--    is the optional breadcrumb from the Warchief's Command Board in Silvermoon that sends the player to Vandril, so a player who walked to
--    Tranquillien without using the board was never offered "The Forsaken" and the chain behind it (NextQuestID 9758) stayed closed.
--    Before: PrevQuestID 28560 on both.
--
-- Source: Cataclysm 4.3.4 world data (quest_template_addon: PrevQuestID 0 on 9327 and 9329, ExclusiveGroup 9327 on both, AllowableRaces
--    512 and 434; 4.3.4 has no pandaren, so the Horde pandaren bit is added); Wowhead (MoP Classic) quest 9327 "Race: Blood Elf", quest
--    9329 without a race label; Wowhead quest 28560: starts at the Warchief's Command Board, ends at Arcanist Vandril, and can no longer be
--    taken once "The Forsaken" is done, which makes it a breadcrumb and not a requirement.
-- Rollback: UPDATE `quest_template` SET `AllowableRaces`=33555378 WHERE `ID` IN (9327,9329);
--           UPDATE `quest_template_addon` SET `ExclusiveGroup`=0 WHERE `ID` IN (9327,9329);
--           UPDATE `quest_template_addon` SET `PrevQuestID`=28560 WHERE `ID` IN (9327,9329);
UPDATE `quest_template` SET `AllowableRaces`=512 WHERE `ID`=9327;
UPDATE `quest_template` SET `AllowableRaces`=33554866 WHERE `ID`=9329;
UPDATE `quest_template_addon` SET `ExclusiveGroup`=9327 WHERE `ID` IN (9327,9329);
UPDATE `quest_template_addon` SET `PrevQuestID`=0 WHERE `ID` IN (9327,9329) AND `PrevQuestID`=28560;
