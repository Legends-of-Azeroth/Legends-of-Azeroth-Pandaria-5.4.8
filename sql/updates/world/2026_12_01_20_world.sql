-- Squirrely Clean (28361): the Tainted Squirrels 48457 can be grabbed and scrubbed (npc_felwood_tainted_squirrel).
-- They could not be selected (unit_flags 0x02000000; both TDBs have 0), and their spellclick was Squirrel Gets Scrubbed 90103 cast by the player: the
-- squirrel's own ride spell, which on the player only stuns. Both TDBs (4.4.2, 12.1.0) have only Squirrel Scrubber Vehicle Aura 90102 as spellclick,
-- cast by the clicker (cast_flags 1) with user_type 1, on condition that Squirrely Clean is in progress: for 3 s it gives the player vehicle kit 1328
-- and a stun, and Squirrel Scrubber Forcecast to Squirrel 90104 makes the squirrel cast the ride 90103 on the player.
UPDATE `creature_template` SET `unit_flags`=0, `IconName`='openhandglow', `AIName`='', `ScriptName`='npc_felwood_tainted_squirrel' WHERE `entry`=48457;
DELETE FROM `smart_scripts` WHERE `entryorguid`=48457 AND `source_type`=0;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=48457;
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(48457,90102,1,1);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=48457;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,48457,90102,0,0,9,0,28361,0,0,0,0,0,'','Tainted Squirrel - Spellclick - Squirrely Clean in progress');

-- They wander 5 yd (TDB 4.4.2); two had waypoint movement without a path. Their respawn time stays 60 s (TDB 4.4.2: 120 s).
UPDATE `creature` SET `wander_distance`=5, `MovementType`=1 WHERE `id`=48457 AND `map`=1;

-- Six spawns of TDB 4.4.2 in the middle of the quest's area (its POI) that were missing here
DELETE FROM `creature` WHERE `guid` BETWEEN 4116000 AND 4116005;
INSERT INTO `creature` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`phaseId`,`phaseGroup`,`modelid`,`equipment_id`,`position_x`,`position_y`,`position_z`,`orientation`,`spawntimesecs`,`wander_distance`,`curhealth`,`MovementType`) VALUES
(4116000,48457,1,361,1766,1,1,0,0,36689,0,5788.21,-955.31,413.09,2.43,60,5,4,1),
(4116001,48457,1,361,1767,1,1,0,0,36689,0,5891.1,-1125.49,407.99,2.07,60,5,4,1),
(4116002,48457,1,361,5645,1,1,0,0,36689,0,5902.21,-1007.17,412.19,3.01,60,5,4,1),
(4116003,48457,1,361,5645,1,1,0,0,36689,0,5907.47,-955.53,412.04,4.85,60,5,4,1),
(4116004,48457,1,361,1767,1,1,0,0,36689,0,5908.97,-1074.16,409.45,5.37,60,5,4,1),
(4116005,48457,1,361,5645,1,1,0,0,36689,0,5940.48,-987.08,412.21,3.99,60,5,4,1);
