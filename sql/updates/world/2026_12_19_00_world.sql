
-- ----------------------------------------------------------------------------
-- 1. Leatherworking trainers — RegisterCreatureAI pattern
-- ----------------------------------------------------------------------------
-- npc_professions.cpp now registers the leatherworking trainer AI directly via
-- RegisterCreatureAI(npc_prof_leatherAI), so the script name is the AI class
-- name "npc_prof_leatherAI" instead of the old wrapper "npc_prof_leather".
-- Bind the six trainer templates to the new script name so the AI loads.
UPDATE `creature_template`
SET `ScriptName` = 'npc_prof_leatherAI'
WHERE `entry` IN (7866, 7867, 7868, 7869, 7870, 7871)
  AND `ScriptName` = 'npc_prof_leather';

-- ----------------------------------------------------------------------------
-- 2. Quest givers that start/end quests but lack UNIT_NPC_FLAG_QUESTGIVER (bit 0).
--    Without it, players cannot talk to these NPCs. Add only the QUESTGIVER bit
--    (npcflag | 1) so any other flags are preserved. Entry 58507 (Ace Longpaw)
--    already has the flag and is intentionally excluded.
-- ----------------------------------------------------------------------------
UPDATE `creature_template`
SET `npcflag` = `npcflag` | 1
WHERE `entry` IN (
  53565, -- Aspiring Trainee
  54586, -- Huojin Trainee
  54587, -- Tushui Trainee
  54631, -- Living Air
  54734, -- Master Li Fei
  55212, -- Shu
  55213, -- Shu
  55547, -- Water Splash Credit
  55548, -- Water Spirit Speak Credit
  55558, -- Shu
  56009, -- Vordraka, the Deep Sea Nightmare
  56159, -- Master Shang Xi
  56274, -- Guardian of the Elders
  56660, -- Ji Firepaw
  57740  -- Delivery Cart
)
  AND (`npcflag` & 1) = 0;

-- ----------------------------------------------------------------------------
-- 3. Fix orphaned ScriptName values for the Wandering Island (Shen-zin Su)
--    NPCs/bosses. These are NOT unported scripts: every one of them has a real
--    C++ AI class registered in this build (zone_wandering_island_*.cpp), but the
--    registered name carries an "AI" suffix (e.g. boss_li_fei_fightAI) while the
--    database stores the bare name (e.g. boss_li_fei_fight). That mismatch is what
--    triggers the "ScriptName ... no core script found" warnings. The correct fix
--    is to append the "AI" suffix so the stored name matches the registered AI --
--    clearing the name would instead disable the creature's intended AI.
--    battle_pay_* / wow_token_* orphans live in other tables and are left alone.
-- ----------------------------------------------------------------------------
UPDATE `creature_template` SET `ScriptName` = 'boss_li_fei_fightAI'                          WHERE `ScriptName` = 'boss_li_fei_fight';
UPDATE `creature_template` SET `ScriptName` = 'boss_vordrakaAI'                              WHERE `ScriptName` = 'boss_vordraka';
UPDATE `creature_template` SET `ScriptName` = 'boss_zhao_renAI'                              WHERE `ScriptName` = 'boss_zhao_ren';
UPDATE `creature_template` SET `ScriptName` = 'mob_aisa_pre_balon_eventAI'                   WHERE `ScriptName` = 'mob_aisa_pre_balon_event';
UPDATE `creature_template` SET `ScriptName` = 'npc_aysaAI'                                   WHERE `ScriptName` = 'npc_aysa';
UPDATE `creature_template` SET `ScriptName` = 'npc_aysa_in_wind_templeAI'                    WHERE `ScriptName` = 'npc_aysa_in_wind_temple';
UPDATE `creature_template` SET `ScriptName` = 'npc_aysa_lake_escortAI'                       WHERE `ScriptName` = 'npc_aysa_lake_escort';
UPDATE `creature_template` SET `ScriptName` = 'npc_frightened_windAI'                        WHERE `ScriptName` = 'npc_frightened_wind';
UPDATE `creature_template` SET `ScriptName` = 'npc_ji_end_eventAI'                           WHERE `ScriptName` = 'npc_ji_end_event';
UPDATE `creature_template` SET `ScriptName` = 'npc_master_shang_xiAI'                        WHERE `ScriptName` = 'npc_master_shang_xi';
UPDATE `creature_template` SET `ScriptName` = 'npc_master_shang_xi_after_zhaoAI'             WHERE `ScriptName` = 'npc_master_shang_xi_after_zhao';
UPDATE `creature_template` SET `ScriptName` = 'npc_master_shang_xi_thousand_staffAI'         WHERE `ScriptName` = 'npc_master_shang_xi_thousand_staff';
UPDATE `creature_template` SET `ScriptName` = 'npc_master_shang_xi_thousand_staff_escortAI'  WHERE `ScriptName` = 'npc_master_shang_xi_thousand_staff_escort';
UPDATE `creature_template` SET `ScriptName` = 'npc_nourished_yakAI'                          WHERE `ScriptName` = 'npc_nourished_yak';
UPDATE `creature_template` SET `ScriptName` = 'npc_rocket_launcherAI'                        WHERE `ScriptName` = 'npc_rocket_launcher';
UPDATE `creature_template` SET `ScriptName` = 'npc_shang_xi_air_balloonAI'                   WHERE `ScriptName` = 'npc_shang_xi_air_balloon';
UPDATE `creature_template` SET `ScriptName` = 'npc_shang_xi_choose_factionAI'                WHERE `ScriptName` = 'npc_shang_xi_choose_faction';
UPDATE `creature_template` SET `ScriptName` = 'npc_shen_healerAI'                            WHERE `ScriptName` = 'npc_shen_healer';
UPDATE `creature_template` SET `ScriptName` = 'npc_shu_water_spiritAI'                       WHERE `ScriptName` = 'npc_shu_water_spirit';
UPDATE `creature_template` SET `ScriptName` = 'npc_trainee_nimAI'                            WHERE `ScriptName` = 'npc_trainee_nim';
UPDATE `creature_template` SET `ScriptName` = 'npc_tushui_monkAI'                            WHERE `ScriptName` = 'npc_tushui_monk';

