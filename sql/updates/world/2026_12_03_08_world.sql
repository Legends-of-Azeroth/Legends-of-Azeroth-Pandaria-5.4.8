-- Krasarang Wilds: Beastmaster's Hunt: The Tiger (32162 Horde, 32165 Alliance) ends at the Mound of Dirt 216162 (gameobject_questender),
--   which has no spawn, so the quest cannot be handed in.
-- 1) Spawn the mound at the turn-in point of the quest POI (the first quest_poi_points row of 32162 and 32165: -1402 2297), z = ground height 13.21.
-- 2) The mound template addon carries GO_FLAG_INTERACT_COND (4). The client then only lets a player use it when the server sets
--    GO_DYNFLAG_LO_ACTIVATE, and the core sets that flag only for chests and goobers (GameObject::BuildValuesUpdate), never for quest
--    giver objects (type 2). Quest complete, yellow ? on the mound, right-click does nothing. Without the flag the client sends the
--    use, and the server shows the turn-in window only to a player who has the quest. Only 216162 is changed here.
-- Source: quest_poi_points of 32162 and 32165; Wowhead quest 32162 / 32165 (End: Mound of Dirt).
-- Rollback:
--   DELETE FROM `gameobject` WHERE `guid` = 4310221;
--   UPDATE `gameobject_template_addon` SET `flags` = `flags` | 4 WHERE `entry` = 216162;
DELETE FROM `gameobject` WHERE `guid` = 4310221;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`,`ScriptName`,`VerifiedBuild`) VALUES
(4310221,216162,870,0,0,1,1,0,0,-1402,2297,13.21,0,0,0,0,1,120,255,1,'',0);
UPDATE `gameobject_template_addon` SET `flags` = `flags` & ~4 WHERE `entry` = 216162;
