# Resource-type census

**Date:** 2026-07-30 · **Confidence:** A (store walk + PE constant search)

Two whole game systems — **crön** (timed story events, 125 resources) and
**flët** (fleets, 128 resources) — sat unimplemented for a long time.
Neither showed up in any earlier audit, because those audits keyed on PE
*functions* and on *runtime tables*: an entirely unread resource type has
no function to find and no table to compare. This document, and
`nov-test-restypes`, close that hole. The test fails if the scenario ever
carries a type that is neither implemented nor a known Mac UI resource.

## Scenario data — implemented

`dësc` `mïsn` `sÿst` `përs` `spöb` `shïp` `shän` `rlëD`/`rle8` `oütf`
`düde` `spïn` `flët` `crön` `wëap` `gövt` `ränk` `röid` `chär` `jünk`
`nëbu` `öops` `cölr` `bööm` `ïntf` `STR#` `snd ` `PICT` `DLOG` `DITL`

That is every resource type the Bible documents.

## Engine plumbing — implemented

| Type | What it is | PE anchor |
|------|-----------|-----------|
| `ëbug` | 64 bytes = 32 i16 debug flags, queried by index; returns whether the entry is non-zero. CE ships it all zeroed, so every flag is off in the shipping game. | `004cd0ca` → `nov_debug_flag` |

## Not scenario data — deliberately omitted

Mac Toolbox furniture and file bookkeeping. None of these appear in the
Bible's resource list; our engine draws its own UI.

| Type | What it is | PE |
|------|-----------|-----|
| `cicn` ×29 | colour icons (cursors, small icons) | read at `004bbb8a` |
| `ppat` ×10 | pixel patterns (dialog backgrounds) | read at `004bbd5a` |
| `MENU` ×5 | Mac menu-bar templates | `004ceadb` |
| `CNTL` ×2 | Mac control templates | `004ced04` |
| `ALRT` ×2 | Mac alert templates | not referenced |
| `TEXT` ×1 | plain text | not referenced |
| `csüm` ×1 | stored plug-in checksum; the PE reads its first u32 and nothing depends on the result | `004cd9db` |
| `dsïg` ×1 | 4-byte design/signature stamp | **not referenced anywhere in the PE** |
| `Növä` ×1 | Mac creator/owner resource, 1 byte, named "Owner resource" | **not referenced** |

`cicn` and `ppat` are the only two entries here the PE actually decodes.
They are cursor and window-background art for the Toolbox dialog layer;
our dialogs render their own chrome, so reproducing them would change
nothing a player can act on. They are listed as a deliberate omission
rather than an unnoticed one.

## How to re-run

`./nov-test-restypes` walks every type in `EV Nova` and classifies it.
Adding a new parser means adding its type to `IMPLEMENTED`; anything
else that turns up fails the test by design.