-- ----------------------------------------------------------------------------
-- 4. Fix spell_mage_polymorph binding to the real Polymorph spells in this DBC.
-- ----------------------------------------------------------------------------
-- The spell_mage_polymorph script (AuraScript, EFFECT_1 / SPELL_AURA_TRANSFORM)
-- changes the Polymorph display model based on the mage's Polymorph glyphs
-- (Penguin / Monkey / Porcupine / Bear Cub) and removes DoTs with the Glyph of
-- Polymorph. Its logic is correct and matches the MoP client; the bug is only
-- in the spell_script_names binding.
--
-- Commit f8447abdf (#521) bound the script to the vanilla Polymorph IDs
-- (118, 12979-12984), assuming those were the Polymorph ranks/variants. In this
-- DBC those IDs have been remapped to unrelated spells, verified against
-- Wowhead MoP:
--     12980 = Simple Teleport
--     12981 = Undead Slayer 39
--     12982 = Shatter
-- The real Polymorph spells in this DBC (all carry EFFECT_1 = SPELL_AURA_TRANSFORM)
-- are:
--     118   = Polymorph (base sheep)
--     28271 = Polymorph (Turtle)
--     28272 = Polymorph (Pig)
-- Rebind the script to those, and drop the stale vanilla-ID bindings.

-- Drop the stale vanilla-ID bindings (12979-12984 are not Polymorph here).
-- 118 is kept because it is the genuine base Polymorph.
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (12979, 12980, 12981, 12982, 12983, 12984)
  AND `ScriptName` = 'spell_mage_polymorph';

-- Bind the script to the real Polymorph spells. 118 is re-inserted so the
-- statement is idempotent; 28271/28272 gain the binding they were missing.
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (118, 28271, 28272)
  AND `ScriptName` = 'spell_mage_polymorph';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(118,   'spell_mage_polymorph'),
(28271, 'spell_mage_polymorph'),
(28272, 'spell_mage_polymorph');
