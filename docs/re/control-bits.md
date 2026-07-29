# Control bits (Nova ncb)

**Sources:**
- Ambrosia *Nova Bible* — Test expressions / Set expressions (A-grade grammar).
- CE mïsn / oütf string scan (Nova Files).
- PE: `"propagating mission bit effects"` in `00416100`; GHIDRA-BIBLE §17 #4 open for **VM entry address** only.

## Test expressions (Bible → engine **Match**)

| Token | Meaning | Engine |
|-------|---------|--------|
| empty | true | yes |
| `bN` / bare `N` | bit N set? | yes |
| `!` `&` `\|` `()` | boolean | yes |
| `G` | gender (1 male) | `ctx.gender` default 1 |
| `Pxxx` | registered | `ctx.paid` default 1 |
| `Oxxx` | has outfit xxx | `ctx.has_outfit` |
| `Exxx` | explored system xxx | `ctx.explored` |

## Set expressions (Bible → engine **Match**)

| Token | Meaning | Engine |
|-------|---------|--------|
| `bN` / `N` | set bit | yes |
| `!bN` | clear | yes |
| `^bN` | toggle | yes |
| `R(op1 op2)` | **exactly one** arm | `rand_bit` or alternating counter |
| `Sxxx` | start mission xxx | `ctx.start_misn[]` |
| `Gxxx` | grant outfit xxx | `ctx.grant_outf[]` (+ pilot add on misn/outf paths) |
| `Dxxx` | delete outfit | `ctx.delete_outf[]` |
| `Kxxx` / `Lxxx` | rank on/off | sinks |
| `Xxxx` | explore system | sinks |
| `Axxx` / `Fxxx` | abort/fail mission | sinks |
| `Pxxx` | play sound | sinks |
| C/E/H/M/N/Y/U/Q/T | ship/move/stellar/UI | skipped (no-op, recorded none) |

## CE disk offsets

### mïsn
| Field | Offset |
|-------|--------|
| AvailBits | `0x5c` |
| OnRefuse | `0x15b` |
| OnAccept | `0x25a` |
| OnSuccess | `0x359` |
| OnFailure | `0x458` |
| OnAbort | `0x557` |

### oütf
| Field | Offset |
|-------|--------|
| Availability | `0x2e` |
| OnPurchase | `0x12e` (PE runtime ~`+0x169`) |
| OnSell | `0x22e` |

## Engine wiring

- `nov_bits_eval` / `nov_bits_eval_ctx`, `nov_bits_apply` / `nov_bits_apply_ctx`
- Missions: AvailBits gate offers; OnAccept/OnRefuse/OnSuccess/OnFailure/OnAbort via `process_set_fx`
  - **Sxxx**: load mïsn by id from store + `nov_misn_accept` (real auto-start)
  - **Gxxx** / **Dxxx**: grant/remove outfit on pilot
  - **Axxx** / **Fxxx**: abort/fail other active missions by id
  - **OnRefuse**: `nov_misn_refuse` (offer path; not active) — CE 129 → b511
- Outfits: Availability gate shop list; OnPurchase on buy; OnSell on sell

## Tests

- `nov-test-bits`: R() both arms forced; O/E/G/P; S/G/K/D/X/A/F
- `nov-test-misn`: CE misn 129 accept→`on_land` → **active id 797** after OnSuccess S797; D209 removes outfit
- `nov-test-misn` lifecycle matrix: OnAccept/Success/Abort/Failure × b/G/D (synthetic world);
  CE S matrix: OnAccept/Abort/Failure each S797 auto-starts (OnSuccess S via CE 129)
- `nov-test-misn` OnRefuse: synthetic b/G + CE 129 refuse sets b511
- `nov-test-outf`: real CE outf Availability + OnPurchase

## Open

- PE **function address** of the expression VM (locator only; grammar complete).
