-- Darkened Horror (quest 29793), 5.4.8 reference health multiplier.
UPDATE `creature_template` SET `Health_mod` = 2
WHERE `entry` = 56007 AND (`Health_mod` = 272 OR ROUND(`Health_mod`, 2) = 1.70);
