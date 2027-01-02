
-- ----------------------------------------------------------------------------
-- A. Sync npc_text inline gossip text from broadcast_text
--    ObjectMgr::LoadGossipText (ObjectMgr.cpp:5904-5912) warns when the inline
--    text{i}_0 / text{i}_1 columns differ from the referenced broadcast_text
--    Text / Text1. The inline columns are vestigial (the client renders the
--    broadcast_text via SMSG_NPC_TEXT_UPDATE, which only carries the
--    BroadcastTextID), so fill them from broadcast_text to clear the warnings.
--    broadcast_text.Text is always enUS regardless of its LanguageID tag, and
--    ID is unique, so the join is 1:1 and safe. Idempotent: already-matching
--    cells are set to their current value.
-- ----------------------------------------------------------------------------
UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID0
SET nt.text0_0 = bt.Text, nt.text0_1 = bt.Text1
WHERE nt.BroadcastTextID0 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID1
SET nt.text1_0 = bt.Text, nt.text1_1 = bt.Text1
WHERE nt.BroadcastTextID1 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID2
SET nt.text2_0 = bt.Text, nt.text2_1 = bt.Text1
WHERE nt.BroadcastTextID2 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID3
SET nt.text3_0 = bt.Text, nt.text3_1 = bt.Text1
WHERE nt.BroadcastTextID3 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID4
SET nt.text4_0 = bt.Text, nt.text4_1 = bt.Text1
WHERE nt.BroadcastTextID4 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID5
SET nt.text5_0 = bt.Text, nt.text5_1 = bt.Text1
WHERE nt.BroadcastTextID5 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID6
SET nt.text6_0 = bt.Text, nt.text6_1 = bt.Text1
WHERE nt.BroadcastTextID6 <> 0;

UPDATE `npc_text` nt
JOIN `broadcast_text` bt ON bt.ID = nt.BroadcastTextID7
SET nt.text7_0 = bt.Text, nt.text7_1 = bt.Text1
WHERE nt.BroadcastTextID7 <> 0;
-- Correct UNIT_NPC_FLAG_QUESTGIVER (bit 1) for quest givers/enders.
-- The earlier 2026_12_19_00_world.sql section 2 mistakenly set bit 0
-- (UNIT_NPC_FLAG_GOSSIP) instead of bit 1 (UNIT_NPC_FLAG_QUESTGIVER),
-- so those NPCs still could not start/end quests. This adds the missing
-- QUESTGIVER bit (npcflag | 2) to every creature referenced by
-- creature_queststarter or creature_questender that lacks it.
-- Idempotent: only rows without the bit are touched.

UPDATE `creature_template`
SET `npcflag` = `npcflag` | 2
WHERE `entry` IN (
  1362,    -- Gothor Brumn
  53565,   -- Aspiring Trainee
  54586,   -- Huojin Trainee
  54587,   -- Tushui Trainee
  54631,   -- Living Air
  54734,   -- Master Li Fei
  55212,   -- Shu
  55213,   -- Shu
  55547,   -- Water Splash Credit
  55548,   -- Water Spirit Speak Credit
  55558,   -- Shu
  56009,   -- Vordraka, the Deep Sea Nightmare
  56159,   -- Master Shang Xi
  56274,   -- Guardian of the Elders
  56660,   -- Ji Firepaw
  57740,   -- Delivery Cart
  58507,   -- Ace Longpaw
  59496,   -- Delivery Cart
  60176,   -- Huojin Monk
  60248,   -- Chia-hui Autumnleaf
  60253,   -- Brewer Lin
  60878,   -- Alliance Priest
  60896,   -- Horde Druid
  64543,   -- Aysa Cloudsinger
  65471,   -- Tushui Trainee
  73136    -- Lorewalker Cho
)
AND (`npcflag` & 2) = 0;
-- Fix Defias Prisoner (1706) escort script:
--   1. Remove broken 170600 rows (source_type=9, invalid action_type=124)
--   2. Re-insert as 1706 with source_type=0, corrected event_type, no action_type=124
--   3. Create waypoint 1706 path (dock -> Stockade entrance)
-- Also remap Acherus 144/145 -> 18/19 and delete Zidormi redundant 134 row.

