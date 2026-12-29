-- ============================================================================
-- Quest 31732 "Unleash Hell" - Skyfire bombing run (Jade Forest, Alliance)
-- ----------------------------------------------------------------------------
-- Retail behaviour (5.0.4 - 5.4.8):
--   * Nodd Codejack sends the player to the gyrocopter at the end of the
--     Skyfire runway. The attack run is pre-programmed; the player only
--     shoots.
--   * The player rides the Gyrocopter Turret (66299) mounted on a Skyfire
--     Gyrocopter (66297). The turret's seat is the control/vehicle-UI seat
--     and has the only usable ability: Torpedo Rocket (130396 / 131284).
--   * Torpedo Rocket (130721) has 3x Garrosh'ar Grunt (66398) and 1x
--     Garrosh'ar Shredder (66397) kill-credit effects, so 20 hits finish
--     the 60/8 objectives. The gyrocopter loops Garrosh'ar Point.
--   * The Bladefist Reaper (ship 1) and Stygian Scar (ship 2) are sunk by
--     bombing their explosives (66530 / 66559), which credits 66400 / 66401.
--
-- Needs core support: TARGET_UNIT_CASTER_AND_PASSENGERS (105), used by the
-- torpedo kill-credit effects.
-- ============================================================================

-- 1) Quest objectives: 60 grunts, 8 shredders, 1 + 1 ships -------------------
UPDATE `quest_objective` SET `amount` = 60 WHERE `questId` = 31732 AND `objectId` = 66398;
UPDATE `quest_objective` SET `amount` = 8  WHERE `questId` = 31732 AND `objectId` = 66397;
UPDATE `quest_objective` SET `amount` = 1  WHERE `questId` = 31732 AND `objectId` IN (66400, 66401);

-- 2) Drop the legacy spellclick kill-credit hack -----------------------------
-- It credited all four objectives at once from a single gyrocopter click.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 66297 AND `source_type` = 0;

-- 3) Skyfire Gyrocopter (66297) ----------------------------------------------
-- Ridden vehicle: carries the turret in seat 0. Players click the turret,
-- not the gyrocopter, so the hull is not spellclickable.
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 66297;

-- 4) Gyrocopter Turret (66299) ----------------------------------------------
-- The player's control seat (VehicleSeat 11883: CAN_CONTROL + CAN_CAST).
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216, `unit_flags` = 0 WHERE `entry` = 66299;
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 66299;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (66297, 66299);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(66299, 46598, 1, 0); -- Ride Vehicle Hardcoded

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 66299;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 66299, 46598, 0, 0, 9, 0, 31732, 0, 0, 0, 0, 0, '', 'Gyrocopter Turret - Ride Vehicle - Player is on Unleash Hell');

-- The turret is summoned by the gyrocopter script; remove the stray spawn
-- that ended up at the map origin.
DELETE FROM `creature` WHERE `guid` = 4000303;

-- 5) Ship explosives credit the two ship objectives --------------------------
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (66530, 66559);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (66530, 66559) AND `source_type` = 0;
INSERT INTO `smart_scripts`
(`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(66530, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 33, 66400, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ship 1 Explosives - On Death - Credit Bladefist Reaper'),
(66559, 0, 0, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 33, 66401, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ship 2 Explosives - On Death - Credit Stygian Scar');

-- 6) Pre-programmed attack run ----------------------------------------------
-- The path loops: Skyfire deck -> Garrosh'ar Point -> ship 1 -> ship 2 ->
-- back to the deck. It is started by the turret script when a player boards.
DELETE FROM `waypoint_data` WHERE `id` = 3173201;
INSERT INTO `waypoint_data` (`id`, `point`, `position_x`, `position_y`, `position_z`, `orientation`, `move_flag`, `delay`, `action`, `action_chance`, `wpguid`) VALUES
(3173201, 1, -653.568, -1482.470, 130.285, 0, 1, 30000, 0, 100, 0),
(3173201, 2, -620.000, -1520.000, 110.000, 0, 1, 0, 0, 100, 0),
(3173201, 3, -600.000, -1560.000, 90.000, 0, 1, 0, 0, 100, 0),
(3173201, 4, -580.000, -1600.000, 70.000, 0, 1, 0, 0, 100, 0),
(3173201, 5, -610.000, -1650.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 6, -630.096, -1575.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 7, -685.000, -1520.096, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 8, -760.000, -1500.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 9, -835.000, -1520.096, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 10, -889.904, -1575.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 11, -910.000, -1650.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 12, -889.904, -1725.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 13, -835.000, -1779.904, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 14, -760.000, -1800.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 15, -685.000, -1779.904, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 16, -630.096, -1725.000, 55.000, 0, 1, 4000, 0, 100, 0),
(3173201, 17, -940.000, -1660.000, 40.000, 0, 1, 0, 0, 100, 0),
(3173201, 18, -975.000, -1625.000, 25.000, 0, 1, 15000, 0, 100, 0),
(3173201, 19, -970.000, -1608.000, 25.000, 0, 1, 15000, 0, 100, 0),
(3173201, 20, -1010.000, -1500.000, 40.000, 0, 1, 0, 0, 100, 0),
(3173201, 21, -1065.000, -1390.000, 25.000, 0, 1, 15000, 0, 100, 0),
(3173201, 22, -1080.000, -1400.000, 25.000, 0, 1, 15000, 0, 100, 0),
(3173201, 23, -950.000, -1450.000, 80.000, 0, 1, 0, 0, 100, 0),
(3173201, 24, -800.000, -1470.000, 110.000, 0, 1, 0, 0, 100, 0),
(3173201, 25, -680.000, -1480.000, 125.000, 0, 1, 0, 0, 100, 0);

-- 7) Quest cleanup script ---------------------------------------------------
UPDATE `quest_template_addon` SET `ScriptName` = 'quest_unleash_hell' WHERE `ID` = 31732;
