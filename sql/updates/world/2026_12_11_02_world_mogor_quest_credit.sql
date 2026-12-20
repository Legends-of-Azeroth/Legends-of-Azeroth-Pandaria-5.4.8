-- Credit Mogor's loot recipients when he dies, including ranged group members.
UPDATE smart_scripts
SET target_type = 27, target_param1 = 0
WHERE entryorguid = 18069 AND source_type = 0 AND id = 17
  AND event_type = 6 AND action_type = 15 AND action_param1 = 9977
  AND target_type = 18 AND target_param1 = 10;
