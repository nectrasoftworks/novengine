# Radio hail (R22) — PE reverse

**Date:** 2026-07-30 · **Confidence:** A (decomp + Bible + CE data)
**PE anchors:** `HailShip` `00454910` (exported) · comm dialog
`0047e470` (DLOG/DITL **1007**) · response picker `004828c0` ·
stellar comm `00480030` · përs mission offer `00441b40` / `00442510`.

## The gate (`00454910`)

Checked in this order — the player's own state first:

| Condition | Result |
|-----------|--------|
| player cloaked (`0046c7a0`), disabled (`004688e0`), or hyper countdown `+0x50` past `DAT_00575538` | error beep, nothing sent |
| no target (`+0x70 == -1`) — or the stellar-hail keys are held | stellar branch (below) |
| target's hyper countdown running, target **alive** | STR# 2002 idx **0x36** "Unable to send hail - target ship is entering hyperspace." |
| target's hyper countdown running, target **disabled** | STR# 2002 idx **0x35** "No response." |
| target class `0x2ff` (FX pseudo-ship), disabled, or person `0x3ff` (Captain Hector) | "No response." |
| government silence (below) | "No response." |
| otherwise | channel opens → comm dialog |

**Government silence.** PE evaluates it unless the ship is the
player's own escort with no mission (`+0x9a != 0 || +0xc8d2 != -1`),
and checks *two* governments: the ship's own (`+0x98`) and the ship
type's inherent-attributes govt (`class+0x9f6`). The Bible names the
bits: gövt **Flags 0x0400** "Can't hail ships of this govt" and
**Flags2 0x0008** "don't respond with greetings when hailed" — both
documented as inherited through a ship type's inherent govt.

**Stellar branch.** With a stellar selected (`+0x6a == 2`), PE refuses
with "No response." when the stellar is uninhabited (flags 0x20), is a
hypergate/wormhole (flags2 0x3000), or fails `0046e3f0`; otherwise it
opens the stellar comm dialog `00480030`.

## Responses (`0047e470` → `004828c0`)

The comm dialog rolls `rand(5)` once when it opens and reads

```
STR# 3000 index = msg * 5 + variant + 1        (msg < 0x26)
STR# 3001 index = msg * 5 + variant - 0xbd     (msg >= 0x26)
```

so every message class has **five** interchangeable variants. Verified
classes from CE data:

| msg | Text (variant 0) |
|----:|------------------|
| 0 | "Channel open." |
| 1 | "No response." |
| 2 | "What is it you want?" |
| 3 | "Calling to beg for your life?" (an attacker) |
| 4 | "What can I do for you?" |
| 5 | "What can I do for you, sir?" |

### The button map — settled

The dialog is DLOG/DITL **1007**: 11 user items plus the "Ship
Identifier" static text; the buttons are drawn by the game, not
labelled in the resource. Three sources agree there are exactly
**three** buttons, and earlier notes here (mine) wrongly implied more:

1. `0047e470` tests its item variable against only **1, 2 and 3** —
   there is no fourth branch anywhere in its 594 lines.
2. DITL 1007's items 1–3 are a stack of three equal 166×26 rects at
   the top left (y 125–151, 153–179, 181–207); the rest are display
   areas.
3. The Bible names button 2 in the singular — *"the request
   assistance / **beg for mercy** button is disabled"* (gövt Flags2
   0x0001). "Request assistance" and "beg for mercy" are the same
   button, worded for context.

| # | Button | Engine |
|---|--------|--------|
| 1 | Close the channel | ends the exchange |
| 2 | Request assistance / beg for mercy — **and the bribe path** when the target is attacking you | Shift+Y (assist) and Ctrl+Y (bribe) |
| 3 | Ask for information; the escort command menu for your own escort | Alt+Y, with D to dismiss |

So "beg-for-mercy" and "demand-surrender" are not missing buttons —
they are button 2's behaviour against a hostile, which is the bribe
exchange, already implemented.

## Engine mapping

`nov_hail` ports the gate verbatim (`nov_hail_try`) and the response
lookup (`nov_hail_message`); the `y` key hails the nearest ship in
space, prints the picked STR# 3000 line, and falls back to the exact
STR# 2002 strings for the two refusal cases. 21 unit tests cover every
branch above, including the escort exemption and the five-variant
indexing.

