-- ============================================================================
-- Spell script binding fixes — DBC target/aura mismatches
-- ============================================================================

-- ---------------------------------------------------------------------------
-- 1. Onyxia Lightning Discharge (77827): remove wrong binding.
--    77827 is Tail Lash, not a lightning discharge. The four discharge
--    spells (77939/77942/77943/77944) carry TargetB=15 and are bound
--    separately. Removing 77827 clears the Target mismatch warning.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 77827
  AND `ScriptName` = 'spell_onyxia_lightning_discharge';

-- ---------------------------------------------------------------------------
-- 2. Dart (119311 / 119338): remove wrong bindings.
--    Both are Stream of Blades, not Dart. The real Dart is 120142
--    (TargetB=15). The C++ script now registers TARGET_UNIT_SRC_AREA_ENEMY.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (119311, 119338)
  AND `ScriptName` = 'spell_dart';

-- ---------------------------------------------------------------------------
-- 3. Shado-Pan Apparitions (111698): remove wrong binding.
--    111698 is the periodic trigger aura (aura 23, triggers 112060) with no
--    area target. The script (absorb aura + area target filter) belongs on
--    112060 only (aura 69, TargetB=7). Removing 111698 clears both the Aura
--    and Target mismatch warnings.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 111698
  AND `ScriptName` = 'spell_shadopan_apparitions';

-- ---------------------------------------------------------------------------
-- 4. Rimok Bombard (120202): bind the area-target filter to the triggered
--    damage spell.
--    120559 is the periodic trigger aura (aura 23) that casts 120202 on a
--    random player. The SpellScript filters players out of the area target,
--    which belongs on 120202 (TargetB=7), not on 120559. The C++ loader was
--    split: spell_rimok_saboteur_bombard keeps only the AuraScript, and the
--    new spell_bombard_rimok loader carries the SpellScript.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 120202
  AND `ScriptName` = 'spell_bombard_rimok';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (120202, 'spell_bombard_rimok');

-- ---------------------------------------------------------------------------
-- 5. Dark of Night fixate (123742): move the binding from the trigger aura
--    to the triggered damage spell.
--    123740 is the periodic trigger aura (aura 23) that casts 123742. The
--    fixate SpellScript (sort by distance, keep closest) targets the area
--    effect, which belongs on 123742 (TargetB=7), not on 123740.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 123740
  AND `ScriptName` = 'spell_dark_of_night_fixate';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (123742, 'spell_dark_of_night_fixate');

-- ---------------------------------------------------------------------------
-- 6. Light Wall cosmetic (102627 -> 102629): rebind to the real Sacred Wall.
--    102627 has no effects in the DBC, so the script's area-target filter
--    never matched. 102629 (Sacred Wall) is the Hour of Twilight Light Wall
--    spell: EFFECT_0 Apply Aura (DUMMY) with TargetA=38
--    (TARGET_UNIT_NEARBY_ENTRY). The C++ script now registers that target.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 102627
  AND `ScriptName` = 'spell_light_wall_cosmetic';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (102629, 'spell_light_wall_cosmetic');

-- ---------------------------------------------------------------------------
-- 7. Demonic Gateway (113828 -> 113886): rebind the green gateway.
--    113828 is Healing Touch (a heal), not the green gateway. The purple
--    gateway is 113890 (TargetA=125), the green gateway is 113886
--    (TargetA=138). The C++ script registers both destination targets.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 113828
  AND `ScriptName` = 'spell_warl_demonic_gateway_summon';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (113886, 'spell_warl_demonic_gateway_summon');

-- ---------------------------------------------------------------------------
-- 8. Sap Residue (120070): remove the wrong binding.
--    120070 is the triggered Script Effect with TargetB=7, while the area
--    target filter (4 yards, keeps Jinbak) belongs on 119941 (TargetB=15).
--    The C++ script now registers EFFECT_0 TARGET_UNIT_SRC_AREA_ENEMY.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 120070
  AND `ScriptName` = 'spell_sap_residue';

-- ---------------------------------------------------------------------------
-- 9. Titan Gas (116779): remove the wrong binding.
--    116779 is the trigger aura chain (aura 23) with no area target. The
--    destination filter belongs on 116803 (TargetB=7). The C++ script now
--    registers EFFECT_0 TARGET_UNIT_SRC_AREA_ENTRY.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 116779
  AND `ScriptName` = 'spell_titan_gas';

