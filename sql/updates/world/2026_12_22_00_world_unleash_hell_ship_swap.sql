-- ============================================================================
-- Quest 31732 "Unleash Hell" - follow-up 15
-- ----------------------------------------------------------------------------
-- In-game testing showed the two ships were mapped backwards: bombing the
-- Bladefist Reaper completed Stygian Scar and vice versa. Swap the kill
-- credit entries used by the ship explosives.
-- ============================================================================

UPDATE `smart_scripts`
SET `action_param1` = 66401, `comment` = 'Ship 1 Explosives - On Death - Credit Stygian Scar'
WHERE `entryorguid` = 66530 AND `source_type` = 0 AND `id` = 0;

UPDATE `smart_scripts`
SET `action_param1` = 66400, `comment` = 'Ship 2 Explosives - On Death - Credit Bladefist Reaper'
WHERE `entryorguid` = 66559 AND `source_type` = 0 AND `id` = 0;