## Mood and the assistance request (button 2)

The dialog rolls a **mood/price multiplier** the moment the channel
opens: `(GameRandom(0x29) + 0x50) × 0.01` (0.80–1.20), then a 1-in-5
chance of −0.5 and otherwise a 1-in-5 chance of +0.5, giving a final
0.30–1.70. The bands drive which line you hear:

| Mood | Band | Reply |
|------|------|-------|
| < 0.8 (`_DAT_005758c0`) | good | 0x17 "You're lucky - I'm in a good mood today." |
| 0.8–1.2 (`_DAT_005758c8`) | normal | 0x1c "…I'll give you some help, but it'll cost you." / 0x12 "You'll have to pay me first." |
| > 1.2 | bad | 0x18 "I'm in a bad mood today, so it's going to cost you." |

Outcome messages: 0x1d "Okay, I'm on my way." (agrees), 0x1f "Ha ha
ha. What a comedian." (refuses), 0x0c "…come back when you actually
have some money." Player wealth is `credits × 5e-07`
(`_DAT_005758a8`), so a zero result means "too poor to bother with";
fuel below 100 (`_DAT_005758d0`) is what makes a refuel request valid.

Engine: `nov_hail_mood`, `nov_hail_mood_band` and `nov_hail_assist`
port these exactly; **Shift+Y** requests assistance after the
greeting, and a ship that agrees breaks off and turns friendly.

## The four comm predicates (decompiled)

| PE | Meaning |
|----|---------|
| `FUN_0040f780` **IsAttackingMe** | alive, not disabled, not the player's own escort (`+0x9a != 0`), has a target that is hostile to the player (`00464a90`), and either it belongs to a defense fleet (`+0x8c != -1`) or its target *is* the player with an order outside the busy set |
| `FUN_00411270` **IsBusy** | order not in {0 HiJack, 1 GoStel, 2 HypOut, 7 Inspect, 0x14} |
| `FUN_0040fc00` **IsUnderAttack** | some other live ship is targeting it with a non-busy order |
| `FUN_0040fd20` **WillHelpMe** | 0 when it is attacking you; 1 when it is your own escort or its government is an ally (`0046e860`); otherwise decided from your legal record in that government's space |

The busy-order exclusion set shared by the first and third is
{5 GoHome, 7 Inspect, 9 Refuel, 10 FlyPr, 0xb HypPr, 0xc Protect,
0xf Repair, 0x12}.

PE's "do you actually need help" test is **fuel-based**: your fuel
below 100 with a real tank, or you are disabled — not hull damage.
(My first cut used an armour threshold; the decomp corrected it.)

## Bribing an attacker

An attacking ship can be paid off when its government allows it —
Bible gövt **Flags 0x2000** "Freighters will take bribes" (AiType < 3)
and **0x0200** "Warships will take bribes" (AiType > 2); PE splits on
exactly that AiType boundary. Person **0x3fe** always refuses.

PE announces the mood band first (0x17 / 0x12 / 0x18), then opens the
amount entry and branches on its result:

| Result | Line | Effect |
|--------|------|--------|
| paid | 0x14 "A pleasure doing business with you." | `00410670` — it hyper-outs, and its AiType is forced to **1** (wimpy trader), so it stops attacking |
| insulting offer | 0x1e "What? How dare you! Prepare to die!" | `00410700` — it attacks |
| cancelled | 0x0c "…come back when you actually have some money." | nothing |

Engine: `nov_hail_bribable` / `nov_hail_bribe_demand` / `nov_hail_bribe`
port this; **Ctrl+Y** on a hostile pays it off, deducts the credits and
applies both PE effects.

## Assistance dispatch — the repair ship

When a ship agrees to help, PE dispatches it (`00410c30` refuel /
`00410c70` repair — identical except for the order):

```
grudge +0x96 = 0        hyper countdown +0x50 = 0
target +0x70 = 0 (player)
order  +0xc8c8 = 9 Refuel   or   0xF Repair
movement state = 0      timer +0x4c = -1
```

PE picks **Repair when the player is disabled**, otherwise Refuel.
The two predicates recognise a helper already en route — `0040fca0`
is "targeting the player with order 9", `0040fce0` the same with
order 0xF — and that is what makes the dialog answer "Okay, I'm on my
way." instead of "I'm busy." / "Sorry sir, I can't help you."

