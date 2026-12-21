-- ============================================================================
-- 2026_12_20 world updates (consolidated)
-- ============================================================================
-- This file merges the day's four separate update files into one, in execution
-- order. Everything is idempotent (guarded ADD COLUMN, absolute UPDATEs, an
-- upsert), so re-running is safe.
--   Section A: SmartGameObjectAI activation for 3 quest gameobjects.
--   Section B: SmartAI activation for 58 creatures.
--   Section C: BreadcrumbForQuestId column on quest_template_addon (must precede D/E).
--   Section D: Breadcrumb quest data from the DeltaTho fork's zone fixes (6 assignments).
--   Section E: Breadcrumb quest data supplement from TrinityCore cata_classic (23 assignments).

-- ----------------------------------------------------------------------------
-- A. SmartGameObjectAI activation — 3 quest gameobjects
-- ----------------------------------------------------------------------------
-- The SmartAI scripts for these gameobjects were already written and applied
-- by 2026_09_03_01_world.sql (sections 3a/3b/3c), ported from TrinityCore
-- Cata Classic (4.3.4). That file only inserted the smart_scripts and never
-- set gameobject_template.AIName, so the SmartAI never loads. This section
-- activates them, matching TrinityCore Cata Classic's own update
-- (sql/old/4.3.4/world/09_2015_07_28/2015_07_12_04_world.sql).
--    181058 Banner of Provocation  - The Challenge (9015), BRD Ring of the Law
--    187073 Razorthorn Dirt Mound  - Discovering/Rediscovering Your Roots
--                                    (11520/11521), Terokkar Forest
--    190555 Nerubian Crater        - Troll Patrol: Throwing Down (12591), Zul'Drak
--    All three already have an empty ScriptName, so setting AIName is safe.
UPDATE `gameobject_template`
SET `AIName` = 'SmartGameObjectAI'
WHERE `entry` IN (181058, 187073, 190555);

-- ----------------------------------------------------------------------------
-- B. SmartAI activation — 58 creatures
-- ----------------------------------------------------------------------------
-- Enable SmartAI for 58 creatures that have smart_scripts but an empty AIName.
-- These creatures carry SmartAI logic in the smart_scripts table (source_type 0/2)
-- but were never activated, so their AI never loaded. Setting AIName='SmartAI'
-- turns it on. All 58 have an empty ScriptName (no C++ AI), so this is safe and
-- idempotent. The 9 creatures that DO have a C++ ScriptName are intentionally
-- excluded (their AI is C++-implemented; their smart_scripts rows are redundant).
-- Classic area-trigger / quest-credit creatures:
UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (3066, 4548, 4872, 4951, 4987, 4990, 5030, 5057, 5059, 5060, 5082, 5083, 5084, 5095, 5096, 5097, 5098, 5174, 5175, 5287, 5703, 5704, 5705, 5706, 5989, 8119);
-- WotLK Scarlet Enclave / Acherus event-script creatures:
UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (28357, 28391, 28472, 28474, 28488, 28490, 28548, 28643, 28683, 28821, 28889, 28890, 28893, 28896, 28897, 28898, 28906, 28964, 29030, 29031, 30134, 31428, 31432, 35589, 35604, 37063);
-- MoP creatures (kill-broadcast + Thunder Hold / Timeless Isle):
UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (64360, 64362, 64363, 64364, 66527, 66654);

-- ----------------------------------------------------------------------------
-- C. BreadcrumbForQuestId column on quest_template_addon
-- ----------------------------------------------------------------------------
-- Breadcrumb quests: `quest_template_addon` gets TrinityCore's BreadcrumbForQuestId column (same name, type and place as in both TDBs).
--
-- A quest with BreadcrumbForQuestId = X is a breadcrumb leading to quest X: it is offered only while X could be taken (not once X is in the
-- log or rewarded, nor while the player could not take X for any other reason), X is not offered while the breadcrumb is in the log,
-- and X never requires the breadcrumb. The sign is ignored (TrinityCore takes the absolute value). A breadcrumb must not also unlock its
-- target: if its NextQuestID, or the target's PrevQuestID, points the other way, ObjectMgr logs an error and drops that link.
--
-- Every row defaults to 0, so nothing changes until a zone fills the column; NextQuestID, PrevQuestID and ExclusiveGroup keep their
-- meaning. The worldserver that reads this column (ObjectMgr::LoadQuests selects it) needs this section applied first.
--
-- Undo (with the previous worldserver binary): ALTER TABLE `quest_template_addon` DROP COLUMN `BreadcrumbForQuestId`;
-- Re-runnable: the ADD COLUMN is guarded by information_schema (PREPARE).
SET @has := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'quest_template_addon' AND COLUMN_NAME = 'BreadcrumbForQuestId');
SET @ddl := IF(@has = 0, 'ALTER TABLE `quest_template_addon` ADD COLUMN `BreadcrumbForQuestId` int NOT NULL DEFAULT 0 AFTER `ExclusiveGroup`', 'DO 0');
PREPARE stmt FROM @ddl;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;

