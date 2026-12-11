-- The Hinterlands, "Find OOX-09/HL!" (485): after the beacon is handed in, the robot offers "Rescue OOX-09/HL!" (836) in the same window.
-- Before: RewardNextQuest 0 on 485, so the player had to talk to the robot a second time to get 836. The two sister quests have the link (351 -> 648, 25475 -> 25476).
-- Source: Cataclysm 4.3.4 world data (quest_template 485 RewardNextQuest 836) and the 5.4.8 SkyFire data (NextQuestIdChain 836).
-- Rollback: UPDATE `quest_template` SET `RewardNextQuest`=0 WHERE `ID`=485;
UPDATE `quest_template` SET `RewardNextQuest`=836 WHERE `ID`=485;
