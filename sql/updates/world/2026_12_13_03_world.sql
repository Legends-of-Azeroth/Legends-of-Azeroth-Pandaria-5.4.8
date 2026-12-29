-- ============================================================================
-- Scarlet Monastery / Scarlet Halls — MOP Classic fixes
-- ============================================================================

-- ---------------------------------------------------------------------------
-- 1. Rank and File (31490 / 31495): KillCredit for all 19 Scarlet Crusaders.
--    Both quests require 50 kills of proxy 64964. No creature had this credit.
-- ---------------------------------------------------------------------------
UPDATE `creature_template`
SET `KillCredit1` = 64964
WHERE `entry` IN (
    58632, 58676, 58683, 58684, 58685, 58756, 58898, 58998,
    59150, 59175, 59191, 59240, 59241, 59293, 59299, 59302,
    59303, 59372, 59373
)
AND `KillCredit1` = 0
AND `KillCredit2` <> 64964;

-- ---------------------------------------------------------------------------
-- 2. Just for Safekeeping, Of Course (31493): Codex (87267) restricted to
--    Normal only. Players carrying the Normal quest into Heroic could not
--    obtain the objective. Allow Normal+Heroic; the Heroic quest (31497)
--    still requires its separate Codex (87268).
--    LootMode bitmask: 1=Normal, 2=Heroic, 3=Normal+Heroic.
-- ---------------------------------------------------------------------------
UPDATE `creature_loot_template`
SET `LootMode` = 3
WHERE `Entry` = 59150 AND `Item` = 87267
  AND `LootMode` = 2
  AND `GroupId` = 0 AND `MinCount` = 1 AND `MaxCount` = 1;

-- ---------------------------------------------------------------------------
-- 3. Encounter credit: only Koegler (1420) had instance_encounters rows.
--    Braun (1422) and Harlan (1421) were missing, so a completed run
--    recorded mask 1 instead of 7.
-- ---------------------------------------------------------------------------
INSERT INTO `instance_encounters`
    (`entry`, `difficulty`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`)
VALUES
    (1422, 'DUNGEON_NORMAL', 0, 59303, 0, 'Houndmaster Braun'),
    (1422, 'DUNGEON_HEROIC', 0, 59303, 0, 'Houndmaster Braun'),
    (1421, 'DUNGEON_NORMAL', 0, 58632, 0, 'Armsmaster Harlan'),
    (1421, 'DUNGEON_HEROIC', 0, 58632, 0, 'Armsmaster Harlan')
ON DUPLICATE KEY UPDATE
    `creditType` = VALUES(`creditType`),
    `creditEntry` = VALUES(`creditEntry`),
    `lastEncounterDungeon` = VALUES(`lastEncounterDungeon`),
    `comment` = VALUES(`comment`);

-- ---------------------------------------------------------------------------
-- 4. LFG destinations: fix Scarlet Halls (163) name/coordinates, keep
--    Scarlet Monastery (164), add The Headless Horseman (285).
-- ---------------------------------------------------------------------------
INSERT INTO `lfg_dungeon_template`
    (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `requiredItemLevel`)
VALUES
    (163, 'Scarlet Halls',         820.743, 607.812, 13.6389, 0.0000, 0),
    (164, 'Scarlet Monastery',    1124.640, 512.467,  0.989549, 1.5708, 0),
    (285, 'The Headless Horseman',1124.640, 512.467,  0.989549, 1.5708, 0)
ON DUPLICATE KEY UPDATE
    `name` = VALUES(`name`),
    `position_x` = VALUES(`position_x`),
    `position_y` = VALUES(`position_y`),
    `position_z` = VALUES(`position_z`),
    `orientation` = VALUES(`orientation`),
    `requiredItemLevel` = VALUES(`requiredItemLevel`);

-- ---------------------------------------------------------------------------
-- 5. Bucket of Meaty Dog Food (65379): make clickable.
--    Its AI sets UNIT_NPC_FLAG_SPELLCLICK, but Player::CanSeeSpellClickOn
--    hides that flag when no npc_spellclick_spells row exists.
--    Cast as the clicking player on themselves; the AI consumes the bucket.
-- ---------------------------------------------------------------------------
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 65379 AND `spell_id` = 128164;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
VALUES (65379, 128164, 3, 0);

-- ---------------------------------------------------------------------------
-- 6. Reinforced Archery Target (59163): expose as clickable.
--    The target casts Heroic Defense on the player, boarding the player's
--    vehicle. Flags 2|4: target the clicker, use the NPC's owner as
--    original caster. Conditions require the carrying vehicle aura and
--    prevent taking a second shield.
-- ---------------------------------------------------------------------------
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 59163 AND `spell_id` = 113436;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
VALUES (59163, 113436, 6, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18
  AND `SourceGroup` = 59163 AND `SourceEntry` = 113436 AND `SourceId` = 0;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
 `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
 `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(18, 59163, 113436, 0, 0, 1, 0, 113399, 0, 0, 0, 0, 0, '', 'Archery target: clicker has carrying vehicle'),
(18, 59163, 113436, 0, 0, 1, 0, 113436, 0, 0, 1, 0, 0, '', 'Archery target: clicker is not already carrying a shield');

-- ---------------------------------------------------------------------------
-- 7. Fuel Tank (59706): make clickable, single-use.
--    The tank casts its area explosion; the clicker gets original-caster
--    credit. The condition checks the clicked creature (ConditionTarget 1)
--    so subsequent clicks cannot queue another explosion.
-- ---------------------------------------------------------------------------
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
VALUES (59706, 114952, 0, 0)
ON DUPLICATE KEY UPDATE `cast_flags` = VALUES(`cast_flags`), `user_type` = VALUES(`user_type`);

DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 59706 AND `SourceEntry` = 114952;
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
     `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
     `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
    (18, 59706, 114952, 0, 0, 1, 1, 114875, 0, 0, 0, 0, 0, '',
     'Fuel Tank: require the unconsumed Fuel Barrel aura on the clicked tank');

-- ---------------------------------------------------------------------------
-- 8. Classic Scarlet Monastery (map 189): Herod and Scarlet Trainees.
--    Bind ScriptName so the new C++ scripts are loaded.
-- ---------------------------------------------------------------------------
UPDATE `creature_template` SET `AIName`='', `ScriptName`='boss_herodAI' WHERE `entry`=3975;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_scarlet_traineeAI' WHERE `entry`=6575;

-- ---------------------------------------------------------------------------
-- 8b. Whitemane / Durand ScriptName updates (RegisterCreatureAI pattern).
-- ---------------------------------------------------------------------------
UPDATE `creature_template` SET `ScriptName`='boss_commander_durandAI' WHERE `entry`=60040;
UPDATE `creature_template` SET `ScriptName`='boss_high_inquisitor_whitemaneAI' WHERE `entry`=3977;

-- ---------------------------------------------------------------------------
-- 9. Whitemane Blades of the Anointed: event_scripts for quest credit.
--    87388 -> 126787 -> event 33000 -> credit 64835 -> quest 31514 (Normal).
--    87390 -> 126843 -> event 33001 -> credit 64840 -> quest 31516 (Heroic).
-- ---------------------------------------------------------------------------
DELETE FROM `event_scripts` WHERE `id` IN (33000, 33001);
INSERT INTO `event_scripts`
    (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`)
VALUES
    (33000, 0, 8, 64835, 0, 0, 0, 0, 0, 0),
    (33001, 0, 8, 64840, 0, 0, 0, 0, 0, 0);

