-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - flaregun targeting
-- ----------------------------------------------------------------------------
-- The barricade bunnies' SmartAI listens for SPELLHIT on Sully's Flaregun
-- (130546), but the spell's TARGET_UNIT_NEARBY_ENTRY had no conditions, so it
-- could pick any nearby unit. Restrict effect 0 to the two barricade bunnies.
-- ============================================================================

DELETE FROM `spell_script_names` WHERE `spell_id` = 130546;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 130546;
INSERT INTO `conditions`
(`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 130546, 0, 0, 31, 0, 3, 66383, 0, 0, 0, 0, '', 'Sully\'s Flaregun - target Barricade 1 Target Bunny'),
(13, 1, 130546, 0, 1, 31, 0, 3, 66384, 0, 0, 0, 0, '', 'Sully\'s Flaregun - target Barricade 2 Target Bunny');
