-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 2
-- ----------------------------------------------------------------------------
-- The turret rides in a seat whose VehicleSeat flags mark passengers as
-- not selectable, so it is not a reliable click target. The visible Skyfire
-- Gyrocopter keeps the retail spellclick (130323) and the C++ script seats the
-- player in the turret afterwards.
-- ============================================================================

-- 1) Click the gyrocopter, keep the retail summon spell -----------------------
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` = 66297;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (66297, 66299);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(66297, 130323, 1, 0); -- Summon Skyfire Gyrocopter

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (66297, 66299);
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 66297, 130323, 0, 0, 9, 0, 31732, 0, 0, 0, 0, 0, '', 'Skyfire Gyrocopter - Summon Skyfire Gyrocopter - Player is on Unleash Hell');

-- The turret is entered by the gyrocopter script, it needs no spellclick.
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 66299;

-- 2) Start the attack run immediately when the player boards ------------------
UPDATE `waypoint_data` SET `delay` = 0 WHERE `id` = 3173201 AND `point` = 1;

-- 3) Quest objective text ----------------------------------------------------
UPDATE `quest_objective` SET `description` = 'Garrosh\'ar Shredder slain' WHERE `questId` = 31732 AND `objectId` = 66397;
