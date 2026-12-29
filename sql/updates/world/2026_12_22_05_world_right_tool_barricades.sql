-- ============================================================================
-- Quest 31735 "The Right Tool For The Job" - barricades (first pass)
-- ----------------------------------------------------------------------------
-- The target bunnies and Ga'trul already exist in phase 1702, but the intact
-- barricade visuals were never spawned and the flaregun had no script. This
-- adds the Horde barricade gameobjects and binds the flaregun spell script
-- implemented in src/server/scripts/Pandaria/zone_unleash_hell.cpp.
-- ============================================================================

DELETE FROM `gameobject` WHERE `guid` IN (600000, 600001);
INSERT INTO `gameobject`
(`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `phaseId`, `phaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`) VALUES
(600000, 215683, 870, 5785, 5853, 1, 1, 1702, 0, -772.682, -1748.490, 12.8537, 1.84081, 0, 0, 0, 1, 180, 100, 1, '', 18414),
(600001, 215683, 870, 5785, 5853, 1, 1, 1702, 0, -819.253, -1762.690, 11.2071, 3.22703, 0, 0, 0, 1, 180, 100, 1, '', 18414);

DELETE FROM `spell_script_names` WHERE `spell_id` = 130546;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(130546, 'spell_sully_flaregun');
