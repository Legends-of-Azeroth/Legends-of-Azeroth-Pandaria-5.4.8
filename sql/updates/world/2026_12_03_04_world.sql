-- Lost Isles (zone 4720): spawns that only exist in phase 1 get the phase mask of their quest stage.
-- What a player sees today: these spawns (panthers, frogs, Kezan Citizens, Orc Battlesworn, Goblin Survivors, Frightened Miners, Naga Banner,
--   firework objects and others) have phaseMask 1, while every goblin on the island is in phase 2 or higher from arrival (stage masks
--   2, 4, 8, 1024, 2048, 4096, 8192, 16384, 32768, 65536 in phase_definitions 4720), so nobody ever sees them.
-- Change: gameobject (56 + 10 rows) and creature (124 rows) phaseMask 1 -> the mask of the stage of the reference spawn (the sniffed spawn of the same
--   id within 3 yd for gameobjects; for creatures the OR of the stage masks of all reference spawns of the same id within 10 yd; Frightened Miner 36344:
--   all 21 reference rows carry client Phase id 171 = mask 4). Mapping client Phase id -> mask cross-checked against spawns of the zone that already carry
--   a stage mask. Spawns without a sniffed reference, with several phases, or exact duplicates of a visible spawn are left out on purpose.
-- Source: Cataclysm Preservation sniff database (map 648, PhaseId 170-185).
-- Rollback: UPDATE `creature` / `gameobject` SET `phaseMask`=1 WHERE `zoneId`=4720 AND `guid` IN (the guid lists of the UPDATE statements below);
--   each UPDATE only touches rows that still have phaseMask 1, so the same lists restore the original state.

UPDATE `gameobject` SET `phaseMask`=2 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (168809);
UPDATE `gameobject` SET `phaseMask`=2048 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (169095);
UPDATE `gameobject` SET `phaseMask`=8192 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (169125);
UPDATE `gameobject` SET `phaseMask`=16384 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (217155,217156);
UPDATE `gameobject` SET `phaseMask`=32768 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (216938,216939,216962,216979,216980,216981,216982,216983,216984,216985,216986,216987,216994,216995,216996,216997,216998,216999,217000,217001,217002,217003,217008,217009,217010,217011,217012,217013,217016,217017,217018,217019,217020,217021,217022,217023,217026,217027,217028,217029,217030,217031,217032,217033,217034,217035,217036,217037,217038,217040,217041);
UPDATE `creature` SET `phaseMask`=2 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (231383);
UPDATE `creature` SET `phaseMask`=4 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (371863,371864,372090,372091);
UPDATE `creature` SET `phaseMask`=1024 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232759,232817,232926,232927,232933,232934,232938,232980,232990,232994,233014,233041,233063,233065,233999,234543,234576,234598,234627,234652,234681,235293,235334,235358,235378);
UPDATE `creature` SET `phaseMask`=2048 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232963,233034,234676);
UPDATE `creature` SET `phaseMask`=3072 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232902,232949,232955,232964,233005,233026,233067,233072,234524,234666,234690,234785,235282,235301,235316,235356,235380);
UPDATE `creature` SET `phaseMask`=4096 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232887,232939,233023);
UPDATE `creature` SET `phaseMask`=5120 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232979,233011);
UPDATE `creature` SET `phaseMask`=6144 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (233257);
UPDATE `creature` SET `phaseMask`=7168 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (233069);
UPDATE `creature` SET `phaseMask`=8192 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (234008,234010,234613,234660);
UPDATE `creature` SET `phaseMask`=9216 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (233039,234001,234005,234074,234568,234595,234628);
UPDATE `creature` SET `phaseMask`=10240 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232726);
UPDATE `creature` SET `phaseMask`=11264 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232925,232943,232971,232983,233038,233049,234590,234786);
UPDATE `creature` SET `phaseMask`=13312 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (233036,233121);
UPDATE `creature` SET `phaseMask`=16384 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (233261,233270,233299,235262,235350,235364,235369);
UPDATE `creature` SET `phaseMask`=17408 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (235294);
UPDATE `creature` SET `phaseMask`=19456 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (235365);
UPDATE `creature` SET `phaseMask`=21504 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (233052,233071,233202);
UPDATE `creature` SET `phaseMask`=25600 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232922,233177);
UPDATE `creature` SET `phaseMask`=29696 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232965,233077);
UPDATE `creature` SET `phaseMask`=31744 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (232835,232929,233201,233272);
UPDATE `creature` SET `phaseMask`=32768 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (235272,372199,372207,372209,372213,372215,372217,372247);
UPDATE `creature` SET `phaseMask`=33792 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (234645,234659,235287);
UPDATE `creature` SET `phaseMask`=35840 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (234563);
UPDATE `creature` SET `phaseMask`=65536 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (372193,372194,372202,372249,375869,375877,375879,375893,375902,375908);
UPDATE `creature` SET `phaseMask`=101376 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (234601,235317,235346);
UPDATE `gameobject` SET `phaseMask`=1024 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (169006);
UPDATE `gameobject` SET `phaseMask`=65536 WHERE `phaseMask`=1 AND `zoneId`=4720 AND `guid` IN (217168,217178,217194,217196,217204,217205,217215,217219,217238);
