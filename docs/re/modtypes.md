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
**44 reinforcement inhibitor** · **45/46 modify max guns/turrets** · **48 IFF scrambler** · **49 repair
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

## Deliberately not wired

**20 auto-eject.** The Bible says only "ignored (requires escape pod to
work)". The PE side is now traced: `FUN_00464700` is a bare presence
predicate — it walks the outfits for ModType 20 and returns a bool,
checking nothing else, not even for the escape pod. It has exactly one
caller, at `004538b3` inside the ship-destroyed handler `FUN_0044fff0`,
where its result sets a single boolean that the handler consumes further
on.

So auto-eject is a yes/no flag on the destruction path, which is
consistent with its purpose being to skip a prompt. Our engine has no
eject prompt — the escape pod already fires automatically — so the two
coincide here, and the flag is gathered rather than given an invented
distinction that would make the pod useless on its own.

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

### ModType 47 and 50, settled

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
restarts whenever your loadout changes** — which is exactly why carrying
a plot bomb between refits is survivable.

The fuse is `_DAT_00575590` = **300 seconds**, compared at `0044b435`
after the timer accumulates. (An earlier note here guessed the threshold
was `_DAT_00575538`; that one is the engine's shared float 0.0, used by
the hyperspace-countdown checks, and the guess was wrong.) At the end of
it the PE plays a warning sound and branches on the bomb kind:

- **kind 1, ModType 47** — sets three player vitals to -1.0 and shows
  the dësc named by its ModVal, alongside STR# 2002 idx 38, "A bomb has
  exploded onboard your ship!"
- **kind 2, ModType 50** — composes "Your <outfit> has exploded!" from
  STR# 2002 idx 39 + the outfit's name + idx 40 singular / 41 plural
  (the PE picks between them with `CMP AX,1`), removes the outfit and
  damages the player without killing.

Both are implemented.

## Reinforcements

ModType 44's inhibitor needed the feature it gates, and the scan-site
map led straight to it. `FUN_00413610` is CanCallReinforcements, and it
checks, in order: the caller must have a government; the system must name
a fleet (sÿst disk **+0x196**, rebased, with the cooldown interval at
**+0x198** — 344 CE systems set one, Sol calling flët 145); that
cooldown must have expired; no earlier call in this system may have been
inhibited; the caller must actually be losing (its CalcAIOdds above the
fleet government's tolerance); and its government must be the fleet's or
allied with it.

The inhibitor is checked last, against **both** the caller's government
and the fleet's, so silencing either end stops the call — and when it
bites, the PE marks the system so it stops trying. `DAT_007356ce` covers
the ModVal -1 "everyone" case; the per-government byte `govt+0x82`
covers the class-value case.

All of it is implemented: `nov_reinforce_can_call` is the predicate, the
main loop spawns the system's flët and announces it, and the cooldown
resets from the system's interval.
