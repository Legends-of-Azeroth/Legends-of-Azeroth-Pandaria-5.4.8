-- Feronas Sindweller's visions: A Destiny of Flame and Sorrow 28218, The Skull of Gul'dan 28256, The Fall of Tichondrius 28257 (zone_felwood.cpp).
-- They have no objective of their own and were complete as soon as they were taken, and everybody who appears in them stood on Sindweller's Rise at
-- all times, unscripted, the demons hostile to players. On retail taking the quest starts the vision (hotfix of 2010-11-30: "Players should no longer
-- experience a client crash when accepting the quest"; Wowhead comments on the three quests), and the quest is complete at its end: an event quest
-- (AreaDescription "Arthas defeated", "Skull of Gul'dan obtained", "Tichondrius defeated"), like the escort quests.
DELETE FROM `quest_template_addon` WHERE `ID` IN (28218,28256,28257);
INSERT INTO `quest_template_addon` (`ID`,`PrevQuestID`,`SpecialFlags`,`ScriptName`) VALUES
(28218,28217,2,'quest_felwood_visions_of_illidan'),
(28256,28218,2,'quest_felwood_visions_of_illidan'),
(28257,28256,2,'quest_felwood_visions_of_illidan');
-- The order of the chain: warcraft.wiki.gg (previous and next of each quest) and a Wowhead comment on 28257
UPDATE `quest_template_addon` SET `PrevQuestID`=28257 WHERE `ID`=28261;

UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_felwood_vision_illidan' WHERE `entry` IN (47735,47819);
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_felwood_vision_foe' WHERE `entry` IN (47733,47917);

-- The static stand-ins (no TDB has them); the scripts summon them, for each player, at the same positions
DELETE FROM `creature_addon` WHERE `guid` IN (311348,311349,311351,311352,311353,311354,311355,311356,311357,311358,311359,311360,311361,311362);
DELETE FROM `creature` WHERE `guid` IN (311348,311349,311351,311352,311353,311354,311355,311356,311357,311358,311359,311360,311361,311362)
    AND `id` IN (47733,47735,47795,47800,47802,47812,47819,47917,48134,48135);
DELETE FROM `waypoint_data` WHERE `id` BETWEEN 311352 AND 311358;

-- Broadcast texts, in the order of the Wowhead comments; only the player whose vision it is hears them
DELETE FROM `creature_text` WHERE `CreatureID` IN (47733,47735,47819,47917,48134,48135);
INSERT INTO `creature_text` (`CreatureID`,`GroupID`,`ID`,`Text`,`Type`,`Language`,`Probability`,`Emote`,`Duration`,`Sound`,`SoundType`,`BroadcastTextId`,`TextRange`,`comment`) VALUES
(47733,0,0,'Are you certain of that, demon hunter? Are you certain your will is your own?',12,0,100,0,0,0,0,48017,5,'Arthas - A Destiny of Flame and Sorrow'),
(47733,1,0,'Come then. You''ll find that we''re evenly matched.',12,0,100,0,0,0,0,48019,5,'Arthas - A Destiny of Flame and Sorrow'),
(47733,2,0,'The dreadlord who commands this undead army is called Tichondrius.  He controls a powerful warlock artifact called the Skull of Gul''dan.  It is responsible for corrupting these forests.',12,0,100,0,0,0,0,48267,5,'Arthas - A Destiny of Flame and Sorrow'),
(47733,3,0,'Let''s just say that I have no love for Tichondrius, and the lord I serve would... benefit from the Legion''s downfall.',12,0,100,0,0,0,0,48025,5,'Arthas - A Destiny of Flame and Sorrow'),
(47735,0,0,'I am free after ten thousand years, yet still my own brother thinks I am a villain! I''ll show him my true power! I''ll show him that the demons have no hold over me!',12,0,100,0,0,0,0,48016,5,'Illidan Stormrage - A Destiny of Flame and Sorrow'),
(47735,1,0,'You reek of death, human. You''ll regret approaching me.',12,0,100,0,0,0,0,48018,5,'Illidan Stormrage - A Destiny of Flame and Sorrow'),
(47735,2,0,'We could go on fighting like this forever.  What is it you truly want?',12,0,100,0,0,0,0,48268,5,'Illidan Stormrage - A Destiny of Flame and Sorrow'),
(47735,3,0,'And you wish for me to steal it. Why?',12,0,100,0,0,0,0,48023,5,'Illidan Stormrage - A Destiny of Flame and Sorrow'),
(47735,4,0,'That is where the skull of Gul''dan is being kept! These paltry demons will not prevent me from claiming it!',12,0,100,0,0,0,0,48080,5,'Illidan Stormrage - The Skull of Gul''dan'),
(47735,5,0,'Now at least the demons will no longer corrupt the forests. But, if I claim this power as my own, I will become stronger than any of Archimonde''s lieutenants.',12,0,100,0,0,0,0,48081,5,'Illidan Stormrage - The Skull of Gul''dan'),
(47735,6,0,'Yes... the power should be mine!',12,0,100,0,0,0,0,48082,5,'Illidan Stormrage - The Skull of Gul''dan'),
(47735,7,0,'Now I am complete!',14,0,100,0,0,0,0,48083,5,'Illidan Stormrage - The Skull of Gul''dan'),
(47819,0,0,'Let''s see how confident you are against one of your own kind, dreadlord.',12,0,100,0,0,0,0,48124,5,'Illidan Stormrage - The Fall of Tichondrius'),
(47819,1,0,'It is I, Malfurion. This is what I''ve become.',12,0,100,0,0,0,0,48359,5,'Illidan Stormrage - The Fall of Tichondrius'),
(47819,2,0,'The leader of the undead has been destroyed, and the forests will heal in time.',12,0,100,0,0,0,0,48360,5,'Illidan Stormrage - The Fall of Tichondrius'),
(47819,3,0,'So be it... brother.',12,0,100,0,0,0,0,48361,5,'Illidan Stormrage - The Fall of Tichondrius'),
(47917,0,0,'What? Who are... you?',12,0,100,0,0,0,0,48362,5,'Tichondrius - The Fall of Tichondrius'),
(48134,0,0,'Foul demon! What have you done with my brother?',12,0,100,0,0,0,0,48356,5,'Malfurion Stormrage - The Fall of Tichondrius'),
(48134,1,0,'At the cost of your soul? You are no brother of mine! Begone from this place, and never set foot in our lands again!',12,0,100,0,0,0,0,48357,5,'Malfurion Stormrage - The Fall of Tichondrius'),
(48135,0,0,'No! Illidan, how could you?',12,0,100,0,0,0,0,48358,5,'Tyrande Whisperwind - The Fall of Tichondrius');
