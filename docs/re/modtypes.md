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

## Every ModType's PE scan site

Recovered by scanning `.text` for the exact encoding the outfit walker
uses — `66 83 7c <modrm> 04 <modtype>`, i.e.
`cmp word ptr [reg+reg*2+4], imm8` against the outfit runtime table
`DAT_005912c8`. This is the definitive index of where each modifier is
implemented in the original, and makes any remaining work mechanical.

| # | PE sites |
|---|----------|
| 0 | 425429 43db01 4483af 466464 |
| 1 | 423cff 424c8f 43dadf 4631a0 |
| 2 | 46a77f 4f2dc8 4f2e30 4f30c3 |
| 3 | 4631fa 4633f7 4656f2 4696a8 |
| 4 | 463613 4aa43e | 5 | 4636ec 4742d2 4c524f |
| 6 | 463870 | 7 | 46410e | 8 | 463ccf 46434e 479210 |
| 9 | 463ede | 11 | 4644d1 | 12 | 463a83 | 13 | 46546b |
| 14 | 46550b | 15 | 4647cb 46e0bc | 16 | 4277c4 4678d2 |
| 17 | 464b82 464bfd 464cd3 464d4f | 18 | 463c31 463cb5 |
| 19 | 42511b | 20 | 464730 491330 494e39 | 21 | 4278cd 42791c |
| 22 | 4655bf | 23 | 46564e | 24 | 46abef | 25 | 412721 … |
| 27 | 465730 48efc2 | 28 | 46c29f | 29 | 46395e |
| 30 | 465310 46538b 46c983 46c9ff | 31 | 46cbde 46cc30 46d92f |
| 32 | 46ce2c 46ce84 | 37 | 46d0dc 46d14d | 38 | 46e01b |
| 39 | 46c0ec | 40 | 46c1d0 | 41 | 46e1cb | 42 | 46e2ab |
| 43 | 42785c | 44 | 46d7bc | 45 | 46593c | 46 | 465a3c |
| 47 | 44af60 44db04 46d76a | 48 | 46d8af | 49 | 46e61d 46e6a0 |
| 50 | 44b4bc 46d789 |

### What that settled about ModType 47

The bomb's structure is now verified, and it is not the naive "kills you
on takeoff" reading I ruled out earlier:

- `FUN_0046d4b0`, the player-stats rebuild, scans the outfits and sets a
  bomb-kind flag `DAT_007356ca` — **1** for a ModType 47 aboard, **2**
  for a ModType 50 — and zeroes a timer `_DAT_007cab20`. So the fuse
  restarts every time the outfit set is rebuilt.
- `UpdatePlayer` (`0044af28`) runs its bomb loop only while that flag is
  set, and only for an outfit whose **ModVal > 0** — matching the Bible's
  "-1 for none".
- `FUN_0044b120` accumulates `_DAT_007cab20` by the frame time each tick.

So a bomb detonates on a **fuse that starts when you acquire it and
restarts whenever your loadout changes**, which is exactly why the
Bureau storyline stays playable.

What is still missing is the detonation *condition*. The comparison at
`0044b3f6` is against `_DAT_00575538`, which I first took for a fuse
length; it is not. Every one of its fourteen cross-references is a READ
and its eight bytes in the image are zero, so it is simply the engine's
shared float **0.0** — the same constant the hyperspace-countdown checks
compare against. The test at that site is therefore `timer < 0`, and
since the timer starts at zero and accumulates it is normally false.

So the fuse accumulates, but the branch that consumes it is still
unidentified. `FUN_0044b120` reads the zero constant at nine separate
sites; the detonation is one of those branches. That function is where
ModType 47 gets finished — the remaining work is bounded and named,
rather than a guess about game design.