-- ============================================================
-- Part 1: Defias Prisoner escort script fix
-- ============================================================

-- Remove broken 170600 escort rows
DELETE FROM smart_scripts WHERE entryorguid = 170600;
-- Remove any existing 1706 escort rows (id >= 100, idempotent)
DELETE FROM smart_scripts WHERE entryorguid = 1706 AND id >= 100;

-- Remove any existing waypoint 1706 (idempotent)
DELETE FROM waypoints WHERE entry = 1706;

-- Insert corrected escort script for 1706 (source_type=0, event_type=11 RESPAWN)
-- Ids offset by 100 to avoid collision with 1706 combat script (id 0-3)
INSERT INTO smart_scripts (entryorguid, source_type, id, link, event_type, event_phase_mask, event_chance, event_flags,
  event_param1, event_param2, event_param3, event_param4, action_type, action_param1, action_param2, action_param3,
  target_type, target_param1, target_param2, target_param3, comment) VALUES
(1706, 0, 100, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 1, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 101, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 2, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 102, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 3, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 103, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 4, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 104, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 5, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 105, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 6, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 106, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 7, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 107, 0, 11, 0, 100, 0, 0, 0, 0, 0, 12, 37063, 8, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Summon Stormwind City Guard'),
(1706, 0, 108, 0, 11, 0, 100, 0, 0, 0, 0, 0, 45, 1, 0, 0, 12, 1, 0, 0, 'Defias Prisoner - On Respawn - Set Data 1'),
(1706, 0, 109, 0, 11, 0, 100, 0, 0, 0, 0, 0, 45, 2, 0, 0, 12, 1, 0, 0, 'Defias Prisoner - On Respawn - Set Data 2'),
(1706, 0, 110, 0, 11, 0, 100, 0, 0, 0, 0, 0, 45, 3, 0, 0, 12, 1, 0, 0, 'Defias Prisoner - On Respawn - Set Data 3'),
(1706, 0, 111, 0, 11, 0, 100, 0, 0, 0, 0, 0, 45, 4, 0, 0, 12, 1, 0, 0, 'Defias Prisoner - On Respawn - Set Data 4'),
(1706, 0, 112, 0, 11, 0, 100, 0, 0, 0, 0, 0, 48, 1, 0, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Set Active'),
(1706, 0, 113, 0, 11, 0, 100, 0, 0, 0, 0, 0, 53, 0, 1706, 0, 1, 0, 0, 0, 'Defias Prisoner - On Respawn - Start Waypoint 1706');

-- Create waypoint 1706: dock -> Stockade entrance
-- Start near SW dock (-8652, 947, 101), end at Stockade entrance (-8817, 954, 100)
INSERT INTO waypoints (entry, pointid, position_x, position_y, position_z, orientation, delay, point_comment) VALUES
(1706, 0, -8652.49, 947.26, 101.02, 0, 0, 'Defias Prisoner escort start (dock)'),
(1706, 1, -8700.00, 950.00, 100.50, 0, 0, 'Defias Prisoner escort mid-point'),
(1706, 2, -8750.00, 952.00, 100.30, 0, 0, 'Defias Prisoner escort mid-point'),
(1706, 3, -8817.08, 954.15, 100.24, 0, 0, 'Defias Prisoner escort end (Stockade entrance)');

-- ============================================================
-- Part 2: Acherus BOSS immune flag remap (144/145 -> 18/19)
-- ============================================================

-- 28474 Amal'thazad: 144 param1=1 -> SET_UNIT_FLAG 256 (IMMUNE_TO_PC)
UPDATE smart_scripts SET action_type = 18, action_param1 = 256, action_param2 = 0
WHERE entryorguid = 28474 AND action_type = 144 AND action_param1 = 1;

-- 28474 Amal'thazad: 145 param1=1 -> SET_UNIT_FLAG 512 (IMMUNE_TO_NPC)
UPDATE smart_scripts SET action_type = 18, action_param1 = 512, action_param2 = 0
WHERE entryorguid = 28474 AND action_type = 145 AND action_param1 = 1;

-- 28490 Disciple of Frost: 144 param1=1 -> SET_UNIT_FLAG 256
UPDATE smart_scripts SET action_type = 18, action_param1 = 256, action_param2 = 0
WHERE entryorguid = 28490 AND action_type = 144 AND action_param1 = 1;

-- 28490 Disciple of Frost: 145 param1=1 -> SET_UNIT_FLAG 512
UPDATE smart_scripts SET action_type = 18, action_param1 = 512, action_param2 = 0
WHERE entryorguid = 28490 AND action_type = 145 AND action_param1 = 1;

-- 28490 Disciple of Frost: 144 param1=0 -> REMOVE_UNIT_FLAG 256
UPDATE smart_scripts SET action_type = 19, action_param1 = 256, action_param2 = 0
WHERE entryorguid = 28490 AND action_type = 144 AND action_param1 = 0;

-- 28490 Disciple of Frost: 145 param1=0 -> REMOVE_UNIT_FLAG 512
UPDATE smart_scripts SET action_type = 19, action_param1 = 512, action_param2 = 0
WHERE entryorguid = 28490 AND action_type = 145 AND action_param1 = 0;

-- ============================================================
-- Part 3: Zidormi redundant smart_scripts row deletion
-- ============================================================

-- 31848 Zidormi: delete action_type=134 row (C++ script already handles gossip teleport)
DELETE FROM smart_scripts WHERE entryorguid = 31848 AND action_type = 134;
-- Classic Scarlet Monastery (map 189): Herod and Scarlet Trainees.
-- npc_escortAI consumes the existing 12-row script_waypoint path directly.
UPDATE `creature_template` SET `AIName`='', `ScriptName`='boss_herod' WHERE `entry`=3975;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_scarlet_trainee' WHERE `entry`=6575;
-- Restore the two Scarlet Monastery Fool's Cap spawns to their existing,
-- correctly named pool instead of leaving them in the Shado-Pan Monastery
-- Snow Lily pool.
--
-- The preserved 5.4.8 databases all contain the same merge error:
--   pool 30134 = Snow Lily Shado-Pan Monastery (map 959)
--   pool 30135 = Fool's Cap Scarlet Monastery (map 1004, left empty)
--   GUIDs 534424/534425 = Fool's Cap on map 1004, assigned to 30134
-- No spawn or pool template is deleted; only the two exact memberships move.

-- CREATE TABLE implicitly commits in MySQL 5.7, so preserve the exact source
-- rows before starting the guarded data transaction.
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
-- Adapted from ProjectSkyfire/SkyFire_548 commit d16f17f9c for this core's
-- combined lfg_dungeon_template schema. Fix Scarlet Halls and add the
-- Headless Horseman destination without replacing unrelated LFG rows.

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
-- Scarlet Halls: make Bucket of Meaty Dog Food (65379) clickable.
-- Its AI sets UNIT_NPC_FLAG_SPELLCLICK, but Player::CanSeeSpellClickOn
-- hides that flag from the client when no npc_spellclick_spells row exists.
-- Carrying Bucket (128164) grants override bar 391 / Throw Bucket (113029).
-- Cast as the clicking player on themselves; the existing AI consumes the bucket.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 65379 AND `spell_id` = 128164;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
VALUES (65379, 128164, 3, 0);
-- Scarlet Halls: expose Reinforced Archery Targets as clickable to the client.
-- The target casts Heroic Defense on the player, boarding the player's vehicle
-- (2037, provided by the nearby target's periodic spell 113399).
-- Flags 2|4: target the clicker, use the NPC's owner as original caster. These
-- static, unowned targets have an empty owner GUID, so Spell falls back to the
-- actual NPC caster. Flags 2 alone attribute the aura to the player, which
-- prevents CONTROL_VEHICLE from boarding the target and breaks removal cleanup.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 59163 AND `spell_id` = 113436;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
VALUES (59163, 113436, 6, 0);

-- Require the carrying vehicle aura and prevent taking a second shield.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18
  AND `SourceGroup` = 59163 AND `SourceEntry` = 113436 AND `SourceId` = 0;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
 `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
 `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
(18, 59163, 113436, 0, 0, 1, 0, 113399, 0, 0, 0, 0, 0, '', 'Archery target: clicker has carrying vehicle'),
(18, 59163, 113436, 0, 0, 1, 0, 113436, 0, 0, 1, 0, 0, '', 'Archery target: clicker is not already carrying a shield');
-- Rank and File (31490 / 31495): both quests require 50 kills of proxy 64964.
-- Scarlet Halls crusaders had neither this KillCredit nor a scripted award.
-- Use the native kill-reward path so eligible party members receive one credit
-- per kill, with the existing distance, quest-status and 50-kill cap checks.
-- These entries are shared by Normal and Heroic; difficulty scaling does not
-- change their template. Include the summoned cannoneers and Harlan defenders.
-- Dogs, cannon stalkers, friendly defenders, targets and questgivers are excluded.
UPDATE `creature_template`
SET `KillCredit1` = 64964
WHERE `entry` IN (
    58632, -- Armsmaster Harlan
    58676, -- Scarlet Defender (trash)
    58683, -- Scarlet Myrmidon
    58684, -- Scarlet Scourge Hewer
    58685, -- Scarlet Evangelist
    58756, -- Scarlet Evoker
    58898, -- Vigilant Watchman
    58998, -- Scarlet Defender (Harlan summon)
    59150, -- Flameweaver Koegler
    59175, -- Master Archer
    59191, -- Commander Lindon
    59240, -- Scarlet Hall Guardian
    59241, -- Scarlet Treasurer
    59293, -- Scarlet Cannoneer
    59299, -- Scarlet Guardian
    59302, -- Sergeant Verdone
    59303, -- Houndmaster Braun
    59372, -- Scarlet Scholar
    59373  -- Scarlet Pupil
)
AND `KillCredit1` = 0
AND `KillCredit2` <> 64964;
-- Just for Safekeeping, Of Course (31493): the normal dungeon quest can also
-- be completed on Heroic. Its Codex (87267) was restricted to Normal, leaving
-- players who carried this quest into Heroic unable to obtain the objective.
-- Keep the 100% quest-only, one-item drop and native per-player quest checks.
-- The Heroic quest (31497) still requires its separate Heroic Codex (87268).
UPDATE `creature_loot_template`
SET `LootMode` = 3
WHERE `Entry` = 59150 AND `Item` = 87267
  AND `LootMode` = 1
  AND `QuestRequired` = 1
  AND `GroupId` = 0 AND `MinCount` = 1 AND `MaxCount` = 1;
-- DungeonEncounter.dbc: Braun = 1422 (bit 2), Harlan = 1421 (bit 1),
-- Koegler = 1420 (bit 0). Only Koegler had instance_encounters rows, so a
-- completed Normal/Heroic run recorded mask 1 instead of 7.
-- Restore the two missing kill credits; only Koegler finishes the LFG dungeon.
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
-- Fuel Tank's AI sets SPELLCLICK, but Player::CanSeeSpellClickOn also needs
-- the database binding. The tank casts its area explosion; the clicker gets
-- original-caster credit. The AI consumes the barrel without casting twice.
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`)
VALUES (59706, 114952, 0, 0)
ON DUPLICATE KEY UPDATE `cast_flags` = VALUES(`cast_flags`), `user_type` = VALUES(`user_type`);

-- OnSpellClick removes Fuel Barrel immediately. Check the clicked creature
-- (ConditionTarget 1) so subsequent clicks cannot queue another explosion.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 59706 AND `SourceEntry` = 114952;
INSERT INTO `conditions`
    (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
     `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`,
     `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
VALUES
    (18, 59706, 114952, 0, 0, 1, 1, 114875, 0, 0, 0, 0, 0, '',
     'Fuel Tank: require the unconsumed Fuel Barrel aura on the clicked tank');
