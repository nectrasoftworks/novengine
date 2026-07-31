# Outfit ModTypes — coverage

**Date:** 2026-07-30 · **Confidence:** A for wired, B for the notes below

The Bible's oütf `ModType` table runs to 50 entries; **CE uses 35 of
them**. `nov-test-modtype` walks every shipping outfit and fails if one
carries a ModType the engine does not recognise. Every ModType is now
*named*; this file records which are wired to an effect.

## Wired

1 weapon · 2 cargo · 3 ammo · 4/5 shield + recharge · 6/29 armour +
recharge · 7/8/9 accel, speed, turn · **11 escape pod** (dësc 13999) ·
12 fuel · 13 density scan · 14 IFF · 15 afterburner · 17 cloak ·
18 fuel scoop · 19 auto-recharger · 23 jump-radius bonus · **24
interference mod** · 25 marines · **31 mining scoop** · **33-36 jamming
types 1-4** · 37 fast jumping · **39 ion dissipator** · **40 ion
absorber** · **41 gravity resistance** · **42 resist deadly stellars** ·
**45/46 modify max guns/turrets** · **48 IFF scrambler** · **49 repair
system** · **50 nonlethal bomb** · **16 map** · **21 clean legal
record** · **22 hyperspace speed** · **28 murk modifier** · **30 cloak
scanner** · **27 increase another outfit's Max** · **32 multi-jump**

ModType 22 needed the per-jump day cost, which did not exist either:
Bible shïp Mass gives 1, 2 or 3 days per jump below 100 / below 200 /
above, and each of those days now runs the full daily tick.

ModType 31 matters more than it looks: the Bible's röid `YieldQty` text
says a resource box is granted "when a **scoop-equipped** ship runs over
it". We were letting any ship scoop ore, and crediting all of it as
commodity 0 rather than the röid's `YieldType`.

## Gate implemented, feature it gates not yet built

**44 reinforcement inhibitor.** The inhibitor itself is fully specified
and implemented (`nov_reinforce_allowed`): a govt class value silences
the governments carrying it, and -1 silences everyone, "while the player
is in the system and has this outfit". What it gates — AI ships calling
in a reinforcement fleet — does not exist yet. The Bible describes the
feature only in passing (gövt MediumName is "primarily used in the
string 'Sensors detect xxx reinforcement fleet approaching'", and ränk
Flags 0x0400 lets allied ships call them in on the player's behalf), and
that string is in neither CE's resources nor the executable, so the
trigger conditions are unverified. The gate is correct and tested, so
when the calling behaviour lands it is already wired.

## Deliberately not wired

**20 auto-eject.** The Bible says only "ignored (requires escape pod to
work)" — it names the dependency and nothing else. Our escape pod
already fires automatically on destruction, because there is no
manual-eject prompt to skip, so auto-eject would be indistinguishable
from the pod alone. Rather than invent a distinction (making the pod
useless without it, say), the flag is gathered and the two coincide.

**47 bomb** — "destroys the player in flight. Set the modval to the ID of
the desc resource to show after the player is destroyed." The effect is
unambiguous; the **trigger is not**. The Bible does not say when it fires
and, unlike ModType 50, does not call it random. CE's "Bureau Bomb
Outfit" is carried through a stretch of the Bureau storyline, so a bomb
that went off on takeoff would make those missions unplayable — which
rules out the naive reading. I did not find the trigger in the PE, so it
is **not implemented rather than guessed**. To finish it, look for the
ModType-47 scan using the pattern in `0046e120`, which walks the outfit
runtime table `DAT_005912c8` comparing against the ModType constant.

## The three subsystems — all now implemented

1. **Ionization** (`nov_ion`) — wëap Ionization at disk 0x4a, shïp
   Deionize / IonizeMax at 0x36a / 0x36c, the "nearly immobilized"
   mobility factor, and ModTypes 39/40.
2. **Jamming** (`nov_jam`) — wëap JamVuln1-4 at disk 0x5e, gövt InhJam1-4
   at 0x5c, guided homing, the three Seeker outcomes, and ModTypes 33-36.
3. **Radar interference** (`nov_interf`) — sÿst Interference blanking the
   scope per frame (PE 0045d030), Seeker 0x0008 confusing guided weapons,
   and ModType 24.
