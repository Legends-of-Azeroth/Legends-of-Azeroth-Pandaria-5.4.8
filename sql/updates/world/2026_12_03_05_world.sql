-- Golden Lotus daily quests (Jade Forest, Mistfall Village and Golden Pagoda): 19 daily quests have no quest giver row, so they cannot be picked up.
-- Cause: the creature_queststarter rows were never imported. Only quests whose Wowhead start npc is exactly one of the spawned quest givers
--   (58818 Cook Tope, 58819 Mayor Shiyo, 58820 Merchant Benny, 58911 Rook Stonetoe, 59337 Sun Tenderheart, 59338 Che Wildwalker, 58919 Anji
--   Autumnlight, 58920 Kun Autumnlight) are included. Starter rows only; the hand-in (ender) rows are not part of this update.
-- Source: Wowhead MoP Classic quest pages (Quick Facts Start npc).
-- Rollback: DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((58819,30190),(58819,30192),(58818,30193),(58818,30196),(59338,30232),(59338,30235),(59338,30236),(59338,30237),(59338,30238),(58920,30244),(58920,30245),(58919,30246),(58919,30264),(59337,30285),(59337,30286),(58911,30287),(58911,30289),(58911,30290),(58911,31293));
DELETE FROM `creature_queststarter` WHERE (`id`,`quest`) IN ((58819,30190),(58819,30192),(58818,30193),(58818,30196),(59338,30232),(59338,30235),(59338,30236),(59338,30237),(59338,30238),(58920,30244),(58920,30245),(58919,30246),(58919,30264),(59337,30285),(59337,30286),(58911,30287),(58911,30289),(58911,30290),(58911,31293));
INSERT INTO `creature_queststarter` (`id`,`quest`) VALUES
(58819,30190), -- Sprite Plight
(58819,30192), -- My Town, Its on Fire
(58818,30193), -- Meating Expectations
(58818,30196), -- Lushroom Rush
(59338,30232), -- Ruffling Some Feathers
(59338,30235), -- Quid Pro Quo
(59338,30236), -- Aetha
(59338,30237), -- The Pandaren Uprising Relived
(59338,30238), -- Return to Rest
(58920,30244), -- Along the Serpents Spine
(58920,30245), -- Lost Scouts
(58919,30246), -- Upon the Ramparts
(58919,30264), -- Enemy at the Gates
(59337,30285), -- Wu Kao Scouting Reports
(59337,30286), -- Backed Into a Corner
(58911,30287), -- Mogu Make Poor House Guests
(58911,30289), -- Freeing Mind and Body
(58911,30290), -- Stonebound Killers
(58911,31293);
