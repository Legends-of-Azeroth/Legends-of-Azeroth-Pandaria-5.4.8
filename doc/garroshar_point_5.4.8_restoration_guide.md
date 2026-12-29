# Garrosh'ar Point - Alliance Intro Restoration Guide (5.4.8)

This guide documents the retail 5.4.8 behaviour of the Alliance Garrosh'ar Point
quest chain, what the current world database implements, and what is still
missing. It is focused on **31735 "The Right Tool For The Job"**, but the
neighbouring quests are covered because their phases and spawn sets are shared.

## 1. Sources

- 5.4.8 client DBC: `Spell.dbc`, `SpellEffect.dbc`, `SpellRadius.dbc`,
  `TaxiPathNode.dbc`, `AreaTable.dbc`.
- Base world dump: `sql/downloads/world_548_20240722.sql`.
- Warcraft Wiki quest pages (5.4.8-era text):
  - <https://warcraft.wiki.gg/wiki/Unleash_Hell>
  - <https://warcraft.wiki.gg/wiki/Touching_Ground_(Alliance)>
  - <https://warcraft.wiki.gg/wiki/The_Right_Tool_For_The_Job>
- Live world database on the PTR-Build server.

The client is 5.4.8 (18414). Where a wiki page has been rewritten for a later
expansion, only the parts describing the 5.4.8 scene were used.

## 2. Current state at a glance

| Quest | Name | State |
| --- | --- | --- |
| 31732 | Unleash Hell | Working (gyrocopter, turret, torpedo credits, ship credits) |
| 31733 | Touching Ground | Parachute slow-fall fixed; ground Sully restored. Rogers speech / paratroopers missing |
| 31734 | Welcome Wagons | War Wagons restored in phase 1702 |
| 31735 | The Right Tool For The Job | **Partly working: barricade visuals and flare-gun chain missing** |
| 31736 | Envoy of the Alliance | NPC Sunke Khang present in phase 0 |
| 31737 | The Cost of War | Sha Haunts/Harbingers restored in phase 1702 |
| 31738 | Pillaging Peons | Twinspire Peons present |

## 3. Phase model

The 5.4.8 base data has almost no Pandaria `phase_area` rows; the modern sniff
import filled them in. The following phases are used by this chain:

| Phase | Comment | Current rule |
| --- | --- | --- |
| 1685 | Horde at Garrosh'ar Point + Skyfire deck crew | 29547 rewarded, not 31736 rewarded |
| 1708 | Spawned player gyrocopter | 29547 rewarded, not 31732 rewarded |
| 1780 | Skyfire deck crew | 29548 taken, not rewarded |
| 1666 | Bombing-run Horde | 31732 taken, not rewarded (added by us) |
| 1702 | Post-bombing ground set | 31732 rewarded (added by us) |
| 1724 | Rell at dock entrance | 31732 rewarded, 31735 not complete/rewarded |
| 1725 | Rell at end of dock | 31732 rewarded, 31735 complete |

`1702` contains the restored 5.4.8 ground set: Sha Haunts/Harbingers, war
wagons, barricades, Ga'trul, gear-greasers, a smaller Horde garrison and the
ground Sully.

## 4. Quest-by-quest notes

### 31732 Unleash Hell

Retail: the player rides a Skyfire Gyrocopter and uses Torpedo Rocket on the
Garrosh'ar troops and the two Horde destroyers.

Implemented:
- Turret control seat and vehicle UI.
- `130721` Torpedo Rocket credits: 3x 66398 and 1x 66397 per hit
  (`TARGET_UNIT_CASTER_AND_PASSENGERS`, target 105).
- Ship credit through the ship explosives.
- Attack run built from the retail taxi paths 3516/3515/3545/3546/3549/3550/
  3552/3551/3553.

Known caveats:
- The client quest cache can keep the old `1/1` objective display. Delete
  `Cache/WDB/enUS/QuestCache.wdb` with the client closed.
- The ship-to-objective mapping was determined empirically; it is not in the
  client data.

### 31733 Touching Ground