-- ---------------------------------------------------------------------------
-- 10. Crossbow Xin (120124 -> 120142): rebind to the real Dart.
--     120124 is Healing Potion (TargetA=1, no area target). The crossbow's
--     damage spell is Dart 120142 (TargetB=15). The C++ script's Validate
--     checks SPELL_DART_DAMAGE (120142).
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 120124
  AND `ScriptName` = 'spell_crossbow_xin';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (120142, 'spell_crossbow_xin');

-- ---------------------------------------------------------------------------
-- 11. Brawlers Guild Rain Dance (124860 -> 124864): rebind to the rain
--     missile.
--     124860 (Rain Dance) applies periodic trigger auras (aura 23) with no
--     destination target. The rain missile 124864 (Trigger Missile) carries
--     the destination target (TargetA=72, TARGET_DEST_CASTER_RANDOM). The
--     C++ script now registers only EFFECT_0.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 124860
  AND `ScriptName` = 'spell_brawlers_guild_rain_dance';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (124864, 'spell_brawlers_guild_rain_dance');

-- ---------------------------------------------------------------------------
-- 12. Timeless Isle Crane Wings (26013): remove the wrong binding.
--     26013 is Deserter, not Crane Wings. The real Crane Wings is 144385
--     (EFFECT_0 Apply Aura: Feather Fall, aura 105). The C++ AuraScript now
--     registers SPELL_AURA_FEATHER_FALL.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 26013
  AND `ScriptName` = 'spell_timeless_isle_crane_wings';

-- ---------------------------------------------------------------------------
-- 13. Ring of Frost (113724 -> 136511): rebind the AuraScript to the
--     periodic trigger aura.
--     113724 (Ring of Frost talent) is EFFECT_0 SUMMON + EFFECT_1
--     TRIGGER_SPELL(136511), with no aura. The AuraScript (OnEffectPeriodic
--     SPELL_AURA_PERIODIC_TRIGGER_SPELL) belongs on 136511, the aura that
--     periodically triggers the freeze (EFFECT_0 Apply Aura: Periodically
--     trigger spell, aura 23). Wowhead MoP confirms 136511 is the ring's
--     periodic trigger.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 113724
  AND `ScriptName` = 'spell_mage_ring_of_frost';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (136511, 'spell_mage_ring_of_frost');

-- ---------------------------------------------------------------------------
-- 14. Strikes of Opportunity (76858 -> 76838): rebind the AuraScript to the
--     talent aura.
--     76858 (Opportunity Strike) is the triggered damage spell
--     (Normalized Weapon Damage + Weapon %), with no aura. The AuraScript
--     (OnEffectProc SPELL_AURA_DUMMY) belongs on 76838 (Mastery: Opportunity
--     Strike), the talent aura that procs the strike (EFFECT_0 Apply Aura:
--     Dummy, aura 4). TC434 binds the same script to 76838.
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` = 76858
  AND `ScriptName` = 'spell_warr_strikes_of_opportunity';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (76838, 'spell_warr_strikes_of_opportunity');

-- ---------------------------------------------------------------------------
-- 15. Deterrence (110617 / 110618 / 67801): split the AuraScript into a
--     druid melee version and a hunter ranged version.
--     110617 (Druid Deterrence) carries EFFECT_0 Apply Aura: Mod Attacker
--     Melee Hit Chance (aura 184). 110618 / 67801 (Hunter Deterrence) carry
--     EFFECT_1 Apply Aura: Mod Attacker Ranged Hit Chance (aura 185). The
--     single script registered EFFECT_ALL for both auras, so each spell
--     failed the per-effect aura check. The C++ scripts are now split:
--     spell_dru_deterrence (EFFECT_0, aura 184) and spell_hunt_deterrence
--     (EFFECT_1, aura 185).
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (110617, 110618, 67801)
  AND `ScriptName` = 'spell_hunt_deterrence';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (110617, 'spell_dru_deterrence'),
       (110618, 'spell_hunt_deterrence'),
       (67801,  'spell_hunt_deterrence');
