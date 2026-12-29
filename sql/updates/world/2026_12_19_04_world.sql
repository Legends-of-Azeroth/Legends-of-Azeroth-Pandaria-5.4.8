-- ============================================================================
-- Spell script binding fixes — Demonic Gateway summon split
-- ============================================================================

-- ---------------------------------------------------------------------------
-- 1. Demonic Gateway summon (113886 / 113890): split the destination
--    target-select script so each gateway binds only its own target.
--    113890 (purple) uses TARGET_UNK_125, 113886 (green) uses
--    TARGET_UNK_138. The single script registered both hooks, so each
--    spell failed the per-target check for the other gateway's hook.
--    The C++ scripts are now split: spell_warl_demonic_gateway_summon
--    (113890, target 125) and spell_warl_demonic_gateway_summon_green
--    (113886, target 138).
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names`
WHERE `spell_id` IN (113886, 113890)
  AND `ScriptName` IN ('spell_warl_demonic_gateway_summon', 'spell_warl_demonic_gateway_summon_green');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
VALUES (113890, 'spell_warl_demonic_gateway_summon'),
       (113886, 'spell_warl_demonic_gateway_summon_green');
