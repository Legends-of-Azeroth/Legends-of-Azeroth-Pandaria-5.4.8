-- Felwood, the protector's chain: Nature and Nurture 28229, Buzzers for Baby 28219, Seeking Soil 28220, These Roots Were Made For Stompin' 28221,
-- Singin' in the Sun 28222, The Last Protector 28224, Rejoining the Forest 28228 (zone_felwood.cpp).
-- Nothing followed the player and nothing gave the soil and sunbeam credits (48164, 48200): the reward spell of 28229, Irontree Woods Guardian Aura
-- 89362, is a dummy without a script, the spells of the traps 206963 and 207063 (89374, 89572) do not exist in the client data, and only 2 of 9 soils
-- and 4 of 11 shafts were spawned.
-- Sourced: the spawns (TDB 4.4.2; the quests' POI points are on them), the auto completion of 28229 (TDB 4.4.2 Flags 0x230008 and no ender;
-- warcraft.wiki.gg, Nature and Nurture: "end = Automatic", "On completion, a Seedling Protector will appear and begin following you around. The next
-- quest, Seeking Soil, automatically starts"), the order of the quests (warcraft.wiki.gg; a Wowhead comment on 28220 that lists both pairs) and that
-- the protector is back whenever the player comes back to Irontree Woods (Wowhead comments on 28220).
-- Ours: the area and the bounds of 89362 in spell_area, that the detection 49416 shows the dormant protector 48241 (it has Generic Quest Invisibility 1).
-- Kept: the three protectors that stand in Whisperwind Grove (no TDB has them) and the ender row of 28229, for whoever is there without a companion.

-- The protector while 28229 is rewarded and 28228 is not
DELETE FROM `spell_area` WHERE `spell`=89362;
DELETE FROM `spell_area` WHERE `spell`=49416 AND `area`=1767 AND `quest_start`=28228;
INSERT INTO `spell_area` (`spell`,`area`,`quest_start`,`quest_end`,`aura_spell`,`racemask`,`gender`,`autocast`,`quest_start_status`,`quest_end_status`) VALUES
(89362,1767,28229,28228,0,0,2,1,64,11),
(49416,1767,28228,0,0,0,2,1,64,11);

DELETE FROM `spell_script_names` WHERE `spell_id`=89362 AND `ScriptName`='spell_felwood_irontree_woods_guardian_aura';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(89362,'spell_felwood_irontree_woods_guardian_aura');

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_felwood_irontree_protector' WHERE `entry` IN (48032,48042,48044);

-- The dormant protector keeps completely still (warcraft.wiki.gg, Rejoining the Forest)
UPDATE `creature` SET `wander_distance`=0, `MovementType`=0 WHERE `guid`=311378 AND `id`=48241;

-- Broadcast texts 48453 and 48454 (warcraft.wiki.gg, Rejoining the Forest, "On completion")
DELETE FROM `creature_text` WHERE `CreatureID`=48044 AND `GroupID` IN (0,1);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(48044,0,0,'Yes, this is the spot.',12,0,100,0,0,0,0,48453,5,'Flourishing Protector - Rejoining the Forest rewarded'),
(48044,1,0,'Farewell, $n...',12,0,100,0,0,0,0,48454,5,'Flourishing Protector - Rejoining the Forest rewarded');

-- Nature and Nurture is completed where the water is poured
UPDATE `quest_template` SET `Flags`=`Flags`|65536 WHERE `ID`=28229;

-- 28219 and 28220 follow 28229; 28222 follows both of them, 28224 follows both 28221 and 28222 (each-from-all groups)
UPDATE `quest_template_addon` SET `PrevQuestID`=28229, `ExclusiveGroup`=-28219 WHERE `ID` IN (28219,28220);
UPDATE `quest_template_addon` SET `PrevQuestID`=28220, `ExclusiveGroup`=-28221 WHERE `ID`=28221;
UPDATE `quest_template_addon` SET `ExclusiveGroup`=-28221 WHERE `ID`=28222;
UPDATE `quest_template_addon` SET `ScriptName`='quest_felwood_rejoining_the_forest' WHERE `ID`=28228;

-- Rich Irontree Soil: 7 more, and 120 s for the 2 there were (the seedling uses the soil up). Shaft of Sunlight: 7 more.
UPDATE `gameobject` SET `spawntimesecs`=120 WHERE `id`=206963 AND `map`=1;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 4116000 AND 4116013;
INSERT INTO `gameobject` (`guid`,`id`,`map`,`zoneId`,`areaId`,`spawnMask`,`phaseMask`,`phaseId`,`phaseGroup`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`,`spawntimesecs`,`animprogress`,`state`) VALUES
(4116000,206963,1,361,1767,1,1,0,0,6072.9,-1090.45,382.295,0,0,0,0,1,120,255,1),
(4116001,206963,1,361,1767,1,1,0,0,6057.64,-1129.74,380.679,0,0,0,0,1,120,255,1),
(4116002,206963,1,361,1767,1,1,0,0,6065.7,-1195.44,376.086,0,0,0,0,1,120,255,1),
(4116003,206963,1,361,1767,1,1,0,0,5976.07,-1118.98,380.205,0,0,0,0,1,120,255,1),
(4116004,206963,1,361,1767,1,1,0,0,6016.95,-1233.57,376.616,0,0,0,0,1,120,255,1),
(4116005,206963,1,361,1767,1,1,0,0,6104.25,-1247.72,375.481,0,0,0,0,1,120,255,1),
(4116006,206963,1,361,1767,1,1,0,0,5997.8,-1194.58,376.645,0,0,0,0,1,120,255,1),
(4116007,207063,1,361,1767,1,1,0,0,6369.22,-1327.92,375.717,2.49582,0,0,0.948324,0.317305,120,255,1),
(4116008,207063,1,361,1767,1,1,0,0,6416.35,-1307.89,380.111,2.74016,0,0,0.979924,0.199371,120,255,1),
(4116009,207063,1,361,1767,1,1,0,0,6272.73,-1341.75,371.245,2.77507,0,0,0.983255,0.182237,120,255,1),
(4116010,207063,1,361,1767,1,1,0,0,6232.03,-1361.31,376.999,3.47321,0,0,0.986285,-0.16505,120,255,1),
(4116011,207063,1,361,1767,1,1,0,0,6287.6,-1369.11,370.53,2.79252,0,0,0.984807,0.173652,120,255,1),
(4116012,207063,1,361,1767,1,1,0,0,6173.76,-1373.54,385.671,5.46288,0,0,0.398749,-0.91706,120,255,1),
(4116013,207063,1,361,1767,1,1,0,0,6211.91,-1290.37,374.419,2.77507,0,0,0.983255,0.182237,120,255,1);
