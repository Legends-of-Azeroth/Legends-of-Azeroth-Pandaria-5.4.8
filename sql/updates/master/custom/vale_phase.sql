-- ============================================================================
-- Original (pre-5.4) Vale of Eternal Blossoms
-- ----------------------------------------------------------------------------
-- Adds the server-side half of the Vale restoration:
--   * terrain swap phase 3402 -> map 2000 (the client patch supplies map 2000)
--   * a hidden per-character marker quest (900001) used as persistent state
--   * Chromie's gossip menu options and conditions
--   * phase separation for the 5.4-only Vale spawns
--   * the pre-5.4 Golden Pagoda Golden Lotus quest hub (phase 3402 only)
--
-- The client MPQs and the patched Map.dbc/Phase.dbc are generated from the
-- player's own 5.4.8 client by contrib/vale-patch-builder. No Blizzard data is
-- stored in this repository.
--
-- Phase 3402 = restored Vale (terrain swap map 2000)
-- Phase 3403 = destroyed / default 5.4 Vale
--
-- The phases are applied directly to the character by the core
-- (Player::ApplyValePhase), not by phase_area, so leaving the Vale does not
-- reset the player's choice.
-- ============================================================================

-- Terrain swap ---------------------------------------------------------------
DELETE FROM `terrain_phase_info` WHERE `Id` = 3402;
INSERT INTO `terrain_phase_info` (`Id`, `TerrainSwapMap`, `Comment`) VALUES
(3402, 2000, 'Vale of Eternal Blossoms - original terrain (pre-5.4)');

-- The old area-phase rows were removed in favour of the per-player application.
DELETE FROM `phase_area` WHERE `AreaId` = 5840 AND `PhaseId` IN (3402, 3403);

-- Hidden marker quest --------------------------------------------------------
INSERT IGNORE INTO `quest_template`
    (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`,
     `SuggestedGroupNum`, `Flags`, `FlagsEx`, `RewardNextQuest`, `RewardXPDifficulty`,
     `RewardMoney`, `RewardBonusMoney`, `RewardDisplaySpell`, `RewardSpell`,
     `RewardHonor`, `RewardKillHonor`, `LogTitle`, `LogDescription`,
     `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `VerifiedBuild`)
VALUES
    (900001, 0, 1, 1, 0, 0,
     0, 0, 0, 0, 0,
     0, 0, 0, 0,
     0, 0, 'Vale of Eternal Blossoms (Restored)', '',
     '', '', '', 18414);

INSERT IGNORE INTO `quest_template_addon` (`ID`) VALUES (900001);

-- Old area-phase conditions (no longer used).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26
    AND `SourceGroup` IN (3402, 3403);

-- The 5.4 sha-outbreak event (phase 1960, quest 32316) must not appear in the
-- restored Vale. This row is ANDed with the existing quest condition.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26
    AND `SourceGroup` = 1960
    AND `ConditionTypeOrReference` = 8
    AND `ConditionValue1` = 900001;
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
     `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
     `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
    (26, 1960, 0, 0, 0, 8, 0, 900001, 0, 1, 0, 0, 0, '',
     '5.4 sha event only in the destroyed Vale');

