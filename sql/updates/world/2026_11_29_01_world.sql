-- Krasarang Wilds, Horde Landfall dailies (Domination Point and Oregrind's Dig): four fixes in one file.

-- 1) Bixy Buzzsaw (67554) cannot give "Bug Off!" (32236): she has faction 14 and no spawn.
-- Before: creature_template 67554 faction 14 (hostile), no row in creature; her queststarter and questender rows for 32236 exist.
-- After: faction 1801 (the faction of the Horde NPCs around her) and one spawn at Oregrind's Dig in the default phase.
-- Source: Wowhead MoP Classic npc 67554 (starts and ends Bug Off!); 7.3.5 LegionCore world data: creature_template 67554
--         faction 1801, npcflag 2, and her spawn at these coordinates in the default phase.
-- Rollback: UPDATE `creature_template` SET `faction` = 14 WHERE `entry` = 67554;
--           DELETE FROM `creature` WHERE `guid` = 5320012;
UPDATE `creature_template` SET `faction` = 1801 WHERE `entry` = 67554;
DELETE FROM `creature` WHERE `guid` = 5320012;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`) VALUES
(5320012, 67554, 870, 6134, 6371, 1, 1, 0, 0, -1998.51, 1764.24, 2.59905, 3.2572, 300, 0, 0);

-- 2) "Bug Off!" (32236) cannot be completed.
-- Before: the 20 Agitated Shale Spiders (67759, guids 580464-580483) are in phase 4, the sprayer spell 135224 (item 93026)
--         has no target restriction, and nothing reacts to the spray: no credit for "Agitated Shale Spiders sprayed"
--         (Depleted Bug-Bot X90, 67641) and no Shale Shards (68653) to kill for the second objective.
-- After: the spiders are in the default phase, 135224 can only hit an Agitated Shale Spider, and a sprayed spider gives the
--        67641 credit to the caster and casts Adverse Reaction (135227 -> Summon Shale Shards 135226) three times.
-- Source: SkyFire 5.4.8 and 7.3.5 LegionCore world data have these spawns at the same positions in the default phase;
--         LegionCore has the implicit target condition on 135224 for creature 67759; 5.4.8 SpellEffect.dbc: 135224 is a
--         dummy effect, 135227 triggers 135226, 135226 summons 68653 for 120 s. Three shards per spray: a video of the
--         5.1 quest shows three per spray (the objectives ask for 5 sprays and 12 shards).
--         The spray-to-credit link (67641) is derived from the objective list; there is no reference script for it.
-- Rollback: UPDATE `creature` SET `phaseMask` = 4 WHERE `id` = 67759 AND `guid` BETWEEN 580464 AND 580483;
--           DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 135224;
--           DELETE FROM `smart_scripts` WHERE `entryorguid` = 67759 AND `source_type` = 0;
--           UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 67759;
UPDATE `creature` SET `phaseMask` = 1 WHERE `id` = 67759 AND `guid` BETWEEN 580464 AND 580483;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 135224;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 135224, 0, 0, 31, 0, 3, 67759, 0, 0, 0, 0, '', 'Handy-Dandy Bug Off Sprayer targets Agitated Shale Spider');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 67759;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 67759 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(67759, 0, 0, 1, 8, 0, 100, 0, 135224, 0, 0, 0, 0, 33, 67641, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Agitated Shale Spider - On Spellhit (Handy-Dandy Bug Off Sprayer) - Quest Credit (Depleted Bug-Bot X90)'),
(67759, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 135227, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Agitated Shale Spider - Linked - Cast Adverse Reaction'),
(67759, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 135227, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Agitated Shale Spider - Linked - Cast Adverse Reaction'),
(67759, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 135227, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Agitated Shale Spider - Linked - Cast Adverse Reaction');

-- 3) "Stacked!" (32139) stays at 0/9: using a Domination Point Lumber (GO 216177) casts 133818, which is only a dummy
--    effect, so nothing gives the "Stack 'Em High!" credit (67909).
-- Before: gameobject_template 216177 AIName '', no smart_scripts rows.
-- After: SmartGameObjectAI with one row: on state change to active, kill credit 67909 for the player who used the plank.
-- Source: 7.3.5 LegionCore world data: gameobject_template 216177 AIName SmartGameObjectAI and this smart_scripts row.
-- Rollback: DELETE FROM `smart_scripts` WHERE `entryorguid` = 216177 AND `source_type` = 1;
--           UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 216177;
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 216177;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 216177 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(216177, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 33, 67909, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Domination Point Lumber - On GO State Change - Kill Credit');

-- 4) Blood Guard Gro'tash (67880) never offers "Flash! Aaaaaahhhh!" (32235): the chain direction is inverted.
-- Before: 32235 has PrevQuestID 32128 (Another One Bites the Dust) and 32128 has NextQuestID 32235.
-- After: both links removed. RewardNextQuest 32235 -> 32128 in quest_template is not touched, so handing in 32235 still
--        offers 32128.
-- Source: SkyFire 5.4.8 and 7.3.5 LegionCore world data: 32235 has no previous quest and leads to 32128;
--         Wowhead MoP Classic lists the series as Flash! Aaaaaahhhh! first, then Another One Bites the Dust.
-- Rollback: UPDATE `quest_template_addon` SET `PrevQuestID` = 32128 WHERE `ID` = 32235;
--           UPDATE `quest_template_addon` SET `NextQuestID` = 32235 WHERE `ID` = 32128;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 32235 AND `PrevQuestID` = 32128;
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` = 32128 AND `NextQuestID` = 32235;