Retail:
- Rogers gives a speech to nine Alliance Paratroopers on deck.
- The player interacts with a parachute at the side of the ship.
- The player jumps, circles over Garrosh'ar Point and lands north of it next to
  Sully, who is tinkering with a broken shredder.
- Turn in to Sully on the ground.

Current:
- Skyfire Parachute applies `44795` (feather fall) instead of teleporting;
  auras are removed after landing.
- Ground Sully is at the 5.4.8 dump position `-564.589, -1595.41, 14.1616`
  (phase 1702), stationary.
- Missing: the paratrooper formation, Rogers' speech, phases 1787/2117 and the
  parachute descent path.

### 31734 Welcome Wagons

Objective: destroy 5 Horde War Wagons (66339). The 5.4.8 dump has 9 spawns;
they are restored in phase 1702.

### 31735 The Right Tool For The Job

See section 5.

### 31736 Envoy of the Alliance

Objective: find Sunke Khang (65910). Spawn exists in phase 0 at
`-284.08, -1805.15, 61.59`.

### 31737 The Cost of War

Objectives: 15 Sha Haunts (66423) and 5 Sha Harbingers (66424). The restored
ground set has 40 Haunts and 15 Harbingers in phase 1702.

### 31738 Pillaging Peons

Objective: 12 Twinspire Peons (59979). 63 spawns exist in phase 0.

## 5. Quest 31735 "The Right Tool For The Job" - deep dive

### 5.1 Retail flow

1. Rell Nightwind (54617) offers the quest at the dock entrance,
   `-764.36, -1696.83, 10.41` in phase 1702.
2. Rell gives **Sully's Flaregun** (item 89624).
3. East of Rell is a dock with two barricades. A powder keg is behind each.
4. The player gets close to a barricade and uses the flaregun.
5. The barricade explodes. A Garrosh'ar Grunt runs out from behind it and
   must be killed.
6. Repeat for the second barricade.
7. The player follows the dock to Ga'trul (66396). On approach he says:
   "By our sweat and your blood, this land WILL be ours!", teleports away and
   Rell runs in.
8. On completion a long cinematic plays: Rell reports to Rogers, marines fire
   on unarmed swimming grunts, Rell is overcome by the Sha, Taran Zhu cleanses
   him, and the two talk.
9. Rell is the ender at `-830.58, -1800.87, 4.28`.

### 5.2 Object and NPC inventory

| Entry | Name | Role | DB state |
| --- | --- | --- | --- |
| 54617 | Rell Nightwind | Quest start | Phase 1724 at dock entrance |
| 66407 | Rell Nightwind | Quest end | Phase 1725 at end of dock |
| 66383 | Barricade 1 Target Bunny | Objective 1 anchor | Spawned at `-772.68, -1748.49, 12.85` |
| 66384 | Barricade 2 Target Bunny | Objective 2 anchor | Spawned at `-819.25, -1762.69, 11.21` |
| 66396 | Ga'trul | Objective 3 NPC | Spawned at `-833.63, -1798.49, 4.62` |
| 66388/66571 | Barricade Missile Bunny | Explosion missile anchor | Not spawned (summoned) |
| 66389/66572 | Barricade Explode Bunny | Explosion anchor | Not spawned (summoned) |
| 89624 | Sully's Flaregun | Provided item | Exists, spell `130546` |
| 215683 | Horde Barricade | Intact barricade visual | Spawned at both bunnies, phase 1702 |
| 215687 | Barricade Supports | Supports visual | Spawned at both bunnies, phase 1702 |
| 215693/215694 | Barricade Supports - Burning | Destroyed visual | Summoned by the flaregun script |

### 5.3 Spell chain (5.4.8 client data)