-- ---------------------------------------------------------------------------
-- 10. Whitemane legacy loot: restrict old-dungeon items to map 189.
--     Whitemane (3977) is shared by Scarlet Monastery of Old (189) and the
--     Pandaria dungeon (1004). The modern final encounter already awards
--     difficulty-specific items from Durand's pool.
-- ---------------------------------------------------------------------------
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
     `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
     `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT DISTINCT 1, 3977, `Item`, 0, 0, 22, 0, 189, 0, 0, 0, 0, 0, '',
    'Whitemane: legacy loot belongs to Scarlet Monastery of Old (map 189)'
FROM `creature_loot_template`
WHERE `Entry` = 3977
  AND `Item` IN (1707, 1708, 1710, 3787, 3827, 3832, 3864, 4022,
                 4306, 4338, 4636, 4637, 7720, 7721, 7722, 71635)
ON DUPLICATE KEY UPDATE `NegativeCondition` = 0, `Comment` = VALUES(`Comment`);

-- ---------------------------------------------------------------------------
-- 11. Fool's Cap pool: move two game objects from the wrong pool (30134,
--     Snow Lily Shado-Pan Monastery) to the correct pool (30135, Fool's
--     Cap Scarlet Monastery). Guarded transaction with backup.
-- ---------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `_backup_pool_gameobject_30134_30135_20260722`
LIKE `pool_gameobject`;

INSERT IGNORE INTO `_backup_pool_gameobject_30134_30135_20260722`
SELECT *
FROM `pool_gameobject`
WHERE `guid` IN (534424, 534425)
  AND `pool_entry` = 30134
  AND `chance` = 0
  AND `description` IS NULL;

START TRANSACTION;

SET @fools_cap_pool_backup_ok :=
(
    SELECT COUNT(*) = 2
       AND SUM(`guid` = 534424 AND `pool_entry` = 30134
               AND `chance` = 0 AND `description` IS NULL) = 1
       AND SUM(`guid` = 534425 AND `pool_entry` = 30134
               AND `chance` = 0 AND `description` IS NULL) = 1
    FROM `_backup_pool_gameobject_30134_30135_20260722`
);

UPDATE `pool_gameobject` AS `pg`
JOIN `gameobject` AS `g`
  ON `g`.`guid` = `pg`.`guid`
 AND `g`.`id` = 209355
 AND `g`.`map` = 1004
JOIN `pool_template` AS `wrong_pool`
  ON `wrong_pool`.`entry` = 30134
 AND `wrong_pool`.`max_limit` = 2
 AND `wrong_pool`.`description` = 'Snow Lily Shado-Pan Monastery'
JOIN `pool_template` AS `correct_pool`
  ON `correct_pool`.`entry` = 30135
 AND `correct_pool`.`max_limit` = 2
 AND `correct_pool`.`description` = 'Fool''s Cap Scarlet Monastery'
SET `pg`.`pool_entry` = 30135
WHERE @fools_cap_pool_backup_ok = 1
  AND `pg`.`guid` IN (534424, 534425)
  AND `pg`.`pool_entry` = 30134
  AND `pg`.`chance` = 0
  AND `pg`.`description` IS NULL;

COMMIT;

-- ============================================================================
-- Jade Forest quest fixes
-- ============================================================================

-- Scouting Reports quest dialogue (Jade Forest)
-- Quests: 29730 (Hostile Natives), 29823 (Friend of My Enemy), 29824 (Jinyu in a Barrel)
-- Actors: 55671 (Gorrok), 55686 (Riko), 55702 (Shokia)
-- NPCs: 55688 (Kiryn), 55381 (Widow Greenpaw)

DELETE FROM `creature_text` WHERE `CreatureID` IN (55671, 55686, 55688, 55702, 55381);

-- Gorrok (55671) - Quest 29730 Hostile Natives
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Comment`, `BroadcastTextId`, `Sound`) VALUES
(55671, 0, 0, 'Inspect the warning sign, then the jade statue. Ask the widow what happened here.', 15, 0, 100, 0, 'Gorrok - boarding whisper', 0, 0),
(55671, 1, 0, 'No visitors? We should examine those statues.', 15, 0, 100, 0, 'Gorrok - warning sign credit', 0, 0),
(55671, 2, 0, 'These statues... they''re almost lifelike. Something''s wrong here, Riko.', 15, 0, 100, 0, 'Gorrok - jade statue credit', 54318, 0);

-- Riko (55686) - Quest 29823 Friend of My Enemy
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Comment`, `BroadcastTextId`, `Sound`) VALUES
(55686, 0, 0, 'Kiryn needs help! Use Uppercut and Fling Filth to keep the attackers away.', 15, 0, 100, 0, 'Riko - boarding whisper', 0, 0),
(55686, 1, 0, 'Alliance and jinyu... fight side by side?', 0, 0, 100, 0, 'Riko - alliance scout wave', 54453, 0);

-- Shokia (55702) - Quest 29824 Jinyu in a Barrel
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Comment`, `BroadcastTextId`, `Sound`) VALUES
(55702, 0, 0, 'What happened next, Kiryn?', 15, 0, 100, 0, 'Shokia - boarding whisper', 54182, 0);

-- Kiryn (55688) - shared by quests 29823 and 29824
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Comment`, `BroadcastTextId`, `Sound`) VALUES
(55688, 0, 0, 'I save you, Kiryn!', 0, 0, 100, 0, 'Kiryn - Riko quest complete', 54439, 0),
(55688, 1, 0, 'All of a sudden, I heard a noise. Kiryn was trapped! In jinyu nets!', 0, 0, 100, 0, 'Kiryn - Shokia barrel wave', 54449, 0),
(55688, 2, 0, 'I on way, Kiryn! And I don''t care about you weird dead face!', 0, 0, 100, 0, 'Kiryn - Shokia Riko rescue', 54485, 0),
(55688, 3, 0, 'Come on, Kiryn! Let''s get the ook outta here!', 0, 0, 100, 0, 'Kiryn - Shokia escape complete', 54487, 0);

-- Widow Greenpaw (55381) - Quest 29730
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Comment`, `BroadcastTextId`, `Sound`) VALUES
(55381, 0, 0, 'Another visitor for my collection!', 15, 0, 100, 0, 'Widow - final objective', 0, 0);

-- Quest 29716, The Double Hozen Dare: rescuing Scared Pandaren Cubs (55267).
-- The gossip-select SmartAI already casts 103181 for kill credit, but the
-- creature has no gossip flag or menu, so players cannot select its option.
-- A worldserver restart is required after applying this update.

UPDATE `creature_template`
SET `gossip_menu_id` = 55267, `npcflag` = `npcflag` | 1
WHERE `entry` = 55267;

UPDATE `gossip_menu_option`
SET `OptionText` = 'It''s safe now.  You can come down.'
WHERE `MenuID` = 55267 AND `OptionID` = 0;

DELETE FROM `gossip_menu` WHERE `MenuID` = 55267;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`)
VALUES (55267, 4000001, 0);

DELETE FROM `npc_text` WHERE `ID` = 4000001;
INSERT INTO `npc_text`
    (`ID`, `Text0_0`, `Text0_1`, `BroadcastTextID0`, `Probability0`, `VerifiedBuild`)
VALUES (4000001, 'I want my mommy.', 'I want my mommy.', 58046, 1, 0);