On arrival the repair branch of the Board state (`00408150`) tops the
player's armour up **until they are no longer disabled**, prints
STR# 2002 idx **0x180** "Repairs complete", and the helper departs
with order 0xE.

Engine: `nov_hail_dispatch_for` picks the order, `nov_npc.assist_target`
flies the helper to the player with the PE goto steering, and arrival
restores armour above the disable threshold (or fills the fuel tank)
before sending the ship on its way.

## përs mission offers

Hailing a **special ship** can hand you a job. PE sets a "hailing"
marker (`DAT_00773eea`) before testing availability, and the mission
test `00441b40` requires **AvailLoc 2** in that state — which the
Bible names exactly: *"Offered from ship (must set up associated përs
resource as well)"*. Note that for the ship case PE never applies the
AvailStel stellar test; the përs record carries the location
constraints instead.

The përs record (`docs` in `nov_pers.h`, loader block of `004bd3c0`,
stride 0x794) supplies the link:

| Disk | Field |
|------|-------|
| +0x0a | ShipType (valid 0x80–0x37f, rebased −0x80, checked against shïp) |
| +0x28 | aggression / grudge scale |
| +0x2a | Government |
| +0x30 | **LinkMission** (< 0x80 → none) |
| +0x32 | **Flags** |

Flags used by the hail path: **0x0200** suppresses the offer entirely,
**0x0100** retires the përs once used, **0x0800** makes the ship jump
out afterwards, **0x0040** lets the mission swap its ship.

CE data check: 516 përs records, 277 with a LinkMission, 260 of those
offering on hail.

Engine: `nov_pers` parses the record, `nov_npc.pers_id` marks a
special ship, and hailing one accepts its mission and applies the
0x0800 / 0x0100 effects.

### Ship swap (përs flag 0x0040)

`0041cf40` spawns the mission's own ship from its **dëde** record
(fleet table `DAT_005912cc`, stride 0x4a) when the accepted mission
asks for a single ship. PE copies the person's position, velocity and
heading onto the new hull, clears the original (`+0xb8 = 0`) and
re-points the player's target at the replacement — the person's ship
*becomes* the mission ship in place.

Engine: `nov_traffic_swap_mission_ship` does exactly that, taking the
hull from `nov_dude_pick_ship` and inheriting the government and AI
type from the dëde, with the FOF chosen by the mission's ShipBehav.

### Button 3 — ask for information

`local_22 == 3` in `0047e470`: a hulk, or a government whose **Flags2
0x0001** marks it "not talkative" (the Bible's *"the request
assistance / beg for mercy button is disabled and the govt is not
talkative"*), answers 0x01 "No response."; a ship that is attacking
you — or that `WillHelpMe` rejects — answers 0x0d "Stop wasting my
time."; anyone else transmits its greeting text.

Hailing **your own escort** (parent is the player, AiType 6) opens
PE's escort command menu instead (message 0x26). The dialog epilogue
shows what dismissal does: clear the parent, restore the hull's
default AiType, mark the ship, and send it out of the system
(`00410670`).

Engine: `nov_hail_info` and `nov_hail_is_own_escort`; **Alt+Y** asks
for information, and hailing your own escort offers **D** to dismiss
it.

### The offer itself (`00442510`)

The dialog loads the briefing from **dësc 4000 + index** — the Bible
lists 4000–4999 as *"Mission descriptions, shown in mission dialog"* —
and sets its refusability from the mission's **Flags 0x0004**, which
the Bible names *"Can't refuse the mission"*: PE computes
`DAT_00773ee9 = (Flags & 4) == 0`, i.e. Cancel is only offered when
that bit is clear.

Mission Flags come from disk **+0x50** and Flags2 from **+0x52**
(loader `0043bbb0`). Bits now honoured: 0x0004 can't-refuse, 0x0008
"takes 100 units of fuel upon acceptance", plus 0x0002 no-arrows and
the two Flags2 auto-abort rules recorded for later use.

CE data: of 791 missions, **243** cannot be refused (the storyline
jobs), 5 take fuel, 66 hide the destination arrows.

Engine: a hail offer prints the real briefing text, accepts
immediately when the mission cannot be refused, and otherwise waits
for **Y** (accept, applying the fuel cost) or **N** (decline, running
the Bible OnRefuse expression through `nov_misn_refuse`).
