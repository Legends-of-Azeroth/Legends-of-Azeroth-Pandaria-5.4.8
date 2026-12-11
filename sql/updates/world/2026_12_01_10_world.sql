-- Tanaris, Rocket Rescue (24910 Horde / 25050 Alliance): bind the balloon ride that the core scripts already implement.
-- Before: clicking the Steamwheedle Rescue Balloon (40604) only cast 82842; the escort and spell scripts were bound to nothing,
-- the summoned balloon (40505) had no action bar, no flight flag and no script, and neither objective could be reached.
-- After:  40604 is a gossip-flagged launcher (npc_steamwheedle_balloon); clicking it with either quest summons a private
--         balloon (40505, vehicle 752 = controllable seat) that flies the route in zone_tanaris.cpp.
--         Deliver Life-Rocket (75560) -> Rocket Delivery Impact (72337) credits the Life Rockets Delivered bunny (38576) for
--         each Steamwheedle Survivor (38571) within 10 yards of the impact; Pirate-Destroying Bomb (73257) -> impact (73256)
--         damages the Southsea Blockaders (40583) within 10 yards, whose kills credit the second objective.
-- Rollback: restore the previous creature_template values (40505: VehicleId 751, spell1/2/6 0, no ScriptName, levels 1,
--           speeds 1 / 1.14286, unit_flags 0; 40604: npcflag 16777216, no IconName / ScriptName), re-insert the spellclick row
--           (40604, 82842, 1, 0), and delete the rows added below.

-- Spell scripts: Emergency Rocket Pack (return flight) and the Life-Rocket impact credit.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (75991, 72337) AND `ScriptName` IN ('spell_emergency_rocket_pack', 'spell_rocket_rescue_deliver_life_rocket');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(75991, 'spell_emergency_rocket_pack'),
(72337, 'spell_rocket_rescue_deliver_life_rocket');

-- Both impact spells select their targets with "area around the destination, by entry": they need the entry conditions.
-- 72337 (1 effect): Steamwheedle Survivor.  73256 (3 effects, mask 7): Southsea Blockader.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (72337, 73256);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 72337, 0, 0, 31, 0, 3, 38571, 0, 0, 0, 0, '', 'Rocket Delivery Impact only hits Steamwheedle Survivors'),
(13, 7, 73256, 0, 0, 31, 0, 3, 40583, 0, 0, 0, 0, '', 'Pirate-Destroying Bomb Impact only hits Southsea Blockaders');

-- The clickable balloon at the docks: gossip launcher instead of a spellclick whose target never existed.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 40604;
UPDATE `creature_template` SET `IconName` = 'vehichleCursor', `npcflag` = 1, `ScriptName` = 'npc_steamwheedle_balloon' WHERE `entry` = 40604;

-- The summoned flying balloon: vehicle 752 (controllable seat), the three vehicle spells, flight, script.
UPDATE `creature_template` SET
    `minlevel` = 45, `maxlevel` = 45,
    `speed_walk` = 3.2, `speed_run` = 2,
    `unit_flags` = 768,
    `VehicleId` = 752,
    `spell1` = 75560, `spell2` = 73257, `spell6` = 75991,
    `ScriptName` = 'npc_steamwheedle_balloon_escort'
WHERE `entry` = 40505;

DELETE FROM `vehicle_template_accessory` WHERE `entry` = 40505;

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 40505;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(40505, 0, 0, 1, 0, 0, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` = 40505;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(40505, 0, 0, 0, 0, 3, 0, 1, 0, 0, 0, 0, 0, 0, NULL);