-- Quest 29792 "Bidden to Greatness" uses personal, animated scene gates.
-- Keep the two phase-2 base gates visible before the quest, but hide them for
-- each player as soon as quest 29792 is accepted.  This prevents a stale
-- closed base gate (and its collision) from remaining over the animated gate.
-- Negative entryorguid values address one exact gameobject spawn GUID.

DELETE FROM `object_visibility_state`
WHERE `type` = 'GameObject'
  AND `entryorguid` IN (-540359, -540026);

INSERT INTO `object_visibility_state`
    (`type`, `entryorguid`, `visibilityQuestID`, `visibilityQuestState`)
VALUES
    ('GameObject', -540359, 29792, 0), -- Mandori Village base gate
    ('GameObject', -540026, 29792, 0); -- Pei-Wu Forest base gate

-- Quest 29690 "Into the Mists": spell 121545 is cast by Nazgrim, but its
-- PLAY_SCENE_ID effect only works when the caster is a player. Preserve the
-- phase spell and play scene 87 directly for the gossip invoker.

UPDATE `smart_scripts`
SET `link` = 2,
    `comment` = 'q29690 - Nazgrim - Linked - Cast 121545 (phase)'
WHERE `entryorguid` = 55054 AND `source_type` = 0 AND `id` = 1
  AND `event_type` = 61 AND `action_type` = 85 AND `action_param1` = 121545;

DELETE FROM `smart_scripts`
WHERE `entryorguid` = 55054 AND `source_type` = 0 AND `id` = 2;

