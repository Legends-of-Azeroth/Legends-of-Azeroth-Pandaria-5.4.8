
-- ----------------------------------------------------------------------------
-- A. SmartGameObjectAI activation — 3 quest gameobjects
-- ----------------------------------------------------------------------------
UPDATE `gameobject_template`
SET `AIName` = 'SmartGameObjectAI'
WHERE `entry` IN (181058, 187073, 190555);

-- ----------------------------------------------------------------------------
-- B. SmartAI activation — 58 creatures
-- ----------------------------------------------------------------------------
UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (3066, 4548, 4872, 4951, 4987, 4990, 5030, 5057, 5059, 5060, 5082, 5083, 5084, 5095, 5096, 5097, 5098, 5174, 5175, 5287, 5703, 5704, 5705, 5706, 5989, 8119);
-- WotLK Scarlet Enclave / Acherus event-script creatures:
UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (28357, 28391, 28472, 28474, 28488, 28490, 28548, 28643, 28683, 28821, 28889, 28890, 28893, 28896, 28897, 28898, 28906, 28964, 29030, 29031, 30134, 31428, 31432, 35589, 35604, 37063);
-- MoP creatures (kill-broadcast + Thunder Hold / Timeless Isle):
UPDATE creature_template SET AIName='SmartAI' WHERE entry IN (64360, 64362, 64363, 64364, 66527, 66654);

-- ----------------------------------------------------------------------------
-- C. BreadcrumbForQuestId column on quest_template_addon
-- ----------------------------------------------------------------------------
SET @has := (SELECT COUNT(*) FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = DATABASE()
    AND TABLE_NAME = 'quest_template_addon' AND COLUMN_NAME = 'BreadcrumbForQuestId');
SET @ddl := IF(@has = 0, 'ALTER TABLE `quest_template_addon` ADD COLUMN `BreadcrumbForQuestId` int NOT NULL DEFAULT 0 AFTER `ExclusiveGroup`', 'DO 0');
PREPARE stmt FROM @ddl;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;

-- ----------------------------------------------------------------------------
-- D. Breadcrumb quest data
-- ----------------------------------------------------------------------------

