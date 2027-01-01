-- Wandering Isle, The Way of the Tushui (29414): Aysa Cloudsinger (54567) on the Fu's Pond dock summons
-- her escort (59652) when the quest is accepted, and the escort jumps away to the Cave of Meditation as
-- intended, but the dock Aysa stayed behind (the SmartAI row only summoned 59652 and never despawned
-- itself). Link the summon event to a force despawn of the quest giver.
UPDATE `smart_scripts` SET `link` = 2 WHERE `entryorguid` = 54567 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 54567 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts`
(`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,`event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,`target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,`target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES
(54567,0,2,0,61,0,100,0,0,0,0,0,0,41,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Aysa Cloudsinger - Linked To Id 1 - Despawn');

-- Aysa's Pandaren female models (41667 used by all Wandering Isle versions, 51629 by the SoO version)
-- were flagged male (gender 0) in creature_model_info, so BroadcastText::GetText() picked the empty
-- male column while the sound still played, leaving her spoken lines out of chat.
UPDATE `creature_model_info` SET `gender` = 1 WHERE `modelid` IN (41667, 51629) AND `gender` = 0;

-- Rollback:
-- UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 54567 AND `source_type` = 0 AND `id` = 1;
-- DELETE FROM `smart_scripts` WHERE `entryorguid` = 54567 AND `source_type` = 0 AND `id` = 2;
-- UPDATE `creature_model_info` SET `gender` = 0 WHERE `modelid` IN (41667, 51629);