INSERT INTO `smart_scripts`
    (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
     `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`,
     `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
     `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
    (55054, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 201, 87, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
     'q29690 - Nazgrim - Linked - Play Into the Mists scene 87');

-- Quest 26228 "Livin' the Life": restore the complete Jangolode Mine scene.
-- Matches the original Cataclysm implementation (trigger spells + spell-hit reactions).

-- Spell script registration (C++ already exists in zone_westfall.cpp)
DELETE FROM `spell_script_names` WHERE `spell_id` = 79275;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
    (79275, 'spell_westfall_quest_credit_jangolode_event');

-- Spellclick: player uses Two-Shoed Lou's Old House to start the event
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 42500;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
    (42500, 46598, 1, 0);

-- Creature template adjustments
UPDATE `creature_template` SET `unit_flags` = 72, `unit_class` = 1, `AIName` = 'SmartAI' WHERE `entry` = 42492;
UPDATE `creature_template` SET `unit_flags` = 520, `VehicleId` = 899, `AIName` = 'SmartAI' WHERE `entry` = 42500;
UPDATE `creature_template` SET `unit_flags` = 33587976, `AIName` = 'SmartAI' WHERE `entry` = 42515;

-- Creature template addons
DELETE FROM `creature_template_addon` WHERE `entry` IN (42492, 42500, 42515);
INSERT INTO `creature_template_addon`
    (`entry`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`,
     `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`)
VALUES
    (42492, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, NULL),
    (42500, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, NULL),
    (42515, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 3, '79192');

-- SmartAI scripts for the three creatures
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (42500, 42515, 42492) AND `source_type` = 0;
INSERT INTO `smart_scripts`
    (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
     `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`,
     `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
     `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
    -- Glubtok (42492)
    (42492, 0, 0, 0, 63, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - Just Created - Set React State Passive'),
    (42492, 0, 1, 0, 60, 0, 100, 1, 1, 1, 0, 0, 11, 64195, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - Update - Simple Teleport'),
    (42492, 0, 2, 0, 8, 0, 100, 0, 79273, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - On Spellhit 79273 - Despawn'),
    (42492, 0, 3, 0, 8, 0, 100, 0, 79290, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - On Spellhit 79290 - Say Line 0'),
    (42492, 0, 4, 0, 8, 0, 100, 0, 79292, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - On Spellhit 79292 - Say Line 1'),
    (42492, 0, 5, 0, 8, 0, 100, 0, 79294, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - On Spellhit 79294 - Say Line 2'),
    (42492, 0, 6, 0, 8, 0, 100, 0, 79297, 0, 0, 0, 80, 4249200, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - On Spellhit 79297 - Start Timed Action List'),

    -- Two-Shoed Lou's Old House (42500)
    (42500, 0, 0, 0, 63, 0, 100, 0, 0, 0, 0, 0, 80, 4250000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Lou''s Old House - Just Created - Start Scene Orchestrator'),
    (42500, 0, 1, 0, 28, 0, 100, 0, 0, 0, 0, 0, 11, 79274, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Lou''s Old House - Passenger Removed - Force Despawn Actors'),

    -- Shadowy Figure (42515)
    (42515, 0, 0, 1, 63, 0, 100, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Just Created - Set Walk'),
    (42515, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 69, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, -9841.68, 1400.04, 37.1295, 0, 'Shadowy Figure - Linked - Move To Position'),
    (42515, 0, 2, 0, 8, 0, 100, 0, 79273, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - On Spellhit 79273 - Despawn'),
    (42515, 0, 3, 4, 8, 0, 100, 0, 79279, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - On Spellhit 79279 - Say Line 0'),
    (42515, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 128, 610, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Linked - Play Anim Kit 610'),
    (42515, 0, 5, 0, 8, 0, 100, 0, 79283, 0, 0, 0, 80, 4251500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - On Spellhit 79283 - Start Timed Action List'),
    (42515, 0, 6, 0, 8, 0, 100, 0, 79284, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - On Spellhit 79284 - Say Line 3'),
    (42515, 0, 7, 0, 8, 0, 100, 0, 79287, 0, 0, 0, 80, 4251501, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - On Spellhit 79287 - Start Final Timed Action List');

-- Timed action lists (source_type=9)
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4250000, 4249200, 4251500, 4251501) AND `source_type` = 9;
INSERT INTO `smart_scripts`
    (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
     `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`,
     `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
     `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`)
VALUES
    -- House: orchestrates the scene by casting trigger spells at timed intervals
    (4250000, 9, 0, 0, 0, 0, 100, 0, 9300, 9300, 0, 0, 86, 79290, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 1: Glubtok'),
    (4250000, 9, 1, 0, 0, 0, 100, 0, 6500, 6500, 0, 0, 86, 79279, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 1: Figure'),
    (4250000, 9, 2, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 86, 79292, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 2: Glubtok'),
    (4250000, 9, 3, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 86, 79283, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 2: Figure'),
    (4250000, 9, 4, 0, 0, 0, 100, 0, 16000, 16000, 0, 0, 86, 79294, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 3: Glubtok'),
    (4250000, 9, 5, 0, 0, 0, 100, 0, 4100, 4100, 0, 0, 86, 79284, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 3: Figure'),
    (4250000, 9, 6, 0, 0, 0, 100, 0, 6400, 6400, 0, 0, 86, 79297, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 4: Glubtok'),
    (4250000, 9, 7, 0, 0, 0, 100, 0, 11400, 11400, 0, 0, 86, 79287, 0, 29, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Jangolode scene - Trigger 4: Figure'),

    -- Glubtok dialogue (lines 3-4)
    (4249200, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - Say Line 3'),
    (4249200, 9, 1, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Glubtok - Say Line 4'),

    -- Shadowy Figure dialogue (lines 1-2 + anim kits)
    (4251500, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Say Line 1'),
    (4251500, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 128, 593, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Play Anim Kit 593'),
    (4251500, 9, 2, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Say Line 2'),
    (4251500, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 128, 606, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Play Anim Kit 606'),

    -- Shadowy Figure final dialogue (lines 4-5 + credit + vanish)
    (4251501, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Say Line 4'),
    (4251501, 9, 1, 0, 0, 0, 100, 0, 8000, 8000, 0, 0, 1, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Say Line 5'),
    (4251501, 9, 2, 0, 0, 0, 100, 0, 2500, 2500, 0, 0, 11, 79275, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Grant Quest Credit'),
    (4251501, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 11, 24222, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Shadowy Figure - Vanish Visual');

-- Conditions: target trigger spells to specific creatures
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 13
  AND `SourceEntry` IN (79273, 79290, 79292, 79294, 79297, 79279, 79283, 79284, 79287);
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
     `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`,
     `ScriptName`, `Comment`)
VALUES
    (13, 1, 79273, 0, 0, 31, 0, 3, 42515, 0, 0, 0, '', 'Despawn actors - Target Shadowy Figure'),
    (13, 1, 79273, 0, 1, 31, 0, 3, 42492, 0, 0, 0, '', 'Despawn actors - Target Glubtok'),
    (13, 1, 79290, 0, 0, 31, 0, 3, 42492, 0, 0, 0, '', 'General Trigger 1 - Target Glubtok'),
    (13, 1, 79292, 0, 0, 31, 0, 3, 42492, 0, 0, 0, '', 'General Trigger 2 - Target Glubtok'),
    (13, 1, 79294, 0, 0, 31, 0, 3, 42492, 0, 0, 0, '', 'General Trigger 3 - Target Glubtok'),
    (13, 1, 79297, 0, 0, 31, 0, 3, 42492, 0, 0, 0, '', 'General Trigger 4 - Target Glubtok'),
     (13, 1, 79279, 0, 0, 31, 0, 3, 42515, 0, 0, 0, '', 'General Trigger 1 - Target Shadowy Figure'),
     (13, 1, 79283, 0, 0, 31, 0, 3, 42515, 0, 0, 0, '', 'General Trigger 2 - Target Shadowy Figure'),
     (13, 1, 79284, 0, 0, 31, 0, 3, 42515, 0, 0, 0, '', 'General Trigger 3 - Target Shadowy Figure'),
     (13, 1, 79287, 0, 0, 31, 0, 3, 42515, 0, 0, 0, '', 'General Trigger 4 - Target Shadowy Figure');

-- Quest 26232 - Lou's Parting Thoughts
-- Ported from TrinityCore cata_classic commit 19a10328a

-- Delete static spawns (replaced by temp summons from trigger NPC)
DELETE FROM `creature` WHERE `guid`=275910;
DELETE FROM `creature` WHERE `guid`=275911;
DELETE FROM `creature` WHERE `guid`=275915;
DELETE FROM `creature` WHERE `guid`=275916;

-- Areatrigger Scripts
DELETE FROM `areatrigger_scripts` WHERE `entry`=5988;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5988, 'at_westfall_two_shoed_lou_thugs');

DELETE FROM `areatrigger_scripts` WHERE `entry`=5987;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5987, 'at_westfall_small_time_hustler');

DELETE FROM `areatrigger_scripts` WHERE `entry` = 5989;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(5989, 'SmartTrigger');

-- Template ScriptNames
UPDATE `creature_template` SET `ScriptName`='npc_westfall_small_time_hustler' WHERE `entry`=42390;
UPDATE `creature_template` SET `ScriptName`='npc_westfall_thug' WHERE `entry`=42387;
UPDATE `creature_template` SET `ScriptName`='npc_westfall_lous_parting_thoughts_trigger' WHERE `entry`=42562;

-- SpellArea (quest start/end triggers)
DELETE FROM `spell_area` WHERE (`spell`=79346 AND `area`=40) OR (`spell`=79229 AND `area`=40);
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(79346, 40, 26232, 0, 0, 0, 2, 0, 66, 11),
(79229, 40, 0, 26232, 0, 0, 2, 0, 64, 9);

-- Clientside area trigger 5989 smart ai (SmartTrigger)
SET @ENTRY := 5989;
DELETE FROM `smart_scripts` WHERE `source_type` = 2 AND `entryorguid` = @ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY, 2, 0, 0, 46, 0, 100, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 10, 251575, 42558, 0, 0, 0, 0, 0, 0, 'On trigger - Set creature data #1 to 1 on Lieutenant Horatio Laine (42558) guid 251575');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 5989 AND `SourceId` = 2;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 5989, 2, 0, 28, 0, 26232, 0, 0, 0, 'Invoker has completed quest Lou''s Parting Thoughts (26232) but not yet rewarded');

-- Lieutenant Horatio Laine (42558) smart ai
SET @ENTRY := 42558;
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = @ENTRY;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = @ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY, 0, 0, 0, 38, 0, 100, 0, 1, 1, 0, 0, 0, 80, 4255800, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'On data[1] set to 1 - Start timed action list 4255800 (update out of combat)');

-- Timed list 4255800 smart ai
SET @ENTRY := 4255800;
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` = @ENTRY;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(@ENTRY, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 10, 251574, 42559, 0, 0, 0, 0, 0, 0, 'After 0s - Stormwind Investigator (42559) guid 251574: Talk 0 to invoker'),
(@ENTRY, 9, 1, 0, 0, 0, 100, 0, 4500, 4500, 0, 0, 0, 1, 11, 0, 0, 0, 0, 0, 10, 251572, 42384, 0, 0, 0, 0, 0, 0, 'After 4.5s - Homeless Stormwind Citizen (42384) guid 251572: Talk 11 to invoker'),
(@ENTRY, 9, 2, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 10, 251574, 42559, 0, 0, 0, 0, 0, 0, 'After 4s - Stormwind Investigator (42559) guid 251574: Talk 1 to invoker'),
(@ENTRY, 9, 3, 0, 0, 0, 100, 0, 10000, 10000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 10s - Self: Talk 0 to invoker'),
(@ENTRY, 9, 4, 0, 0, 0, 100, 0, 5000, 5000, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 5s - Self: Talk 1 to invoker'),
(@ENTRY, 9, 5, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 6s - Self: Talk 2 to invoker'),
(@ENTRY, 9, 6, 0, 0, 0, 100, 0, 6000, 6000, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 6s - Self: Talk 3 to invoker'),
(@ENTRY, 9, 7, 0, 0, 0, 100, 0, 3500, 3500, 0, 0, 0, 1, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'After 3.5s - Self: Talk 4 to invoker');

-- ============================================================================
-- Instance reward difficulty audit (merged from 2026_12_14_00)
-- ============================================================================
-- 5.4.8 instance reward difficulty audit. JournalEncounterItem supplies item variants.
-- Keep existing chances, groups and quantities. Remove wrong-mode duplicates rather than creating extra drops.
START TRANSACTION;
CREATE TEMPORARY TABLE instance_reward_modes (entry INT UNSIGNED, item INT UNSIGNED, old_mask INT UNSIGNED, new_mask INT UNSIGNED, PRIMARY KEY(entry,item,old_mask));
INSERT INTO instance_reward_modes VALUES
(22930,31554,0,4), -- Yor
(22930,31562,0,4), -- Yor
(22930,31570,0,4), -- Yor
(22930,31578,0,4), -- Yor
(22930,31919,0,4), -- Yor
(22930,31920,0,4), -- Yor
(22930,31921,0,4), -- Yor
(22930,31922,0,4), -- Yor
(22930,31923,0,4), -- Yor
(22930,31924,0,4), -- Yor
(23035,32769,0,4), -- Anzu
(23035,32778,0,4), -- Anzu
(23035,32779,0,4), -- Anzu
(23035,32780,0,4), -- Anzu
(23035,32781,0,4), -- Anzu
(24664,34625,4,2), -- Kael'thas Sunstrider
(24664,34793,4,2), -- Kael'thas Sunstrider
(24664,34794,4,2), -- Kael'thas Sunstrider
(24664,34795,4,2), -- Kael'thas Sunstrider
(24664,34796,4,2), -- Kael'thas Sunstrider
(24664,34807,4,2), -- Kael'thas Sunstrider
(24664,34808,4,2), -- Kael'thas Sunstrider
(24664,34810,4,2), -- Kael'thas Sunstrider
(24723,34697,4,2), -- Selin Fireheart
(24723,34698,4,2), -- Selin Fireheart
(24723,34700,4,2), -- Selin Fireheart
(24723,34701,4,2), -- Selin Fireheart
(24723,34702,4,2), -- Selin Fireheart
(26693,44151,2,4), -- Skadi the Ruthless
(26796,37728,2,4), -- Commander Stoutbeard
(26796,37729,2,4), -- Commander Stoutbeard
(26796,37730,2,4), -- Commander Stoutbeard
(26796,37731,2,4), -- Commander Stoutbeard
(26798,37728,2,4), -- Commander Kolurg
(26798,37729,2,4), -- Commander Kolurg
(26798,37730,2,4), -- Commander Kolurg
(26798,37731,2,4), -- Commander Kolurg
(29120,37238,2,4), -- Anub'arak
(29304,37626,2,4), -- Slad'ran
(29304,37627,2,4), -- Slad'ran
(29304,37628,2,4), -- Slad'ran
(29304,37629,2,4), -- Slad'ran
(29932,43310,0,4), -- Eck the Ferocious
(29932,43311,0,4), -- Eck the Ferocious
(29932,43312,0,4), -- Eck the Ferocious
(29932,43313,0,4), -- Eck the Ferocious
(30258,43284,2,4), -- Amanitar
(30258,43285,2,4), -- Amanitar
(30258,43286,2,4), -- Amanitar
(30258,43287,2,4), -- Amanitar
(3586,5443,0,2), -- [UNUSED 4.x ]Miner Johnson
(3586,5444,0,2), -- [UNUSED 4.x ]Miner Johnson
(3872,6641,0,2), -- Deathsworn Captain
(3872,6642,0,2), -- Deathsworn Captain
(49045,56389,0,4), -- Augh
(49045,56390,0,4), -- Augh
(49045,56391,0,4), -- Augh
(49045,56392,0,4), -- Augh
(49045,56393,0,4), -- Augh
(49541,63478,0,4), -- Vanessa VanCleef
(49541,63479,0,4), -- Vanessa VanCleef
(49541,63482,0,4), -- Vanessa VanCleef
(49541,63483,0,4), -- Vanessa VanCleef
(49541,63484,0,4), -- Vanessa VanCleef
(49541,63485,0,4), -- Vanessa VanCleef
(49541,63486,0,4), -- Vanessa VanCleef
(49541,65178,0,4), -- Vanessa VanCleef
(56541,80911,0,2), -- Master Snowdrift
(56541,80912,0,2), -- Master Snowdrift
(56541,80937,0,2), -- Master Snowdrift
(56541,81087,0,4), -- Master Snowdrift
(56541,81101,0,4), -- Master Snowdrift
(56541,81108,0,4), -- Master Snowdrift
(56541,81181,0,4), -- Master Snowdrift
(56541,81182,0,4), -- Master Snowdrift
(56884,80916,0,2), -- Taran Zhu
(56884,80917,0,2), -- Taran Zhu
(56884,80918,0,2), -- Taran Zhu
(56884,80919,0,2), -- Taran Zhu
(56884,80935,0,2), -- Taran Zhu
(56884,80936,0,2), -- Taran Zhu
(56884,81093,0,4), -- Taran Zhu
(56884,81096,0,4), -- Taran Zhu
(56884,81099,0,4), -- Taran Zhu
(56884,81103,0,4), -- Taran Zhu
(56884,81107,0,4), -- Taran Zhu
(56884,81114,0,4), -- Taran Zhu
(56884,81186,0,4), -- Taran Zhu
(56884,81187,0,4), -- Taran Zhu
(56884,81188,0,4), -- Taran Zhu
(56884,81189,0,4), -- Taran Zhu
(56884,87543,0,4), -- Taran Zhu
(58633,88335,4,2), -- Instructor Chillheart
(58633,88336,4,2), -- Instructor Chillheart
(58633,88337,4,2), -- Instructor Chillheart
(58633,88338,4,2), -- Instructor Chillheart
(58633,88339,4,2), -- Instructor Chillheart
(61421,86047,0,24), -- Zian of the Endless Shadow
(61421,86071,0,24), -- Zian of the Endless Shadow
(61421,86075,0,24), -- Zian of the Endless Shadow
(61421,86076,0,24), -- Zian of the Endless Shadow
(61421,86080,0,24), -- Zian of the Endless Shadow
(61421,86081,0,24), -- Zian of the Endless Shadow
(61421,86082,0,24), -- Zian of the Endless Shadow
(61421,86083,0,24), -- Zian of the Endless Shadow
(61421,86084,0,24), -- Zian of the Endless Shadow
(61421,86086,0,24), -- Zian of the Endless Shadow
(61421,86127,0,24), -- Zian of the Endless Shadow
(61421,86128,0,24), -- Zian of the Endless Shadow
(61421,86129,0,24), -- Zian of the Endless Shadow
(61421,86776,0,128), -- Zian of the Endless Shadow
(61421,86777,0,128), -- Zian of the Endless Shadow
(61421,86778,0,128), -- Zian of the Endless Shadow
(61421,86779,0,128), -- Zian of the Endless Shadow
(61421,86780,0,128), -- Zian of the Endless Shadow
(61421,86781,0,128), -- Zian of the Endless Shadow
(61421,86782,0,128), -- Zian of the Endless Shadow
(61421,86783,0,128), -- Zian of the Endless Shadow
(61421,86784,0,128), -- Zian of the Endless Shadow
(61421,86785,0,128), -- Zian of the Endless Shadow
(61421,86786,0,128), -- Zian of the Endless Shadow
(61421,86787,0,128), -- Zian of the Endless Shadow
(61421,86788,0,128), -- Zian of the Endless Shadow
(61421,87044,0,96), -- Zian of the Endless Shadow
(61421,87045,0,96), -- Zian of the Endless Shadow
(61421,87046,0,96), -- Zian of the Endless Shadow
(61421,87047,0,96), -- Zian of the Endless Shadow
(61421,87048,0,96), -- Zian of the Endless Shadow
(61421,87049,0,96), -- Zian of the Endless Shadow
(61421,87050,0,96), -- Zian of the Endless Shadow
(61421,87051,0,96), -- Zian of the Endless Shadow
(61421,87052,0,96), -- Zian of the Endless Shadow
(61421,87053,0,96), -- Zian of the Endless Shadow
(61421,87054,0,96), -- Zian of the Endless Shadow
(61421,87055,0,96), -- Zian of the Endless Shadow
(61421,87056,0,96), -- Zian of the Endless Shadow
(61421,89818,0,24), -- Zian of the Endless Shadow
(61421,89819,0,24), -- Zian of the Endless Shadow
(61421,89935,0,96), -- Zian of the Endless Shadow
(61421,89936,0,96), -- Zian of the Endless Shadow
(61421,89970,0,128), -- Zian of the Endless Shadow
(61421,89971,0,128), -- Zian of the Endless Shadow
(61423,86047,0,24), -- Qiang the Merciless
(61423,86071,0,24), -- Qiang the Merciless
(61423,86075,0,24), -- Qiang the Merciless
(61423,86076,0,24), -- Qiang the Merciless
(61423,86080,0,24), -- Qiang the Merciless
(61423,86081,0,24), -- Qiang the Merciless
(61423,86082,0,24), -- Qiang the Merciless
(61423,86083,0,24), -- Qiang the Merciless
(61423,86084,0,24), -- Qiang the Merciless
(61423,86086,0,24), -- Qiang the Merciless
(61423,86127,0,24), -- Qiang the Merciless
(61423,86128,0,24), -- Qiang the Merciless
(61423,86129,0,24), -- Qiang the Merciless
(61423,86776,0,128), -- Qiang the Merciless
(61423,86777,0,128), -- Qiang the Merciless
(61423,86778,0,128), -- Qiang the Merciless
(61423,86779,0,128), -- Qiang the Merciless
(61423,86780,0,128), -- Qiang the Merciless
(61423,86781,0,128), -- Qiang the Merciless
(61423,86782,0,128), -- Qiang the Merciless
(61423,86783,0,128), -- Qiang the Merciless
(61423,86784,0,128), -- Qiang the Merciless
(61423,86785,0,128), -- Qiang the Merciless
(61423,86786,0,128), -- Qiang the Merciless
(61423,86787,0,128), -- Qiang the Merciless
(61423,86788,0,128), -- Qiang the Merciless
(61423,87044,0,96), -- Qiang the Merciless
(61423,87045,0,96), -- Qiang the Merciless
(61423,87046,0,96), -- Qiang the Merciless
(61423,87047,0,96), -- Qiang the Merciless
(61423,87048,0,96), -- Qiang the Merciless
(61423,87049,0,96), -- Qiang the Merciless
(61423,87050,0,96), -- Qiang the Merciless
(61423,87051,0,96), -- Qiang the Merciless
(61423,87052,0,96), -- Qiang the Merciless
(61423,87053,0,96), -- Qiang the Merciless
(61423,87054,0,96), -- Qiang the Merciless
(61423,87055,0,96), -- Qiang the Merciless
(61423,87056,0,96), -- Qiang the Merciless
(61423,89818,0,24), -- Qiang the Merciless
(61423,89819,0,24), -- Qiang the Merciless
(61423,89935,0,96), -- Qiang the Merciless
(61423,89936,0,96), -- Qiang the Merciless
(61423,89970,0,128), -- Qiang the Merciless
(61423,89971,0,128), -- Qiang the Merciless
(61427,86047,0,24), -- Subetai the Swift
(61427,86071,0,24), -- Subetai the Swift
(61427,86075,0,24), -- Subetai the Swift
(61427,86076,0,24), -- Subetai the Swift
(61427,86080,0,24), -- Subetai the Swift
(61427,86081,0,24), -- Subetai the Swift
(61427,86082,0,24), -- Subetai the Swift
(61427,86083,0,24), -- Subetai the Swift
(61427,86084,0,24), -- Subetai the Swift
(61427,86086,0,24), -- Subetai the Swift
(61427,86127,0,24), -- Subetai the Swift
(61427,86128,0,24), -- Subetai the Swift
(61427,86129,0,24), -- Subetai the Swift
(61427,86776,0,128), -- Subetai the Swift
(61427,86777,0,128), -- Subetai the Swift
(61427,86778,0,128), -- Subetai the Swift
(61427,86779,0,128), -- Subetai the Swift
(61427,86780,0,128), -- Subetai the Swift
(61427,86781,0,128), -- Subetai the Swift
(61427,86782,0,128), -- Subetai the Swift
(61427,86783,0,128), -- Subetai the Swift
(61427,86784,0,128), -- Subetai the Swift
(61427,86785,0,128), -- Subetai the Swift
(61427,86786,0,128), -- Subetai the Swift
(61427,86787,0,128), -- Subetai the Swift
(61427,86788,0,128), -- Subetai the Swift
(61427,87044,0,96), -- Subetai the Swift
(61427,87045,0,96), -- Subetai the Swift
(61427,87046,0,96), -- Subetai the Swift
(61427,87047,0,96), -- Subetai the Swift
(61427,87048,0,96), -- Subetai the Swift
(61427,87049,0,96), -- Subetai the Swift
(61427,87050,0,96), -- Subetai the Swift
(61427,87051,0,96), -- Subetai the Swift
(61427,87052,0,96), -- Subetai the Swift
(61427,87053,0,96), -- Subetai the Swift
(61427,87054,0,96), -- Subetai the Swift
(61427,87055,0,96), -- Subetai the Swift
(61427,87056,0,96), -- Subetai the Swift
(61427,89818,0,24), -- Subetai the Swift
(61427,89819,0,24), -- Subetai the Swift
(61427,89935,0,96), -- Subetai the Swift
(61427,89936,0,96), -- Subetai the Swift
(61427,89970,0,128), -- Subetai the Swift
(61427,89971,0,128), -- Subetai the Swift
(61444,81237,0,4), -- Ming the Cunning
(61444,81238,0,4), -- Ming the Cunning
(61444,81239,0,4), -- Ming the Cunning
(61444,81240,0,4), -- Ming the Cunning
(61444,81241,0,4), -- Ming the Cunning
(61444,85175,0,2), -- Ming the Cunning
(61444,85176,0,2), -- Ming the Cunning
(61444,85177,0,2), -- Ming the Cunning
(61444,85178,0,2), -- Ming the Cunning
(61444,85179,0,2), -- Ming the Cunning
(61445,81237,0,4), -- Haiyan the Unstoppable
(61445,81238,0,4), -- Haiyan the Unstoppable
(61445,81239,0,4), -- Haiyan the Unstoppable
(61445,81240,0,4), -- Haiyan the Unstoppable
(61445,81241,0,4), -- Haiyan the Unstoppable
(61445,85175,0,2), -- Haiyan the Unstoppable
(61445,85176,0,2), -- Haiyan the Unstoppable
(61445,85177,0,2), -- Haiyan the Unstoppable
(61445,85178,0,2), -- Haiyan the Unstoppable
(61445,85179,0,2), -- Haiyan the Unstoppable
(62442,86321,0,24), -- Tsulong
(62442,86322,0,24), -- Tsulong
(62442,86323,0,24), -- Tsulong
(62442,86324,0,24), -- Tsulong
(62442,86325,0,24), -- Tsulong
(62442,86326,0,24), -- Tsulong
(62442,86327,0,24), -- Tsulong
(62442,86328,0,24), -- Tsulong
(62442,86329,0,24), -- Tsulong
(62442,86330,0,24), -- Tsulong
(62442,86337,0,24), -- Tsulong
(62442,86338,0,24), -- Tsulong
(62442,86339,0,24), -- Tsulong
(62442,86340,0,24), -- Tsulong
(62442,86341,0,24), -- Tsulong
(62442,86342,0,24), -- Tsulong
(62442,86343,0,24), -- Tsulong
(62442,86383,0,24), -- Tsulong
(62442,86384,0,24), -- Tsulong
(62442,86385,0,24), -- Tsulong
(62442,86879,0,128), -- Tsulong
(62442,86880,0,128), -- Tsulong
(62442,86881,0,128), -- Tsulong
(62442,86882,0,128), -- Tsulong
(62442,86883,0,128), -- Tsulong
(62442,86884,0,128), -- Tsulong
(62442,86885,0,128), -- Tsulong
(62442,86886,0,128), -- Tsulong
(62442,86887,0,128), -- Tsulong
(62442,86888,0,128), -- Tsulong
(62442,86895,0,128), -- Tsulong
(62442,86896,0,128), -- Tsulong
(62442,86897,0,128), -- Tsulong
(62442,86898,0,128), -- Tsulong
(62442,86899,0,128), -- Tsulong
(62442,86900,0,128), -- Tsulong
(62442,86901,0,128), -- Tsulong
(62442,86902,0,128), -- Tsulong
(62442,86903,0,128), -- Tsulong
(62442,86904,0,128), -- Tsulong
(62442,87156,0,96), -- Tsulong
(62442,87157,0,96), -- Tsulong
(62442,87158,0,96), -- Tsulong
(62442,87159,0,96), -- Tsulong
(62442,87160,0,96), -- Tsulong
(62442,87161,0,96), -- Tsulong
(62442,87162,0,96), -- Tsulong
(62442,87163,0,96), -- Tsulong
(62442,87164,0,96), -- Tsulong
(62442,87165,0,96), -- Tsulong
(62442,87177,0,96), -- Tsulong
(62442,87178,0,96), -- Tsulong
(62442,87179,0,96), -- Tsulong
(62442,87180,0,96), -- Tsulong
(62442,87181,0,96), -- Tsulong
(62442,87182,0,96), -- Tsulong
(62442,87183,0,96), -- Tsulong
(62442,87184,0,96), -- Tsulong
(62442,87185,0,96), -- Tsulong
(62442,87186,0,96), -- Tsulong
(62442,89843,0,24), -- Tsulong
(62442,89980,0,128), -- Tsulong
(62442,89981,0,128), -- Tsulong
(62442,89982,0,128), -- Tsulong
(62442,89983,0,128), -- Tsulong
(62983,86331,0,24), -- Lei Shi
(62983,86332,0,24), -- Lei Shi
(62983,86333,0,24), -- Lei Shi
(62983,86334,0,24), -- Lei Shi
(62983,86335,0,24), -- Lei Shi
(62983,86336,0,24), -- Lei Shi
(62983,86337,0,24), -- Lei Shi
(62983,86338,0,24), -- Lei Shi
(62983,86339,0,24), -- Lei Shi
(62983,86340,0,24), -- Lei Shi
(62983,86341,0,24), -- Lei Shi
(62983,86342,0,24), -- Lei Shi
(62983,86343,0,24), -- Lei Shi
(62983,86383,0,24), -- Lei Shi
(62983,86384,0,24), -- Lei Shi
(62983,86385,0,24), -- Lei Shi
(62983,86391,0,24), -- Lei Shi
(62983,86889,0,128), -- Lei Shi
(62983,86890,0,128), -- Lei Shi
(62983,86891,0,128), -- Lei Shi
(62983,86892,0,128), -- Lei Shi
(62983,86893,0,128), -- Lei Shi
(62983,86894,0,128), -- Lei Shi
(62983,86895,0,128), -- Lei Shi
(62983,86896,0,128), -- Lei Shi
(62983,86897,0,128), -- Lei Shi
(62983,86898,0,128), -- Lei Shi
(62983,86899,0,128), -- Lei Shi
(62983,86900,0,128), -- Lei Shi
(62983,86901,0,128), -- Lei Shi
(62983,86902,0,128), -- Lei Shi
(62983,86903,0,128), -- Lei Shi
(62983,86904,0,128), -- Lei Shi
(62983,86910,0,128), -- Lei Shi
(62983,87166,0,96), -- Lei Shi
(62983,87167,0,96), -- Lei Shi
(62983,87168,0,96), -- Lei Shi
(62983,87169,0,96), -- Lei Shi
(62983,87170,0,96), -- Lei Shi
(62983,87171,0,96), -- Lei Shi
(62983,87172,0,96), -- Lei Shi
(62983,87177,0,96), -- Lei Shi
(62983,87178,0,96), -- Lei Shi
(62983,87179,0,96), -- Lei Shi
(62983,87180,0,96), -- Lei Shi
(62983,87181,0,96), -- Lei Shi
(62983,87182,0,96), -- Lei Shi
(62983,87183,0,96), -- Lei Shi
(62983,87184,0,96), -- Lei Shi
(62983,87185,0,96), -- Lei Shi
(62983,87186,0,96), -- Lei Shi
(62983,89246,0,24), -- Lei Shi
(62983,89247,0,24), -- Lei Shi
(62983,89248,0,24), -- Lei Shi
(62983,89261,0,96), -- Lei Shi
(62983,89262,0,96), -- Lei Shi
(62983,89263,0,96), -- Lei Shi
(62983,89276,0,128), -- Lei Shi
(62983,89277,0,128), -- Lei Shi
(62983,89278,0,128), -- Lei Shi
(645,5197,0,2), -- Cookie
(645,5198,0,2), -- Cookie
(65501,86200,0,24), -- Wind Lord Mel'jarak
(65501,86201,0,24), -- Wind Lord Mel'jarak
(65501,86202,0,24), -- Wind Lord Mel'jarak
(65501,86204,0,24), -- Wind Lord Mel'jarak
(65501,86205,0,24), -- Wind Lord Mel'jarak
(65501,86513,0,24), -- Wind Lord Mel'jarak
(65501,86514,0,24), -- Wind Lord Mel'jarak
(65501,86851,0,128), -- Wind Lord Mel'jarak
(65501,86852,0,128), -- Wind Lord Mel'jarak
(65501,86853,0,128), -- Wind Lord Mel'jarak
(65501,86855,0,128), -- Wind Lord Mel'jarak
(65501,86856,0,128), -- Wind Lord Mel'jarak
(65501,86911,0,128), -- Wind Lord Mel'jarak
(65501,86912,0,128), -- Wind Lord Mel'jarak
(65501,86974,0,96), -- Wind Lord Mel'jarak
(65501,86975,0,96), -- Wind Lord Mel'jarak
(65501,86976,0,96), -- Wind Lord Mel'jarak
(65501,86977,0,96), -- Wind Lord Mel'jarak
(65501,86978,0,96), -- Wind Lord Mel'jarak
(65501,86979,0,96), -- Wind Lord Mel'jarak
(65501,86980,0,96), -- Wind Lord Mel'jarak
(65501,89240,0,24), -- Wind Lord Mel'jarak
(65501,89241,0,24), -- Wind Lord Mel'jarak
(65501,89242,0,24), -- Wind Lord Mel'jarak
(65501,89255,0,96), -- Wind Lord Mel'jarak
(65501,89256,0,96), -- Wind Lord Mel'jarak
(65501,89257,0,96), -- Wind Lord Mel'jarak
(65501,89270,0,128), -- Wind Lord Mel'jarak
(65501,89271,0,128), -- Wind Lord Mel'jarak
(65501,89272,0,128), -- Wind Lord Mel'jarak
(71543,102293,0,24), -- Immerseus
(71543,103726,0,24), -- Immerseus
(71543,103727,0,24), -- Immerseus
(71543,103728,0,24), -- Immerseus
(71543,103730,0,24), -- Immerseus
(71543,103733,0,24), -- Immerseus
(71543,103736,0,24), -- Immerseus
(71543,103738,0,24), -- Immerseus
(71543,103741,0,24), -- Immerseus
(71543,103744,0,24), -- Immerseus
(71543,103747,0,24), -- Immerseus
(71543,103749,0,24), -- Immerseus
(71543,103751,0,24), -- Immerseus
(71543,103752,0,24), -- Immerseus
(71543,103755,0,24), -- Immerseus
(71543,103757,0,24), -- Immerseus
(71543,103760,0,24), -- Immerseus
(71543,103763,0,24), -- Immerseus
(71543,103766,0,24), -- Immerseus
(71543,103771,0,24), -- Immerseus
(71543,103966,0,24); -- Immerseus
DELETE bad FROM creature_loot_template bad
JOIN instance_reward_modes fix ON fix.entry=bad.entry AND fix.item=bad.item AND fix.old_mask=bad.lootmode+0
JOIN creature_loot_template good ON good.entry=bad.entry AND good.item=bad.item AND good.lootmode+0=fix.new_mask
WHERE bad.MinCount>=0;
UPDATE creature_loot_template loot JOIN instance_reward_modes fix
ON fix.entry=loot.entry AND fix.item=loot.item AND fix.old_mask=loot.lootmode+0
SET loot.lootmode=fix.new_mask WHERE loot.MinCount>=0;
DROP TEMPORARY TABLE instance_reward_modes;
-- Normal reward chests were incorrectly spawned only in Heroic.
UPDATE gameobject SET spawnMask=2 WHERE id IN (185168,190586,191349,195323,195374,195709) AND spawnMask=4;
-- Dragon Soul: the three 25-player Heroic reward chests were spawned in 10-player Normal.
UPDATE gameobject SET spawnMask=64 WHERE map=967 AND id IN (210163,209897,210220) AND spawnMask=8;
-- Paletress's normal chest contained an additional Heroic-only weapon.
DELETE FROM gameobject_loot_template WHERE entry=195323 AND item=47514 AND lootmode+0=0 AND groupid=0;
-- Missing equippable items listed for these bosses in the 5.4.8 Dungeon Journal.
-- Join their existing equal-chance group; this does not add an extra loot roll.
INSERT INTO creature_loot_template (entry,item,Chance,lootmode,groupid,MinCount,maxcount)
SELECT missing.entry,missing.item,0,missing.mode,1,1,1
FROM (SELECT 3887 entry,5254 item,2 mode UNION ALL SELECT 3887,5943,2
      UNION ALL SELECT 3887,6319,2 UNION ALL SELECT 27977,37649,4) missing
WHERE NOT EXISTS (SELECT 1 FROM creature_loot_template l WHERE l.entry=missing.entry AND l.item=missing.item AND l.lootmode+0=missing.mode);
COMMIT;

-- ============================================================================
-- Jade Forest scouting gossip (merged from 2026_12_16_00)
-- ============================================================================
-- Scouting Reports (29730 / 29823 / 29824): move the hardcoded gossip option
-- texts out of zone_the_jade_forest.cpp into gossip_menu_option.
-- Option 2 reuses the existing broadcast_text 54183.
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 60002;
DELETE FROM `gossip_menu` WHERE `MenuID` = 60002;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES (60002, 0, 0);
INSERT INTO `gossip_menu_option`
    (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
     `OptionNpcflag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`,
     `BoxBroadcastTextID`, `VerifiedBuild`)
VALUES
    (60002, 0, 0, 'Go on, Riko. Tell me about Gorrok.', 0, 29730, 0, 0, 0, 0, 0, NULL, 0, 0),
    (60002, 1, 0, 'Go on, Riko. Tell me how you helped Kiryn.', 0, 29823, 0, 0, 0, 0, 0, NULL, 0, 0),
    (60002, 2, 0, '', 54183, 29824, 0, 0, 0, 0, 0, NULL, 0, 0);

-- ============================================================================
-- Dungeon quest difficulty (merged from 2026_12_16_01)
-- ============================================================================
-- These six quest pairs have distinct Normal and Heroic versions sharing
-- the same in-dungeon questgivers. Source 19 gates both visibility and accept,
-- including quest sharing. Type 81 alone means Dungeon, not Normal-only:
-- keep shared quests (and quests in Heroic-only dungeons) available as before.
-- The audit of spawned NPC/GO questgivers found no other active paired versions.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceId` = 0
  AND `SourceEntry` IN (31440, 31442, 31447, 31448, 31490, 31493,
                        31495, 31497, 31513, 31514, 31515, 31516)
  AND `ConditionTypeOrReference` = 49;
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
     `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
     `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
    (19, 0, 31440, 0, 0, 49, 0, 1, 0, 0, 0, 0, 0, '', 'The Four Tomes: Normal dungeon only'),
    (19, 0, 31442, 0, 0, 49, 0, 2, 0, 0, 0, 0, 0, '', 'The Four Tomes: Heroic dungeon only'),
    (19, 0, 31447, 0, 0, 49, 0, 1, 0, 0, 0, 0, 0, '', 'An End to the Suffering: Normal dungeon only'),
    (19, 0, 31448, 0, 0, 49, 0, 2, 0, 0, 0, 0, 0, '', 'An End to the Suffering: Heroic dungeon only'),
    (19, 0, 31490, 0, 0, 49, 0, 1, 0, 0, 0, 0, 0, '', 'Rank and File: Normal dungeon only'),
    (19, 0, 31495, 0, 0, 49, 0, 2, 0, 0, 0, 0, 0, '', 'Rank and File: Heroic dungeon only'),
    (19, 0, 31493, 0, 0, 49, 0, 1, 0, 0, 0, 0, 0, '', 'Just for Safekeeping, Of Course: Normal dungeon only'),
    (19, 0, 31497, 0, 0, 49, 0, 2, 0, 0, 0, 0, 0, '', 'Just for Safekeeping, Of Course: Heroic dungeon only'),
    (19, 0, 31513, 0, 0, 49, 0, 1, 0, 0, 0, 0, 0, '', 'Blades of the Anointed: Normal dungeon only'),
    (19, 0, 31515, 0, 0, 49, 0, 2, 0, 0, 0, 0, 0, '', 'Blades of the Anointed: Heroic dungeon only'),
    (19, 0, 31514, 0, 0, 49, 0, 1, 0, 0, 0, 0, 0, '', 'Unto Dust Thou Shalt Return: Normal dungeon only'),
    (19, 0, 31516, 0, 0, 49, 0, 2, 0, 0, 0, 0, 0, '', 'Unto Dust Thou Shalt Return: Heroic dungeon only');

-- Overlapping first-blade chests previously spawned in both modes, giving
-- the wrong quest item depending on which copy the player clicked.
UPDATE `gameobject` SET `spawnMask` = 2 WHERE `map` = 1004 AND `id` = 214284;
UPDATE `gameobject` SET `spawnMask` = 4 WHERE `map` = 1004 AND `id` = 214296;
UPDATE `gameobject_loot_template` SET `Chance` = 100, `QuestRequired` = 1, `LootMode` = 2
WHERE `Entry` = 43122 AND `Item` = 87282;
UPDATE `gameobject_loot_template` SET `Chance` = 100, `QuestRequired` = 1, `LootMode` = 4
WHERE `Entry` = 43126 AND `Item` = 87389;

-- ============================================================================
-- Anointed Blades cast check (merged from 2026_12_16_02)
-- ============================================================================
-- Check the matching active quest, instance, difficulty and Whitemane corpse
-- before a successful cast can consume either version of the quest item.
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (126787, 126843) AND `ScriptName` = 'spell_sc_blades_of_the_anointed';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES
    (126787, 'spell_sc_blades_of_the_anointed'),
    (126843, 'spell_sc_blades_of_the_anointed');