-- Chromie gossip -------------------------------------------------------------
-- Replace the two options on menu 15958 so the action ids are present even if
-- the base database already had a placeholder option.
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 15958 AND `OptionID` IN (0, 1);
INSERT INTO `gossip_menu_option`
    (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`,
     `OptionType`, `OptionNpcflag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`,
     `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`)
VALUES
    (15958, 0, 0, 'Show me the Vale as it was before the Horde came.', 0,
     1, 1, 1001, 0, 0, 0, NULL, 0, 18414),
    (15958, 1, 0, 'Show me the Vale as it is now, scarred by the Horde.', 0,
     1, 1, 1002, 0, 0, 0, NULL, 0, 18414);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15
    AND `SourceGroup` = 15958;
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
     `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
     `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
    (15, 15958, 0, 0, 0, 8, 0, 900001, 0, 1, 0, 0, 0, '',
     'Show restore option while the Vale is destroyed'),
    (15, 15958, 1, 0, 0, 8, 0, 900001, 0, 1, 1, 0, 0, '',
     'Show destroy option while the Vale is restored');

UPDATE `creature_template` SET `ScriptName` = 'npc_vale_chromie'
WHERE `entry` = 73691;

-- 5.4-only creature spawns -> destroyed phase --------------------------------
UPDATE `creature` SET `phaseid` = 3403
WHERE `map` = 870 AND `zoneId` = 5840
  AND `id` IN (72279, 72280, 63101);

-- 5.4-only gameobjects -> destroyed phase ------------------------------------
UPDATE `gameobject` SET `phaseid` = 3403
WHERE `map` = 870 AND `zoneId` = 5840
  AND `areaId` = 6751;

UPDATE `gameobject` SET `phaseid` = 3403
WHERE `map` = 870 AND `zoneId` = 5840
  AND `id` IN (
      221446, 221447, 221620, 221676, 221677, 221678, 221679,
      222679, 222680, 222681, 222682, 222683, 222809, 222810, 222811,
      223007, 223008, 223009, 223010, 223011, 223012, 223013, 223014,
      223015, 223016, 223017, 223018, 223190, 223191, 223214);

-- Restored-phase (pre-5.4) Golden Pagoda quest hub ---------------------------
-- The 5.4 destruction removed the Golden Pagoda and its Golden Lotus camp.
-- The creature templates still exist in the 5.4 database, but their spawns
-- were deleted. Recreated at the original quest-giver position (the quest POI
-- for 30307/30633/31136/30646 is 1212,1046).
DELETE FROM `creature` WHERE `guid` BETWEEN 4500000 AND 4500015;
INSERT INTO `creature`
    (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `phaseId`,
     `phaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`,
     `orientation`, `spawntimesecs`, `spawntimesecs_max`, `wander_distance`, `currentwaypoint`,
     `curhealth`, `curmana`, `MovementType`, `npcflag`, `npcflag2`, `unit_flags`,
     `unit_flags2`, `dynamicflags`, `ScriptName`, `walk_mode`, `VerifiedBuild`)
VALUES
    (4500000, 58408, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1212.0, 1058.0, 426.0, 3.14, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500001, 58466, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1204.0, 1054.0, 426.0, 1.05, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500002, 58468, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1220.0, 1054.0, 426.0, 5.24, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500003, 58465, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1204.0, 1064.0, 426.0, 2.09, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500004, 58471, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1220.0, 1064.0, 426.0, 4.19, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500005, 58469, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1206.0, 1048.0, 426.0, 0.61, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500006, 58470, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1198.0, 1058.0, 426.0, 4.36, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500007, 58467, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1218.0, 1048.0, 426.0, 5.59, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500008, 63769, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1222.0, 1046.0, 426.0, 4.89, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500009, 59908, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1226.0, 1058.0, 426.0, 3.05, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500010, 58505, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1194.0, 1068.0, 426.0, 0.79, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500011, 58505, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1230.0, 1068.0, 426.0, 3.93, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500012, 58505, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1194.0, 1048.0, 426.0, 1.40, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500013, 58505, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1230.0, 1048.0, 426.0, 5.24, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500014, 58505, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1212.0, 1072.0, 426.0, 3.14, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414),
    (4500015, 58505, 870, 5840, 6036, 1, 1, 3402, 0, 0, 0, 1198.0, 1040.0, 426.0, 1.83, 300, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 18414);

-- Rollback -------------------------------------------------------------------
--   DELETE FROM character_queststatus_rewarded WHERE quest = 900001;
--   DELETE FROM conditions WHERE SourceTypeOrReferenceId = 15 AND SourceGroup = 15958;
--   DELETE FROM creature WHERE guid BETWEEN 4500000 AND 4500015;
--   DELETE FROM terrain_phase_info WHERE Id = 3402;
--   UPDATE creature_template SET ScriptName = '' WHERE entry = 73691;
