-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - follow-up 3
-- ----------------------------------------------------------------------------
-- The barricade gameobjects were 0.7 yards below the vmap ground at their
-- positions and could be completely buried. Raise them to ground level and
-- make the target bunnies respawn quickly so the flaregun can be retried.
-- ============================================================================

UPDATE `gameobject` SET `position_z` = 13.67 WHERE `guid` IN (600000, 600002);
UPDATE `gameobject` SET `position_z` = 12.03 WHERE `guid` IN (600001, 600003);

UPDATE `creature` SET `spawntimesecs` = 30, `spawntimesecs_max` = 0 WHERE `guid` IN (600169, 600170);
