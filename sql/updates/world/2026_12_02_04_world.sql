-- Burning Steppes, Kodocaller chains: AllowableRaces on the six quests that have none.
-- Alliance: 28239 "Into the Black Tooth Hovel" (Keeshan 48109), 28245 "Grunt Work", 28246 and 28252.
-- Horde: 28433 "Grunt Work" and 28435 "The Kodocaller's Horn".
-- Before: AllowableRaces 0, so the quests are open to both factions, while their neighbours carry the faction mask
--         (28253 Alliance 18875469; 28432, 28434 and 28436 Horde 33555378).
-- Source: Cataclysm 4.3.4 world data (AllowableRaces 2098253 Alliance, 946 Horde, same quest texts); the masks used here are the 5.4.8 ones
--         of the neighbouring quests in this database (the 4.3.4 masks plus the pandaren bit).
-- Rollback: UPDATE `quest_template` SET `AllowableRaces`=0 WHERE `ID` IN (28239,28245,28246,28252,28433,28435);
UPDATE `quest_template` SET `AllowableRaces`=18875469 WHERE `ID` IN (28239,28245,28246,28252) AND `AllowableRaces`=0;
UPDATE `quest_template` SET `AllowableRaces`=33555378 WHERE `ID` IN (28433,28435) AND `AllowableRaces`=0;
