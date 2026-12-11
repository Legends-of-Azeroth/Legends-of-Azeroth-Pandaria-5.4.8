-- Leading the Ancestors Home (11610). Port of AzerothCore world update 2026_08_06_01.
-- Reuse the three elder spawn GUIDs for stationary ritual targets in the camps.
-- The elders themselves appear only when summoned. Leave other Kaskala Ancestors alone.
UPDATE `creature` AS c
JOIN (
    SELECT 315465 AS guid, 25397 AS elder, 3643.4314 AS x, 5641.761 AS y, 34.668648 AS z, 4.817109 AS o
    UNION ALL SELECT 315463, 25398, 3595.879, 5537.7905, 34.70591, 3.595378
    UNION ALL SELECT 315464, 25399, 3711.4558, 5548.209, 44.690983, 1.884956
) AS camp ON camp.guid = c.guid
SET c.id = 25431, c.spawnMask = 1, c.modelid = 0,
    c.position_x = camp.x, c.position_y = camp.y, c.position_z = camp.z, c.orientation = camp.o,
    c.spawntimesecs = 300, c.wander_distance = 0, c.MovementType = 0, c.curhealth = 8982, c.curmana = 3155
WHERE c.map = 571 AND c.id IN (camp.elder, 25431);

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 25431;
UPDATE `creature_template_movement` SET `Swim` = 0, `Flight` = 0 WHERE `CreatureId` IN (25397, 25398, 25399);

-- Effect 0 of Complete Ancestor Ritual selects the trigger. Each camp gives its own elder's credit.
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 45536 AND `SourceId` = 0
  AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3
  AND `ConditionValue2` IN (25397, 25398, 25399, 25431);
DELETE FROM `conditions`
WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceId` = 0 AND `ConditionTypeOrReference` = 29
  AND (`SourceEntry`, `ConditionValue1`) IN ((-315465, 25397), (-315463, 25398), (-315464, 25399));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 45536, 0, 0, 31, 0, 3, 25431, 0, 0, 'Complete Ancestor Ritual targets Kaskala Ancestor'),
(22, 1, -315465, 0, 0, 29, 0, 25397, 40, 0, 1, 'Skip the ritual while Elder Kesuk is nearby'),
(22, 1, -315463, 0, 0, 29, 0, 25398, 40, 0, 1, 'Skip the ritual while Elder Sagani is nearby'),
(22, 1, -315464, 0, 0, 29, 0, 25399, 40, 0, 1, 'Skip the ritual while Elder Takret is nearby');

DELETE FROM `smart_scripts`
WHERE (`source_type` = 0 AND `entryorguid` IN (-315465, -315463, -315464, 25397, 25398, 25399))
   OR (`source_type` = 9 AND `entryorguid` IN (2539700, 2539800, 2539900));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
    `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(-315463, 0, 0, 1, 8, 0, 100, 0, 45536, 0, 0, 0, 0, 33, 25398, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 'Kaskala Ancestor - On Spellhit ''Complete Ancestor Ritual'' - Quest Credit'),
(-315463, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 25398, 8, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3573.9446, 5513.4355, 27.129955, 0.9913623332977295, 'Kaskala Ancestor - On Spellhit ''Complete Ancestor Ritual'' - Summon Creature ''Elder Sagani'''),
(25398, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Sagani - On Just Summoned - Set Run Off'),
(25398, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3584.4246, 5529.451, 27.119078, 0.6293056011199951, 'Elder Sagani - On Just Summoned - Move To Position'),
(25398, 0, 2, 0, 34, 0, 100, 0, 8, 1, 0, 0, 0, 80, 2539800, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Sagani - On Reached Point 1 - Run Script'),
(25398, 0, 3, 0, 34, 0, 100, 0, 8, 2, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Sagani - On Reached Point 2 - Despawn Instant'),
(2539800, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33345, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Sagani - Actionlist - Cast ''Yellow Banish State'''),
(2539800, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 0, 28320, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Sagani - Actionlist - Morph To Model 28320'),
(2539800, 9, 2, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 0, 60, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Sagani - Actionlist - Set Fly On'),
(2539800, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3588.5952, 5532.733, 37.24327, 0, 'Elder Sagani - Actionlist - Move To Position'),
(-315465, 0, 0, 1, 8, 0, 100, 0, 45536, 0, 0, 0, 0, 33, 25397, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 'Kaskala Ancestor - On Spellhit ''Complete Ancestor Ritual'' - Quest Credit'),
(-315465, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 25397, 8, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3640.4463, 5619.086, 33.224483, 1.358270764350891113, 'Kaskala Ancestor - On Spellhit ''Complete Ancestor Ritual'' - Summon Creature ''Elder Kesuk'''),
(25397, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Kesuk - On Just Summoned - Set Run Off'),
(25397, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3643.3994, 5632.7715, 34.295002, 1.567238688468933105, 'Elder Kesuk - On Just Summoned - Move To Position'),
(25397, 0, 2, 0, 34, 0, 100, 0, 8, 1, 0, 0, 0, 80, 2539700, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Kesuk - On Reached Point 1 - Run Script'),
(25397, 0, 3, 0, 34, 0, 100, 0, 8, 2, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Kesuk - On Reached Point 2 - Despawn Instant'),
(2539700, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33345, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Kesuk - Actionlist - Cast ''Yellow Banish State'''),
(2539700, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 0, 28320, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Kesuk - Actionlist - Morph To Model 28320'),
(2539700, 9, 2, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 0, 60, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Kesuk - Actionlist - Set Fly On'),
(2539700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3644.0684, 5645.0557, 51.326363, 0, 'Elder Kesuk - Actionlist - Move To Position'),
(-315464, 0, 0, 1, 8, 0, 100, 0, 45536, 0, 0, 0, 0, 33, 25399, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0, 'Kaskala Ancestor - On Spellhit ''Complete Ancestor Ritual'' - Quest Credit'),
(-315464, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 25399, 8, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3696.6863, 5580.9136, 32.97882, 5.375614166259765625, 'Kaskala Ancestor - On Spellhit ''Complete Ancestor Ritual'' - Summon Creature ''Elder Takret'''),
(25399, 0, 0, 1, 54, 0, 100, 0, 0, 0, 0, 0, 0, 59, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Takret - On Just Summoned - Set Run Off'),
(25399, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3707.2053, 5561.145, 34.735077, 5.029853343963623046, 'Elder Takret - On Just Summoned - Move To Position'),
(25399, 0, 2, 0, 34, 0, 100, 0, 8, 1, 0, 0, 0, 80, 2539900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Takret - On Reached Point 1 - Run Script'),
(25399, 0, 3, 0, 34, 0, 100, 0, 8, 2, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Takret - On Reached Point 2 - Despawn Instant'),
(2539900, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 11, 33345, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Takret - Actionlist - Cast ''Yellow Banish State'''),
(2539900, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 3, 0, 28320, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Takret - Actionlist - Morph To Model 28320'),
(2539900, 9, 2, 0, 0, 0, 100, 0, 1200, 1200, 0, 0, 0, 60, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elder Takret - Actionlist - Set Fly On'),
(2539900, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 69, 2, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 3709.6587, 5552.6787, 52.914448, 0, 'Elder Takret - Actionlist - Move To Position');