| Spell | Name | Effect |
| --- | --- | --- |
| 130546 | Sully's Flaregun | dummy, target 38 `TARGET_UNIT_NEARBY_ENTRY` |
| 130545 | Sully's Flaregun Effect | dummy, target 8 `TARGET_UNIT_DEST_AREA_ENTRY` |
| 130547 | Blown Barricade | trigger missile 130548, target 47 `TARGET_DEST_CASTER_FRONT` |
| 130548 | Wood Explosion | dummy, target 87 `TARGET_DEST_DEST` |
| 130553/130554/130579/130580 | Summon Barricade Missile Bunny 1-4 | summon 66388 |
| 130605/130606 | Trigger Barricade Missile Bunnies 1-4 | periodic trigger of the summon spells |
| 130558/130581 | Summon Barricade Explode Bunny 1-2 | summon 66389 |
| 130561 | Barricade Explosion | dummy, target 72 |
| 130562 | Rapid Barricade Explosions | periodic trigger 130561 |
| 130862/130876/130879/130880/130884/130885 | Summon Barricade Missile Bunny 1-6 | summon 66571/66577 |
| 130863/130881/130886 | Trigger Barricade Missile Bunnies | periodic trigger |
| 130864/130882/130887 | Summon Barricade Explode Bunny | summon 66572 |
| 130623 | Ga'trul Confronted | kill credit 66396, target caster |
| 130625 | Ga'trul Teleport | dummy, target 18 |
| 130626 | Summon Ga'trul | summon 66406 and a gameobject 215394 |
| 130954 | Ga'trul Phase Shift | phase aura, phase 1725 |
| 130489 | Ga'trul's Gaze | dummy, target 18/8 |
| 71495 | Explosion Visual | dummy, target 18 |

No `spell_script_names` rows exist for any of these spells in either the base
dump or the live database. The retail core must have handled the chain in C++.

### 5.4 Existing SmartAI

`66383` and `66384`:

```
On spell hit (event 8, spell 130546) -> CALL_TIMED_ACTIONLIST 6638300 / 6638400
Linked (61)                        -> Cast 71495 Explosion Visual on self
```

Action lists:

```
6638300: CALL_KILLEDMONSTER 66383 on action invoker
6638400: CALL_KILLEDMONSTER 66384 on action invoker
```

The flaregun's `TARGET_UNIT_NEARBY_ENTRY` (38) has no entry conditions in the
client data, so it can pick any nearby unit. The correct 5.4.8 behaviour is
reproduced by adding implicit-target conditions for spell 130546, effect 0:

```
SourceType 13 (SPELL_IMPLICIT_TARGET), SourceGroup 1, SourceEntry 130546
  ElseGroup 0: CONDITION_OBJECT_ENTRY_GUID (31) TypeID 3 entry 66383
  ElseGroup 1: CONDITION_OBJECT_ENTRY_GUID (31) TypeID 3 entry 66384
```

With those conditions the flare can hit a barricade bunny, but the nearby
target selection is still not guaranteed. The `spell_sully_flaregun` script
therefore finds the nearest live barricade bunny within 40 yards, calls its
SmartAI `SpellHit` handler with 130546 directly (credit + `71495`), removes the
matching intact barricade and summons the burning supports.

`66396` Ga'trul:

```
OOC_LOS (10, hostility 0/1, range 10) -> CALL_TIMED_ACTIONLIST 6639600
Linked (61)                          -> CALL_KILLEDMONSTER 66396 on action invoker
6639600: Talk 0 on self
```

So the objective credit is already wired to the death of the target bunnies
and to approaching Ga'trul. The missing part is what destroys the bunnies and
shows the barricades.

### 5.5 Missing pieces

Status after `2026_12_22_05_world_right_tool_barricades.sql`:

1. ~~**Intact barricade visuals** at the two target bunnies.~~
   Implemented: gameobjects `215683` at both bunny positions in phase 1702.
2. **Powder kegs** behind the barricades (visual only; the wiki describes them).
3. ~~**Flaregun targeting**~~ Fixed with implicit-target conditions on
   130546 plus `spell_sully_flaregun`, which invokes the bunny's SPELLHIT
   handler directly.
4. **Explosion chain**: only the bunny SmartAI `71495` visual is used; the full
   missile/explode bunny sequence is not.
