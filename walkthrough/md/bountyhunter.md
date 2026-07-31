# Bounty Hunter Walkthrough

**Kind**: minor  
**Source HTML**: [`html/bountyhunter.html`](../html/bountyhunter.html)  
**Nodes**: 17  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `257` [Bounty Hunter 1 (257): Intro to Bounty Hunters Guild](#bountyhunter1) → [Bounty Hunter 2 (262)](bountyhunter.md#bountyhunter2)
2. [other] — [Bounty Hunter 1a (258-261): 25,000 Credit Bounty](#bountyhunter1a)
3. [mission] `262` [Bounty Hunter 2 (262): Auroran Negotiations](#bountyhunter2) → [Bounty Hunter 3 (263)](bountyhunter.md#bountyhunter3)
4. [mission] `140` [Bounty Hunter 1b (140): 25,000 Credit Bounty](#bountyhunter1b)
5. [mission] `263` [Bounty Hunter 3 (263): Return from Aurora](#bountyhunter3) → [Bounty Hunter 4 (267)](bountyhunter.md#bountyhunter4)
6. [other] — [Bounty Hunter 3a (264-265): 50,000 Credit Bounty](#bountyhunter3a)
7. [mission] `267` [Bounty Hunter 4 (267): Open Auroran Chapter House](#bountyhunter4) → [Bounty Hunter 5 (268)](bountyhunter.md#bountyhunter5)
8. [link_mission] `266` [Bounty Hunter - Auroran Link (266): Heraan Warrior Initiation](#bountyhunterauroran) → [Auroran 3 (691)](auroran.md#auroran3frombountyhunter)
9. [mission] `268` [Bounty Hunter 5 (268): First Auroran Bounty](#bountyhunter5) → [Bounty Hunter 6 (269)](bountyhunter.md#bountyhunter6)
10. [mission] `269` [Bounty Hunter 6 (269): First Auroran Bounty](#bountyhunter6) → [Bounty Hunter 7 (276)](bountyhunter.md#bountyhunter7)
11. [other] — [Bounty Hunter 6a (270-273): 25,000 Credit Bounty](#bountyhunter6a)
12. [mission] `276` [Bounty Hunter 7 (276): Meet the Polaris](#bountyhunter7) → [Bounty Hunter 8 (277)](bountyhunter.md#bountyhunter8)
13. [other] — [Bounty Hunter 6b (274-275): 50,000 Credit Bounty](#bountyhunter6b)
14. [mission] `277` [Bounty Hunter 8 (277): Remember the 2nd Rule](#bountyhunter8) → [Bounty Hunter 9 (279)](bountyhunter.md#bountyhunter9)
15. [mission] `278` [Bounty Hunter 8a (278): 150,000 Renegade Bounty](#bountyhunter8a)
16. [mission] `279` [Bounty Hunter 9 (279): Rebel Information](#bountyhunter9) → [mïsn 280](bountyhunter.md#bountyhunter10)
17. [link_mission] `280` [Bounty Hunter - Rebel Link (280): Join the Rebels](#bountyhunter10) → [mïsn 783](rebellion.md#rebellinkfrombountyhunter)

## Nodes

<a id="BountyHunter1"></a>
<a id="bountyhunter1"></a>
### [mission] mïsn/crön **257** — Bounty Hunter 1 (257): Intro to Bounty Hunters Guild

next (doc): [Bounty Hunter 1a (258-261): 25,000 Credit Bounty](bountyhunter.md#bountyhunter1a) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Adjacent to initial sÿst |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 35% |
| Legal Record | 1 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!b0 & !(b424 \| b6666)` | — |
| `OnRefuse` | `b6666` | — |
| `OnSuccess` | `K146` | [Bounty Hunter 2 (262)](bountyhunter.md#bountyhunter2) |
| `OnShipDone` | `b0` | — |

- **id**: `bountyhunter#BountyHunter1`
- **html**: [`bountyhunter.html#BountyHunter1`](../html/bountyhunter.html#BountyHunter1)

---

<a id="BountyHunter1a"></a>
<a id="bountyhunter1a"></a>
### [other] Bounty Hunter 1a (258-261): 25,000 Credit Bounty

← prev (doc): [Bounty Hunter 1 (257)](bountyhunter.md#bountyhunter1) | next (doc): [Bounty Hunter 2 (262)](bountyhunter.md#bountyhunter2) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Adjacent to initial sÿst |
| Ship Goal | Destroy |
| Location | Mission Computer |
| Random | 50% |
| Legal Record | 1 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 22,500 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 1 |
| Notes | Repeating Mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b0 & !(b424 \| b125)` | — |

- **id**: `bountyhunter#BountyHunter1a`
- **html**: [`bountyhunter.html#BountyHunter1a`](../html/bountyhunter.html#BountyHunter1a)

---

<a id="BountyHunter2"></a>
<a id="bountyhunter2"></a>
### [mission] mïsn/crön **262** — Bounty Hunter 2 (262): Auroran Negotiations

← prev (doc): [Bounty Hunter 1a (258-261): 25,000 Credit Bounty](bountyhunter.md#bountyhunter1a) | next (doc): [Bounty Hunter 1b (140)](bountyhunter.md#bountyhunter1b) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) spöb |
| Travel to | Random Federation (128) spöb |
| Return to | Aurora (338) in Aurora (313) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Auroran Empire (129) |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b0 & !b424) & !(b1 \| b511)` | — |
| `OnSuccess` | `b1` | [Bounty Hunter 3 (263)](bountyhunter.md#bountyhunter3) |

**Inbound from**
- [Bounty Hunter 1 (257)](bountyhunter.md#bountyhunter1) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter2`
- **html**: [`bountyhunter.html#BountyHunter2`](../html/bountyhunter.html#BountyHunter2)

---

<a id="BountyHunter1b"></a>
<a id="bountyhunter1b"></a>
### [mission] mïsn/crön **140** — Bounty Hunter 1b (140): 25,000 Credit Bounty

← prev (doc): [Bounty Hunter 2 (262)](bountyhunter.md#bountyhunter2) | next (doc): [Bounty Hunter 3 (263)](bountyhunter.md#bountyhunter3) →

| Field | Value |
|---|---|
| Available from | N/A |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Adjacent to initial sÿst |
| Ship Goal | Destroy |
| Location | Përs ship |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 22,500 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |
| Notes | Repeating Mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b0 & !b424` | — |

- **id**: `bountyhunter#BountyHunter1b`
- **html**: [`bountyhunter.html#BountyHunter1b`](../html/bountyhunter.html#BountyHunter1b)

---

<a id="BountyHunter3"></a>
<a id="bountyhunter3"></a>
### [mission] mïsn/crön **263** — Bounty Hunter 3 (263): Return from Aurora

← prev (doc): [Bounty Hunter 1b (140)](bountyhunter.md#bountyhunter1b) | next (doc): [Bounty Hunter 3a (264-265): 50,000 Credit Bounty](bountyhunter.md#bountyhunter3a) →

| Field | Value |
|---|---|
| Available from | Aurora (338) in Aurora (313) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b1 & !(b2 \| b424)` | — |
| `OnSuccess` | `b2` | [Bounty Hunter 4 (267)](bountyhunter.md#bountyhunter4) |

**Inbound from**
- [Bounty Hunter 2 (262)](bountyhunter.md#bountyhunter2) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter3`
- **html**: [`bountyhunter.html#BountyHunter3`](../html/bountyhunter.html#BountyHunter3)

---

<a id="BountyHunter3a"></a>
<a id="bountyhunter3a"></a>
### [other] Bounty Hunter 3a (264-265): 50,000 Credit Bounty

← prev (doc): [Bounty Hunter 3 (263)](bountyhunter.md#bountyhunter3) | next (doc): [Bounty Hunter 4 (267)](bountyhunter.md#bountyhunter4) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Adjacent to initial sÿst |
| Ship Goal | Board |
| Location | Mission Computer |
| Random | 20% |
| Legal Record | 1 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 45,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |
| Notes | Repeating Mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b1 & !(b424 \| b125)` | — |

- **id**: `bountyhunter#BountyHunter3a`
- **html**: [`bountyhunter.html#BountyHunter3a`](../html/bountyhunter.html#BountyHunter3a)

---

<a id="BountyHunter4"></a>
<a id="bountyhunter4"></a>
### [mission] mïsn/crön **267** — Bounty Hunter 4 (267): Open Auroran Chapter House

← prev (doc): [Bounty Hunter 3a (264-265): 50,000 Credit Bounty](bountyhunter.md#bountyhunter3a) | next (doc): [mïsn 266](bountyhunter.md#bountyhunterauroran) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) spöb |
| Travel to | Random Federation (128) spöb |
| Return to | Aurora (338) in Aurora (313) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 35% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b2 & !(b3 \| b424)` | — |
| `OnSuccess` | `b3` | [Bounty Hunter 5 (268)](bountyhunter.md#bountyhunter5) |

**Inbound from**
- [Bounty Hunter 3 (263)](bountyhunter.md#bountyhunter3) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter4`
- **html**: [`bountyhunter.html#BountyHunter4`](../html/bountyhunter.html#BountyHunter4)

---

<a id="BountyHunterAuroran"></a>
<a id="bountyhunterauroran"></a>
### [link_mission] mïsn/crön **266** — Bounty Hunter - Auroran Link (266): Heraan Warrior Initiation

← prev (doc): [Bounty Hunter 4 (267)](bountyhunter.md#bountyhunter4) | next (doc): [Bounty Hunter 5 (268)](bountyhunter.md#bountyhunter5) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | Arado (388) in Erante (378) |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 15 |
| Notes | Successful completion of this mission leads to the Auroran storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b2 & !b511) & !(b9111 \| b424)` | — |
| `OnRefuse` | `b9111` | — |
| `OnSuccess` | `b200 b511 b44 k139 K151` | [Auroran 3 (691)](auroran.md#auroran3frombountyhunter) |
| `OnFailure` | `!b511 b9111` | — |

**References**
- via Notes: [auroran](auroran.md)

- **id**: `bountyhunter#BountyHunterAuroran`
- **html**: [`bountyhunter.html#BountyHunterAuroran`](../html/bountyhunter.html#BountyHunterAuroran)

---

<a id="BountyHunter5"></a>
<a id="bountyhunter5"></a>
### [mission] mïsn/crön **268** — Bounty Hunter 5 (268): First Auroran Bounty

← prev (doc): [mïsn 266](bountyhunter.md#bountyhunterauroran) | next (doc): [Bounty Hunter 6 (269)](bountyhunter.md#bountyhunter6) →

| Field | Value |
|---|---|
| Available from | Aurora (338) in Aurora (313) |
| Travel to | N/A |
| Return to | Houseless (318) in Kipa (288) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 4 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3 & !(b4 \| b424)` | — |
| `OnSuccess` | `b4` | [Bounty Hunter 6 (269)](bountyhunter.md#bountyhunter6) |

**Inbound from**
- [Bounty Hunter 4 (267)](bountyhunter.md#bountyhunter4) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter5`
- **html**: [`bountyhunter.html#BountyHunter5`](../html/bountyhunter.html#BountyHunter5)

---

<a id="BountyHunter6"></a>
<a id="bountyhunter6"></a>
### [mission] mïsn/crön **269** — Bounty Hunter 6 (269): First Auroran Bounty

← prev (doc): [Bounty Hunter 5 (268)](bountyhunter.md#bountyhunter5) | next (doc): [Bounty Hunter 6a (270-273): 25,000 Credit Bounty](bountyhunter.md#bountyhunter6a) →

| Field | Value |
|---|---|
| Available from | Houseless (318) in Kipa (288) |
| Travel to | N/A |
| Return to | Aurora (338) in Aurora (313) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 90,000 |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b4 & !(b5 \| b424)` | — |
| `OnSuccess` | `b5` | [Bounty Hunter 7 (276)](bountyhunter.md#bountyhunter7) |

**Inbound from**
- [Bounty Hunter 5 (268)](bountyhunter.md#bountyhunter5) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter6`
- **html**: [`bountyhunter.html#BountyHunter6`](../html/bountyhunter.html#BountyHunter6)

---

<a id="BountyHunter6a"></a>
<a id="bountyhunter6a"></a>
### [other] Bounty Hunter 6a (270-273): 25,000 Credit Bounty

← prev (doc): [Bounty Hunter 6 (269)](bountyhunter.md#bountyhunter6) | next (doc): [Bounty Hunter 7 (276)](bountyhunter.md#bountyhunter7) →

| Field | Value |
|---|---|
| Available from | Random Auroran Empire (129) spöb |
| Travel to | N/A |
| Return to | Aurora (338) in Aurora (313) |
| Ship Location | Adjacent to initial sÿst |
| Ship Goal | Destroy |
| Location | Mission Computer |
| Random | 25% |
| Legal Record | 1 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 22,500 |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 1 |
| Notes | Repeating Mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5 & !(b424 \| b125)` | — |

- **id**: `bountyhunter#BountyHunter6a`
- **html**: [`bountyhunter.html#BountyHunter6a`](../html/bountyhunter.html#BountyHunter6a)

---

<a id="BountyHunter7"></a>
<a id="bountyhunter7"></a>
### [mission] mïsn/crön **276** — Bounty Hunter 7 (276): Meet the Polaris

← prev (doc): [Bounty Hunter 6a (270-273): 25,000 Credit Bounty](bountyhunter.md#bountyhunter6a) | next (doc): [Bounty Hunter 6b (274-275): 50,000 Credit Bounty](bountyhunter.md#bountyhunter6b) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | Kel'ar Iy (254) in Kelariy (237) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 35% |
| Legal Record | 0 |
| Combat Rating | 500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 4 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5 & !(b503 \| b424)` | — |
| `OnAccept` | `K150` | — |
| `OnSuccess` | `b6 b503` | [Bounty Hunter 8 (277)](bountyhunter.md#bountyhunter8) |

**Inbound from**
- [Bounty Hunter 6 (269)](bountyhunter.md#bountyhunter6) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter7`
- **html**: [`bountyhunter.html#BountyHunter7`](../html/bountyhunter.html#BountyHunter7)

---

<a id="BountyHunter6b"></a>
<a id="bountyhunter6b"></a>
### [other] Bounty Hunter 6b (274-275): 50,000 Credit Bounty

← prev (doc): [Bounty Hunter 7 (276)](bountyhunter.md#bountyhunter7) | next (doc): [Bounty Hunter 8 (277)](bountyhunter.md#bountyhunter8) →

| Field | Value |
|---|---|
| Available from | Random Auroran Empire (129) spöb |
| Travel to | N/A |
| Return to | Aurora (338) in Aurora (313) |
| Ship Location | Adjacent to initial sÿst |
| Ship Goal | Board |
| Location | Mission Computer |
| Random | 20% |
| Legal Record | 1 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 45,000 |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 2 |
| Notes | Repeating Mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5 & !(b424 \| b125)` | — |

- **id**: `bountyhunter#BountyHunter6b`
- **html**: [`bountyhunter.html#BountyHunter6b`](../html/bountyhunter.html#BountyHunter6b)

---

<a id="BountyHunter8"></a>
<a id="bountyhunter8"></a>
### [mission] mïsn/crön **277** — Bounty Hunter 8 (277): Remember the 2nd Rule

← prev (doc): [Bounty Hunter 6b (274-275): 50,000 Credit Bounty](bountyhunter.md#bountyhunter6b) | next (doc): [Bounty Hunter 8a (278)](bountyhunter.md#bountyhunter8a) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | Harbor (422) in Scheall (491) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 700 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 250,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b6 & !(b7 \| b424)` | — |
| `OnSuccess` | `b7` | [Bounty Hunter 9 (279)](bountyhunter.md#bountyhunter9) |

**Inbound from**
- [Bounty Hunter 7 (276)](bountyhunter.md#bountyhunter7) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter8`
- **html**: [`bountyhunter.html#BountyHunter8`](../html/bountyhunter.html#BountyHunter8)

---

<a id="BountyHunter8a"></a>
<a id="bountyhunter8a"></a>
### [mission] mïsn/crön **278** — Bounty Hunter 8a (278): 150,000 Renegade Bounty

← prev (doc): [Bounty Hunter 8 (277)](bountyhunter.md#bountyhunter8) | next (doc): [Bounty Hunter 9 (279)](bountyhunter.md#bountyhunter9) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | Random Non-Polaris (130) spöb |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Travel sÿst |
| Ship Goal | Destroy |
| Location | Mission Computer |
| Random | 15% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 135,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Repeating Mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b7 & !(b424 \| b125)` | — |

- **id**: `bountyhunter#BountyHunter8a`
- **html**: [`bountyhunter.html#BountyHunter8a`](../html/bountyhunter.html#BountyHunter8a)

---

<a id="BountyHunter9"></a>
<a id="bountyhunter9"></a>
### [mission] mïsn/crön **279** — Bounty Hunter 9 (279): Rebel Information

← prev (doc): [Bounty Hunter 8a (278)](bountyhunter.md#bountyhunter8a) | next (doc): [mïsn 280](bountyhunter.md#bountyhunter10) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | Rebel II (421) in Koria (483) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 1000 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 250,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |
| Notes | Failure of this mission leads to the Federation storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b7 & !b424) & !(b8 \| b511)` | — |
| `OnAccept` | `b511` | — |
| `OnSuccess` | `b8` | [mïsn 280](bountyhunter.md#bountyhunter10) |
| `OnFailure` | `b8 b61` | [Federation 13 (440)](federation.md#federation13frombountyhunter) |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [federation](federation.md)

**Inbound from**
- [Bounty Hunter 8 (277)](bountyhunter.md#bountyhunter8) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter9`
- **html**: [`bountyhunter.html#BountyHunter9`](../html/bountyhunter.html#BountyHunter9)

---

<a id="BountyHunter10"></a>
<a id="bountyhunter10"></a>
### [link_mission] mïsn/crön **280** — Bounty Hunter - Rebel Link (280): Join the Rebels

← prev (doc): [Bounty Hunter 9 (279)](bountyhunter.md#bountyhunter9)

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 1000 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |
| Notes | Final Bou="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/essful completion of this mission leads to the Rebel storyline.="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/ |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b8 & !b424) & !(b61 \| b125)` | — |
| `OnSuccess` | `b125 S783` | [mïsn 783](rebellion.md#rebellinkfrombountyhunter) |

**References**
- via Notes: [rebellion](rebellion.md)

**Inbound from**
- [Bounty Hunter 9 (279)](bountyhunter.md#bountyhunter9) — `OnSuccess`

- **id**: `bountyhunter#BountyHunter10`
- **html**: [`bountyhunter.html#BountyHunter10`](../html/bountyhunter.html#BountyHunter10)

---
