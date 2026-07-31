# Police scans, contraband and ScanFine

PE anchors: scanner `00401800`, wants-inspect test `00464a90`,
scannability `0046c7a0`, contraband cache maintenance in ShipDisplay
`00428340` (`FUN_004652a0` per kind), interceptor buzz `00403de0`,
gövt loader mapping `004bd3c0`, mission loader `0043f100`.

## Who scans

Warships and interceptors (AiType 3/4) of a government whose
**SmugPenalty** is non-zero (`00401800` gates on runtime govt`+0x48`,
the first entry of the penalty array loaded from disk `+0x0a`).
Interceptors additionally buzz a **random** in-system ship on order 7
(`Inspect`), remembering it at `+0x90` so they do not re-scan
(`00403de0`); the Bible calls this "buzzes incoming ships to scan
them".

## The scan (`00401800`)

Runs when the ship is within **100 px on both axes** of the player
(`_DAT_0057501c`), passes `00464a90` (player not landed / landing,
scannable through any cloak per `0046c7a0`'s 24/8/16 thresholds), and
a **rand(100) ≤ 75** per-frame roll.

1. **Mission cargo**: each active mission with cargo aboard whose
   mïsn ScanMask ANDs against the gövt ScanMask is contraband. The
   cargo is confiscated and the mission fails (STR# 2002 286, *"Your
   ship has been scanned - mission failed."*, or the composed
   confiscation text 375-379 depending on mission flags), the ship
   turns hostile (order 4), and when the government's **ScanFine** is
   non-zero the fine is deducted (STR# 2002 380 *"You have been
   fined"*): a positive value is flat credits, a negative one is that
   percent of the player's cash. SmugPenalty is applied through the
   crime handler `00466fc0(syst, govt, 0, -1)` — kind 0 = smuggling,
   mission index −1 (mission-flagged crimes never revoke ranks).
2. **Jünk cargo**: any held jünk type whose ScanMask overlaps the
   government's is treated the same way (message 375/377).
3. **Clean**: nothing happens; the PE stamps a scan time at
   player`+0xa4` so `00464a90` stops re-triggering for a while.

## Record layout corrections this uncovered

- gövt disk `+0x06` is **ScanFine** and `+0x08` is **CrimeTol** — the
  Bible's prose order is the other way round. Proof: the loader maps
  `+0x06` → runtime `+0x54`, which `00401800` deducts as the fine, and
  `+0x08` → runtime `+0x46`, which the is-hostile tests (`0040fd20`)
  compare the legal record against. CE data agrees: every stock gövt
  has 0 at `+0x06` (warning-only scans) and tolerances 1–60 at `+0x08`.
- gövt disk `+0x32` is **ScanMask** (loader → runtime `+0x24`); CE
  values there are bitmasks. The engine previously read it as an
  "Interface" id (no consumer; removed).
- mïsn disk `+24` is **ScanMask** (mission loader → def `+0x1a`).

## Engine mapping

| PE | Engine |
|----|--------|
| scan gate (AiType 3/4, SmugPenalty ≠ 0) | `nov_npc_ai_order_step` fills `nov_ai_in.is_police` |
| Inspect order upkeep | `nov_ai_decide` `NOV_AIO_INSPECT` |
| `00401800` resolution | main loop scan block (100 px, 75 roll) |
| mission ScanMask match | `nov_misn_contraband_slot` |
| confiscate + fail | `nov_misn_fail_scanned` |
| ScanFine amount | `nov_legal_scan_fine` |
| SmugPenalty crime | `nov_traffic_push_crime(NOV_CRIME_SMUGGLE)` |
| scanned state | `nov_traffic.player_scanned` (reset per system visit) |

Residuals: jünk contraband (no jünk support yet), cloak scannability
thresholds, interceptors buzzing NPC ships (engine inspects the player
only), the PE's time-based re-scan window (engine: once per system
visit), and Captain Hector's shareware-nag branch of the scanner.