5. **Grunts spawning behind the barricades.** Not implemented.
6. ~~**Burning support visuals after destruction.**~~ Implemented by the
   flaregun script with `215693`.
7. **Ga'trul exit**: teleport visual and phase shift (`130625`, `130954`)
   added to his action list.
8. ~~**Completion cinematic**~~ Implemented by adding the missing
   `scene_template` row: `SceneId 91 -> ScriptPackageID 241`. Quest 31735's
   `RewardDisplaySpell` is `131014 "Cut Scene - Naval Finale"`
   (`SPELL_EFFECT_PLAY_SCENE_ID`, MiscValue 91), and the client package is
   `Jade Forest - Garroshar Point - Naval Finale`. Taran Zhu (phase 1726)
   appears when the quest is rewarded.
9. ~~**Provided flaregun**~~ `quest_template_addon.ProvidedItemCount` is 1 in
   the live DB, so item 89624 is provided.

### 5.6 Proposed correction

#### Step 1 - barricade visuals

Spawn gameobjects in phase 1702. The positions are Wow-Pro's retail map pins
(45.51,95.20 and 45.94,95.83) converted with the Jade Forest `WorldMapArea`
bounds (x `-1002.084..3652.083`, y `-5531.25..1452.083`):

```
barricade 1: 215683 + 215687 (-778.684, -1726.383, 10.0, o=1.84081)
barricade 2: 215683 + 215687 (-808.011, -1755.460, 9.5,  o=3.22703)
```

The same conversion reproduces the known Rell and Sully positions within a few
yards.

The Rell spawns are split by phase: 54617 at the dock entrance in phase 1724
(quest not complete) and 66407 at the end of the dock in phase 1725 (objectives
complete).

#### Step 2 - flaregun script

Create a `SpellScript` for `130546`:

- Find the nearest live creature 66383 or 66384 within ~40 yards of the
  player, preferably in front.
- If none, return.
- Find the nearest gameobject 215683 within 15 yards of that bunny.
- Cast `71495` at the bunny position.
- Despawn the intact barricade and spawn `215693`/`215694` (burning supports)
  at the same position.
- Summon a Garrosh'ar Grunt (66398) behind the barricade.
- Kill the target bunny (`player->Kill(bunny, false)`), which runs the existing
  SmartAI death list and credits 66383/66384.

This gives the correct objective credit and a visible barricade destruction
without needing the full 30-spell retail visual chain.

#### Step 3 - optional full visual chain

If the retail explosion sequence is wanted, script `130546` to cast `130545`
on the bunny, and trigger `130605`/`130606` (missile bunny summoners) followed by
`130562` (rapid explosions) and the matching explode-bunny summoner. This is
cosmetic and can be added after the gameplay path works.

#### Step 4 - Ga'trul

- Keep the existing OOC_LOS credit.
- On credit, cast `130625` (teleport visual) and `130954` (phase shift) on
  Ga'trul before he despawns.
- Spawn Rell next to the player if he is not already there.

#### Step 5 - cinematic

The completion scene is a separate scene script. It can be omitted for
gameplay, or implemented with a `SceneScript` if the scene data exists in the
client.

### 5.7 Testing checklist

1. Accept 31735 from Rell in phase 1702.
2. Confirm Sully's Flaregun is in the bags.
3. Walk to barricade 1. It is visible.
4. Use the flaregun near it:
   - explosion visual,
   - barricade disappears / burning supports appear,
   - a grunt spawns,
   - objective 1 completes on the death of the bunny.
5. Repeat at barricade 2.
6. Walk to Ga'trul: he speaks, teleports, objective 3 completes.
7. Turn in to Rell.

## 6. Open questions

- Which exact gameobject entries did retail use for the intact barricade and
  powder keg? `215683`/`215687`/`215693`/`215694` are the best 5.4.8 matches
  available in the DB.
- Did retail show the barricade as a gameobject, a creature, or part of the
  WMO? No matching spawn exists in the base dump, so it was likely summoned.
- The full Rell/Taran Zhu cinematic is out of scope until the gameplay path is
  solid.