UPDATE `quest_template_addon` SET `NextQuestID` = 0, `ExclusiveGroup` = 0 WHERE `ID` IN (25073, 25133);
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 25187;
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` = 25227;
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 25167 WHERE `ID` = 25073;
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 25187 WHERE `ID` = 25227;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` = 25073 AND `SourceId` = 0 AND
    ((`ElseGroup` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 25167) OR (`ElseGroup` = 1 AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` = 25073));
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` = 25227 AND `SourceId` = 0 AND
    ((`ElseGroup` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 25187) OR (`ElseGroup` = 1 AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` = 25227));

UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (26341, 26909);
UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 26039 WHERE `ID` IN (26341, 26909);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` IN (26341, 26909) AND `SourceId` = 0
    AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 14 AND `ConditionValue1` = 26039;

UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 13612 WHERE `ID` = 13866;

UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 14129, `NextQuestID` = 0, `ExclusiveGroup` = 0 WHERE `ID` IN (25275, 28496, 25648);

UPDATE `quest_template_addon` SET `BreadcrumbForQuestId` = 14161, `NextQuestID` = 0 WHERE `ID` = 14162;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 14161;

-- Zero the hard "next" link on the 17 sources whose NextQuestID points at their breadcrumb target.
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (239, 5622, 6344, 9035, 9145, 9757, 10304, 10372, 10794,
    24459, 24550, 24982, 25128, 26150, 28652, 28653, 28734);

-- Zero the hard "previous" link on the 14 targets whose PrevQuestID points back at a breadcrumb source.
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (11, 749, 2460, 5621, 6341, 9303, 9491, 9591, 24540,
    24960, 24983, 25129, 26801, 28715);

-- Classic.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (239, 11)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- The Burning Crusade.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (5622, 5621), (5923, 5921), (5924, 5921),
    (5925, 5921), (6344, 6341)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Wrath of the Lich King.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (9035, 9062), (9145, 9143), (9757, 9591),
    (10063, 9549), (10304, 9303), (10372, 9491), (10794, 2460)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Cataclysm.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (24459, 749), (24550, 24540), (24982, 24983),
    (25128, 25129), (25882, 25932), (26150, 106), (26373, 25724), (28652, 24960), (28653, 26801), (28734, 28715)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Zero the hard "next" link on the 170 sources whose NextQuestID points at their breadcrumb target.
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (235,363,415,428,436,463,467,468,495,638,730,742,886,936,1070,1097,1260,1301,1339,1418,1477,1478,1506,1522,1523,1528,1529,1685,1698,1700,1703,1704,1715,1717,1798,1823,1839,1840,1841,1860,1879,1881,1883,1919,1939,1943,1959,2039,2041,2205,2218,2241,2259,2260,2299,2300,2769,2861,2864,2923,2925,2931,2981,2983,2984,2985,2986,2996,3001,3762,3763,3765,3784,3787,3788,3789,3790,4128,4133,4324,4736,4737,4738,4739,4766,4769,4907,4965,4967,4968,4969,5066,5090,5091,5093,5094,5095,5249,5250,6141,6382,6603,6604,6605,6609,7492,7494,8275,8276,8347,8415,9063,9253,9279,9358,9371,9462,9500,9502,9547,9551,9609,10068,10069,10070,10071,10072,10073,10183,10371,10373,10374,10490,10491,10520,10605,10788,10789,10790,10891,10892,11036,11037,11038,11039,11040,11042,11225,11302,11312,11481,11482,11996,12161,12182,12208,12469,12542,12795,12885,13226,13227,26365,26378,26728,26838,28562,28563,28564,28699);

-- Zero the hard "previous" link on the 95 targets whose PrevQuestID points back at a breadcrumb source.
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (5,148,261,276,297,353,364,413,429,455,466,518,639,691,729,870,1011,1057,1085,1204,1275,1302,1338,1395,1396,1420,1524,1530,1688,1699,1705,1708,1710,1716,1758,1796,1799,1824,1842,1844,1846,1861,1880,1882,1884,1920,1938,1944,1960,2038,2040,2238,2242,2260,2298,2770,2846,2865,2922,2924,2930,2975,4126,4134,4136,4505,4734,4764,4768,5082,5244,6622,6624,7488,7489,8414,8490,9052,9280,9464,9517,9529,9704,10186,10189,10302,11123,11984,11999,12000,12044,12188,12328,12503,12545);

-- Classic.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (163, 5), (164, 95), (165, 148), (184, 26209), (235, 6383), (363, 364), (415, 413), (428, 429), (436, 297), (463, 276), (467, 466), (468, 455), (495, 518), (638, 639), (690, 691), (730, 729), (742, 6383), (787, 788), (860, 844), (886, 870), (936, 3761), (1056, 1057), (1070, 1085), (1097, 353), (1260, 1204), (1282, 11123), (1301, 1302), (1339, 1338), (1418, 1420), (1477, 1395), (1478, 1473), (1506, 1501), (1522, 1524), (1523, 1524), (1528, 1530), (1529, 1530), (1685, 1688), (1698, 1699), (1700, 1705), (1703, 1710), (1704, 1708), (1715, 1688), (1717, 1716), (1798, 1758), (1823, 1824), (1839, 1842), (1840, 1844), (1841, 1846), (1860, 1861), (1879, 1880), (1881, 1882), (1883, 1884), (1919, 1920), (1939, 1938), (1943, 1944), (1959, 1960), (2039, 2038), (2041, 2040), (2205, 2206), (2218, 2238), (2241, 2242), (2259, 2260), (2260, 2281), (2298, 2281), (2299, 2298), (2300, 2281), (2769, 2770), (2861, 2846), (2864, 2865), (2923, 2922), (2925, 2924), (2931, 2930), (2981, 2975), (2983, 1524), (2984, 1524), (2985, 1530), (2986, 1530), (2996, 1801), (3001, 1801)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- The Burning Crusade.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (3762, 3761), (3763, 3764), (3765, 1275), (3784, 3761), (3787, 3791), (3788, 3791), (3789, 3764), (3790, 3764), (4128, 4126), (4133, 4134), (4324, 4136), (4581, 1011), (4641, 788), (4736, 1796), (4737, 1796), (4738, 1796), (4739, 1796), (4766, 4764), (4769, 4768), (4907, 4734), (4965, 1799), (4967, 1799), (4968, 1799), (4969, 1799), (5066, 5092), (5090, 5092), (5091, 5092), (5093, 5096), (5094, 5096), (5095, 5096), (5249, 5244), (5250, 5244), (6141, 261), (6382, 6383), (6603, 5082), (6604, 4861), (6605, 4505), (6609, 6607), (6611, 6610), (6612, 6610), (6623, 6622), (6625, 6624), (7492, 7489), (7494, 7488), (8275, 8280), (8276, 8280), (8347, 9704), (8415, 8414), (8888, 8889), (9063, 9052), (9253, 8490), (9279, 9280), (9358, 9252), (9371, 10302), (9462, 9464), (9500, 9501), (9502, 9501), (9533, 9517), (9547, 9552), (9551, 9552), (9609, 1396), (10068, 8330), (10069, 8330), (10070, 8330), (10071, 8330), (10072, 8330), (10073, 8330), (10183, 10186), (10371, 1699), (10373, 5092), (10374, 5096), (10490, 9501), (10491, 9552), (10520, 3764), (10605, 1472), (10788, 9529), (10789, 1473), (10790, 1501), (10891, 7652), (10892, 7652)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Wrath of the Lich King.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (11036, 10186), (11037, 10186), (11038, 10241), (11039, 10189), (11040, 10186), (11042, 10186), (11175, 11176), (11177, 1218), (11225, 1218), (11302, 11313), (11312, 11313), (11406, 11269), (11481, 11488), (11482, 11488), (11573, 11504), (11995, 12000), (11996, 11999), (12161, 12328), (12182, 12188), (12189, 12188), (12208, 11984), (12210, 11984), (12425, 12328), (12440, 12000), (12451, 12195), (12469, 12044), (12511, 12292), (12542, 12545), (12795, 12503), (12885, 12930), (13226, 13036), (13227, 13036)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);

-- Cataclysm.
INSERT INTO `quest_template_addon` (`ID`, `BreadcrumbForQuestId`) VALUES (26365, 26503), (26378, 26209), (26728, 26618), (26838, 26735), (28562, 26209), (28563, 26503), (28564, 26618), (28699, 26735)
    ON DUPLICATE KEY UPDATE `BreadcrumbForQuestId` = VALUES(`BreadcrumbForQuestId`);