-- ----------------------------------------------------------------------------
-- D. Breadcrumb quest data — DeltaTho fork zone fixes (6 assignments)
-- ----------------------------------------------------------------------------
-- Breadcrumb quest data (quest_template_addon.BreadcrumbForQuestId), extracted from the DeltaTho fork's zone fixes.
-- Requires section C (the ADD COLUMN). Each group is one fork file, with its sourced clean-ups:
--   2026_11_27_14 / 2026_11_27_34 / 2026_11_28_01  Durotar: Sen'jin Village (25073) -> Breaking the Chain (25167); Thonk
--                                       (25227) -> Lost in the Floods (25187). Both TDBs have them as breadcrumbs.
--   2026_11_25_60 / 2026_11_28_02  Arathi Highlands: The Stone Shards (26341 Alliance / 26909 Horde) -> The Princess
--                                       Trapped (26039). Sourced: Wowhead 26909 "It's just a breadcrumb".
--   2026_11_29_00_local            Northern Barrens: To The Ramparts! (13866) -> Mor'shan Defense (13612).
--   2026_12_14_21                  Azshara: three gate breadcrumbs (25275 / 28496 / 25648) -> Beyond Durotar (14129).
--   2026_12_17_80                  Stranglethorn: Report to Horzak (14162) -> Basilisk Bashin' (14161).
-- A breadcrumb must not also unlock its target: the NextQuestID / PrevQuestID / ExclusiveGroup clean-ups below are the
-- fork's final state for these rows. The DELETEs remove the fork's earlier condition-based emulation (no-ops unless those
-- files were imported first). Idempotent: absolute UPDATEs.

-- Durotar (2026_11_27_14, 2026_11_27_34, 2026_11_28_01).
UPDATE `quest_template_addon` SET `NextQuestID` = 0, `ExclusiveGroup` = 0 WHERE `ID` IN (25073, 25133);
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 25187;
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` = 25227;
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 25167 WHERE `ID` = 25073;
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 25187 WHERE `ID` = 25227;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` = 25073 AND `SourceId` = 0 AND
    ((`ElseGroup` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 25167) OR (`ElseGroup` = 1 AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` = 25073));
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` = 25227 AND `SourceId` = 0 AND
    ((`ElseGroup` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 25187) OR (`ElseGroup` = 1 AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` = 25227));

-- Arathi Highlands (2026_11_25_60, 2026_11_28_02).
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (26341, 26909);
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 26039 WHERE `ID` IN (26341, 26909);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` IN (26341, 26909) AND `SourceId` = 0
    AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 26039;

-- Northern Barrens (2026_11_29_00_local).
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 13612 WHERE `ID` = 13866;

-- Azshara (2026_12_14_21).
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 14129, `NextQuestID` = 0, `ExclusiveGroup` = 0 WHERE `ID` IN (25275, 28496, 25648);

-- Stranglethorn (2026_12_17_80).
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 14161, `NextQuestID` = 0 WHERE `ID` = 14162;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 14161;

-- ----------------------------------------------------------------------------
-- E. Breadcrumb quest data supplement — TrinityCore cata_classic (23 assignments)
-- ----------------------------------------------------------------------------
-- Breadcrumb quest data supplement, extracted from TrinityCore cata_classic (sql/old/4.3.4 + 4.4.x final state).
-- These 23 assignments are the breadcrumbs TC ships that the DeltaTho fork did not. All source and target quest IDs were
-- verified to exist in world_548.quest_template before writing this section.
-- Requires section C (the ADD COLUMN). TC's design replaces a hard Next/Prev link with a soft breadcrumb, so for each
-- pair the source's NextQuestID and the target's PrevQuestID are zeroed first (a breadcrumb must not also hard-unlock its
-- target). The 5923/5924/5925 -> 5921 and 25882 -> 25932 pairs already carry no Next/Prev link, so only the breadcrumb is
-- set. 10063 and 26373 have no quest_template_addon row yet; the INSERT ... ON DUPLICATE KEY UPDATE below creates them.
-- Idempotent: absolute UPDATEs plus an upsert.

-- Zero the hard "next" link on the 17 sources whose NextQuestID points at their breadcrumb target.
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (239, 5622, 6344, 9035, 9145, 9757, 10304, 10372, 10794,
    24459, 24550, 24982, 25128, 26150, 28652, 28653, 28734);

-- Zero the hard "previous" link on the 14 targets whose PrevQuestID points back at a breadcrumb source.
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (11, 749, 2460, 5621, 6341, 9303, 9491, 9591, 24540,
    24960, 24983, 25129, 26801, 28715);

-- Classic.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (239, 11)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- The Burning Crusade.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (5622, 5621), (5923, 5921), (5924, 5921),
    (5925, 5921), (6344, 6341)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Wrath of the Lich King.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (9035, 9062), (9145, 9143), (9757, 9591),
    (10063, 9549), (10304, 9303), (10372, 9491), (10794, 2460)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Cataclysm.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (24459, 749), (24550, 24540), (24982, 24983),
    (25128, 25129), (25882, 25932), (26150, 106), (26373, 25724), (28652, 24960), (28653, 26801), (28734, 28715)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);
