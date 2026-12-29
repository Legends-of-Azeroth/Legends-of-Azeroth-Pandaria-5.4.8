-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - Naval Finale cutscene
-- ----------------------------------------------------------------------------
-- Quest 31735 has RewardDisplaySpell 131014 "Cut Scene - Naval Finale", which
-- is SPELL_EFFECT_PLAY_SCENE_ID with MiscValue 91. The client's
-- SceneScriptPackage 241 is "Jade Forest - Garroshar Point - Naval Finale".
-- scene_template had no row for scene 91, so the core played nothing.
--
-- Taran Zhu should appear with the cutscene (quest rewarded), not while the
-- player is still walking the dock.
-- ============================================================================

DELETE FROM `scene_template` WHERE `SceneId` = 91;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(91, 0, 241, '');

UPDATE `conditions`
SET `ConditionTypeOrReference` = 8
WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` = 1726
  AND `ConditionTypeOrReference` = 28 AND `ConditionValue1` = 31735;
