# Vell-os Walkthrough

**Kind**: major  
**Source HTML**: [`html/vellos.html`](../html/vellos.html)  
**Nodes**: 54  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `128` [Vell-os 1 (128): Delivery to Earth](#vellos1) → [Vell-os 2 (129)](vellos.md#vellos2)
2. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos5666)
3. [mission] `129` [Vell-os 2 (129): Visit Vell-os Homeworld](#vellos2) → [Vell-os 3 (130)](vellos.md#vellos3)
4. [link_mission] `797` [Vell-os Link (797): Talk to Fllyraen](#velloslink797)
5. [mission] `130` [Vell-os 3 (130): Return to Earth for Training](#vellos3) → [Vell-os 4 (131)](vellos.md#vellos4)
6. [link_mission] `818` [Vell-os Link (818): Drop By Kane Band Bar](#velloslink818)
7. [mission] `131` [Vell-os 4 (131): Infiltrate the Rebels](#vellos4) → [Vell-os 5 (142)](vellos.md#vellos5)
8. [link_mission] `783` [Vell-os Link (783): Meet With Merrol DockMaster](#velloslink783)
9. [mission] `142` [Vell-os 5 (142): Rebel Food Drop](#vellos5) → [Vell-os 6 (144)](vellos.md#vellos6)
10. [mission] `143` [Vell-os 5a (143): Regular Food Run](#vellos5a)
11. [link_mission] `819` [Vell-os Link (819): Drop By Merrol Bar](#velloslink819)
12. [mission] `144` [Vell-os 6 (144): Rebel Equipment Drop](#vellos6) → [Vell-os 7 (146)](vellos.md#vellos7)
13. [node] `145` [Vellos6a (145): Regular Equipment Run; Vellos6a](#vellos6a)
14. [link_mission] `819` [Vell-os Link (819): Drop By Merrol Bar](#velloslink819)
15. [mission] `146` [Vell-os 7 (146): Rescue Agent](#vellos7) → [Vell-os 8 (147)](vellos.md#vellos8)
16. [link_mission] `798` [Vell-os Link (798): Report Back In](#velloslink798)
17. [link_mission] `819` [Vell-os Link (819): Drop By Merrol Bar](#velloslink819)
18. [mission] `147` [Vell-os 8 (147): Receive Instructions from Krane](#vellos8) → [Vell-os 8a (148)](vellos.md#vellos8a)
19. [mission] `148` [Vell-os 8a (148): Rescue Rebel](#vellos8a) → [Vell-os 9 (149)](vellos.md#vellos9)
20. [mission] `149` [Vell-os 9 (149): Insert Bureau Agent](#vellos9) → [Vell-os 10 (193)](vellos.md#vellos10)
21. [mission] `193` [Vell-os 10 (193): Rebel Insertion](#vellos10) → [Vell-os 11 (194)](vellos.md#vellos11)
22. [link_mission] `798` [Vell-os Link (798): Report Back In](#velloslink798)
23. [mission] `194` [Vell-os 11 (194): Learn the Rules...](#vellos11) → [Vell-os 12 (195)](vellos.md#vellos12)
24. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos44756)
25. [mission] `195` [Vell-os 12 (195): Scout Moash Space](#vellos12) → [Vell-os 13 (196)](vellos.md#vellos13)
26. [mission] `196` [Vell-os 13 (196): Distract Moash House](#vellos13) → [Vell-os 14 (197)](vellos.md#vellos14)
27. [link_mission] `905` [Vell-os Link (905): pay player misn](#velloslink905)
28. [mission] `197` [Vell-os 14 (197): Learn About Vell-os](#vellos14)
29. [mission] `198` [Vell-os 15 (198): Talk to Moash Elders](#vellos15) → [Vell-os 16 (199)](vellos.md#vellos16)
30. [mission] `199` [Vell-os 16 (199): Return With Response](#vellos16) → [Vell-os 17 (318)](vellos.md#vellos17)
31. [mission] `849` [Vell-os ActionMan 1 (849): Eliminate Traitor](#vellosam1) → [Vell-os ActionMan 2 (850)](vellos.md#vellosam2)
32. [mission] `850` [Vell-os ActionMan 2 (850): Capture Traitor](#vellosam2)
33. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos66232)
34. [mission] `318` [Vell-os 17 (318): Deliver Instructions](#vellos17) → [Vell-os 18 (319)](vellos.md#vellos18)
35. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos69381)
36. [mission] `319` [Vell-os 18 (319): Deliver Further Instructions](#vellos18) → [Vell-os 19 (320)](vellos.md#vellos19)
37. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos72611)
38. [mission] `320` [Vell-os 19 (320): Meet With Krane](#vellos19) → [Vell-os 20 (321)](vellos.md#vellos20)
39. [mission] `321` [Vell-os 20 (321): Find Mu'hari HQ](#vellos20) → [Vell-os 21 (322)](vellos.md#vellos21)
40. [mission] `322` [Vell-os 21 (322): Confirm Mu'hari](#vellos21) → [Vell-os 22 (360)](vellos.md#vellos22)
41. [other] — [Vell-os 21a (323-327,355-359): Confirm Mu'hari](#vellos21a)
42. [mission] `360` [Vell-os 22 (360): Confirm Mu'hari](#vellos22)
43. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos86373)
44. [mission] `361` [Vell-os 23 (361): Report to Krane](#vellos23 - unregistered cutoff) → [Vell-os 25 (411)](vellos.md#vellos25)
45. [node] `649` [Vell-os Special (649): Renew darts](#renewdarts)
46. [mission] `411` [Vell-os 25 (411): Report Mu'hari](#vellos25) → [Vell-os 26 (412)](vellos.md#vellos26)
47. [mission] `412` [Vell-os 26 (412): Liaise With Aurorans](#vellos26) → [Vell-os 27 (413)](vellos.md#vellos27)
48. [other] — [Vell-os 24/24a (362/363-380,402-410): Report Mu'hari](#vellos24)
49. [mission] `413` [Vell-os 27 (413): Invade Polaris Space](#vellos27) → [Vell-os 28 (414)](vellos.md#vellos28)
50. [mission] `414` [Vell-os 28 (414): Speak With Llyrell](#vellos28) → [Vell-os 29 (415)](vellos.md#vellos29)
51. [mission] `415` [Vell-os 29 (415): Speak With Krypt](#vellos29) → [Vell-os 30 (416)](vellos.md#vellos30)
52. [link_mission] `800` [Vell-os Link (800): Head to Goliath](#velloslink800)
53. [mission] `416` [Vell-os 30 (416): Attack Bureau HQ](#vellos30) → [Vell-os 31 (417)](vellos.md#vellos31 last)
54. [mission] `417` [Vell-os 31 (417): Take Llyrell to Korell](#vellos31 last)

## Nodes

<a id="Vellos1"></a>
<a id="vellos1"></a>
### [mission] mïsn/crön **128** — Vell-os 1 (128): Delivery to Earth

next (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos5666) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Sol (130) |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 8% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 5 tons ± 50% |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15000 |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 0 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!(b511 \| b515) & !b350` | — |
| `OnSuccess` | `b350 b6666` | [Vell-os 2 (129)](vellos.md#vellos2) |

- **id**: `vellos#Vellos1`
- **html**: [`vellos.html#Vellos1`](../html/vellos.html#Vellos1)

---

<a id="resid-221-Generic_misn_delay_cron-pos5666"></a>
<a id="resid-221-generic_misn_delay_cron-pos5666"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Vell-os 1 (128)](vellos.md#vellos1) | next (doc): [Vell-os 2 (129)](vellos.md#vellos2) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `vellos#resid-221-Generic_misn_delay_cron@pos5666`

---

<a id="Vellos2"></a>
<a id="vellos2"></a>
### [mission] mïsn/crön **129** — Vell-os 2 (129): Visit Vell-os Homeworld

← prev (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos5666) | next (doc): [mïsn 797](vellos.md#velloslink797) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Vellos (408) in Vellos (424) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15000 |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 5 |
| Notes | Refusing this mission leads to the Polaris storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!(b511 \| b515) & ((b350 & !b6666) & !(b351 \| b4444))` | — |
| `OnAccept` | `b511` | — |
| `OnRefuse` | `S781 b4444` | [Polaris 1 (782)](polaris.md#polaris1fromvellos) |
| `OnSuccess` | `b351 S797 b512 b515 b518` | [Vell-os 3 (130)](vellos.md#vellos3) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511 b4444 S781` | [Polaris 1 (782)](polaris.md#polaris1fromvellos) |

**References**
- via Notes: [polaris](polaris.md)

**Inbound from**
- [Vell-os 1 (128)](vellos.md#vellos1) — `OnSuccess`

- **id**: `vellos#Vellos2`
- **html**: [`vellos.html#Vellos2`](../html/vellos.html#Vellos2)

---

<a id="VellosLink797"></a>
<a id="velloslink797"></a>
### [link_mission] mïsn/crön **797** — Vell-os Link (797): Talk to Fllyraen

← prev (doc): [Vell-os 2 (129)](vellos.md#vellos2) | next (doc): [Vell-os 3 (130)](vellos.md#vellos3) →

| Field | Value |
|---|---|
| Return to | New England (138) in Wolf 359 (162) |

- **id**: `vellos#VellosLink797`
- **html**: [`vellos.html#VellosLink797`](../html/vellos.html#VellosLink797)

---

<a id="Vellos3"></a>
<a id="vellos3"></a>
### [mission] mïsn/crön **130** — Vell-os 3 (130): Return to Earth for Training

← prev (doc): [mïsn 797](vellos.md#velloslink797) | next (doc): [mïsn 818](vellos.md#velloslink818) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |
| Notes | Accepting this mission restricts purchasing and mission selection until the end of the Vell-os storyline. Successful completion grants T5 rank, abilities and Vell-os Area Map. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b351 & !(b352 \| b4444)` | — |
| `OnAccept` | `b424` | — |
| `OnSuccess` | `b352 K131 b44 G251 G205 S818` | [Vell-os 4 (131)](vellos.md#vellos4) |
| `OnAbort` | `!b424` | — |

**Inbound from**
- [Vell-os 2 (129)](vellos.md#vellos2) — `OnSuccess`

- **id**: `vellos#Vellos3`
- **html**: [`vellos.html#Vellos3`](../html/vellos.html#Vellos3)

---

<a id="VellosLink818"></a>
<a id="velloslink818"></a>
### [link_mission] mïsn/crön **818** — Vell-os Link (818): Drop By Kane Band Bar

← prev (doc): [Vell-os 3 (130)](vellos.md#vellos3) | next (doc): [Vell-os 4 (131)](vellos.md#vellos4) →

- **id**: `vellos#VellosLink818`
- **html**: [`vellos.html#VellosLink818`](../html/vellos.html#VellosLink818)

---

<a id="Vellos4"></a>
<a id="vellos4"></a>
### [mission] mïsn/crön **131** — Vell-os 4 (131): Infiltrate the Rebels

← prev (doc): [mïsn 818](vellos.md#velloslink818) | next (doc): [mïsn 783](vellos.md#velloslink783) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Rebellion (141) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 0 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b352 & !b353` | — |
| `OnAccept` | `k148 A818` | — |
| `OnSuccess` | `b353 S783` | [Vell-os 5 (142)](vellos.md#vellos5) |
| `OnAbort` | `S818` | — |

**Inbound from**
- [Vell-os 3 (130)](vellos.md#vellos3) — `OnSuccess`

- **id**: `vellos#Vellos4`
- **html**: [`vellos.html#Vellos4`](../html/vellos.html#Vellos4)

---

<a id="VellosLink783"></a>
<a id="velloslink783"></a>
### [link_mission] mïsn/crön **783** — Vell-os Link (783): Meet With Merrol DockMaster

← prev (doc): [Vell-os 4 (131)](vellos.md#vellos4) | next (doc): [Vell-os 5 (142)](vellos.md#vellos5) →

| Field | Value |
|---|---|
| Return to | Merrol (171) in Aldebaran (141) |

- **id**: `vellos#VellosLink783`
- **html**: [`vellos.html#VellosLink783`](../html/vellos.html#VellosLink783)

---

<a id="Vellos5"></a>
<a id="vellos5"></a>
### [mission] mïsn/crön **142** — Vell-os 5 (142): Rebel Food Drop

← prev (doc): [mïsn 783](vellos.md#velloslink783) | next (doc): [Vell-os 5a (143)](vellos.md#vellos5a) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Las Vegas (140) in Vega (137) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | Vega (137) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b353 & !b354` | — |
| `OnAccept` | `!b9333 !b9334` | — |
| `OnSuccess` | `b354 S819` | [Vell-os 6 (144)](vellos.md#vellos6) |
| `OnAbort` | `b9333 b9334` | — |

**Inbound from**
- [Vell-os 4 (131)](vellos.md#vellos4) — `OnSuccess`

- **id**: `vellos#Vellos5`
- **html**: [`vellos.html#Vellos5`](../html/vellos.html#Vellos5)

---

<a id="Vellos5a"></a>
<a id="vellos5a"></a>
### [mission] mïsn/crön **143** — Vell-os 5a (143): Regular Food Run

← prev (doc): [Vell-os 5 (142)](vellos.md#vellos5) | next (doc): [mïsn 819](vellos.md#velloslink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Las Vegas (140) in Vega (137) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | Vega (137) |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 85% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b354 & !b361` | — |

- **id**: `vellos#Vellos5a`
- **html**: [`vellos.html#Vellos5a`](../html/vellos.html#Vellos5a)

---

<a id="VellosLink819"></a>
<a id="velloslink819"></a>
### [link_mission] mïsn/crön **819** — Vell-os Link (819): Drop By Merrol Bar

← prev (doc): [Vell-os 5a (143)](vellos.md#vellos5a) | next (doc): [Vell-os 6 (144)](vellos.md#vellos6) →

- **id**: `vellos#VellosLink819@pos21383`
- **html**: [`vellos.html#VellosLink819`](../html/vellos.html#VellosLink819)

---

<a id="Vellos6"></a>
<a id="vellos6"></a>
### [mission] mïsn/crön **144** — Vell-os 6 (144): Rebel Equipment Drop

← prev (doc): [mïsn 819](vellos.md#velloslink819) | next (doc): [mïsn 145](vellos.md#vellos6a) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Menin (149) in Lesten (167) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | Lesten (167) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b354 & !b355` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b355 S819` | [Vell-os 7 (146)](vellos.md#vellos7) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Vell-os 5 (142)](vellos.md#vellos5) — `OnSuccess`

- **id**: `vellos#Vellos6`
- **html**: [`vellos.html#Vellos6`](../html/vellos.html#Vellos6)

---

<a id="Vellos6a"></a>
<a id="vellos6a"></a>
### [node] mïsn/crön **145** — Vellos6a (145): Regular Equipment Run; Vellos6a

← prev (doc): [Vell-os 6 (144)](vellos.md#vellos6) | next (doc): [mïsn 819](vellos.md#velloslink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Menin (149) in Lesten (167) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | Lesten (167) |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 70% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b355 & !b361` | — |

- **id**: `vellos#Vellos6a`
- **html**: [`vellos.html#Vellos6a`](../html/vellos.html#Vellos6a)

---

<a id="VellosLink819"></a>
<a id="velloslink819"></a>
### [link_mission] mïsn/crön **819** — Vell-os Link (819): Drop By Merrol Bar

← prev (doc): [mïsn 145](vellos.md#vellos6a) | next (doc): [Vell-os 7 (146)](vellos.md#vellos7) →

- **id**: `vellos#VellosLink819@pos27249`
- **html**: [`vellos.html#VellosLink819`](../html/vellos.html#VellosLink819)

---

<a id="Vellos7"></a>
<a id="vellos7"></a>
### [mission] mïsn/crön **146** — Vell-os 7 (146): Rescue Agent

← prev (doc): [mïsn 819](vellos.md#velloslink819) | next (doc): [mïsn 798](vellos.md#velloslink798) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation Gövt (128) Spöb |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 4 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b355 & !b356` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b356 S798 S819` | [Vell-os 8 (147)](vellos.md#vellos8) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Vell-os 6 (144)](vellos.md#vellos6) — `OnSuccess`

- **id**: `vellos#Vellos7`
- **html**: [`vellos.html#Vellos7`](../html/vellos.html#Vellos7)

---

<a id="VellosLink798"></a>
<a id="velloslink798"></a>
### [link_mission] mïsn/crön **798** — Vell-os Link (798): Report Back In

← prev (doc): [Vell-os 7 (146)](vellos.md#vellos7) | next (doc): [mïsn 819](vellos.md#velloslink819) →

| Field | Value |
|---|---|
| Return to | Earth (128) in Sol (130) |

- **id**: `vellos#VellosLink798@pos30691`
- **html**: [`vellos.html#VellosLink798`](../html/vellos.html#VellosLink798)

---

<a id="VellosLink819"></a>
<a id="velloslink819"></a>
### [link_mission] mïsn/crön **819** — Vell-os Link (819): Drop By Merrol Bar

← prev (doc): [mïsn 798](vellos.md#velloslink798) | next (doc): [Vell-os 8 (147)](vellos.md#vellos8) →

- **id**: `vellos#VellosLink819@pos31186`
- **html**: [`vellos.html#VellosLink819`](../html/vellos.html#VellosLink819)

---

<a id="Vellos8"></a>
<a id="vellos8"></a>
### [mission] mïsn/crön **147** — Vell-os 8 (147): Receive Instructions from Krane

← prev (doc): [mïsn 819](vellos.md#velloslink819) | next (doc): [Vell-os 8a (148)](vellos.md#vellos8a) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | New England (138) in Wolf 359 (162) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b356 & !b510` | — |
| `OnSuccess` | `b357 b510` | [Vell-os 8a (148)](vellos.md#vellos8a) |

**Inbound from**
- [Vell-os 7 (146)](vellos.md#vellos7) — `OnSuccess`

- **id**: `vellos#Vellos8`
- **html**: [`vellos.html#Vellos8`](../html/vellos.html#Vellos8)

---

<a id="Vellos8a"></a>
<a id="vellos8a"></a>
### [mission] mïsn/crön **148** — Vell-os 8a (148): Rescue Rebel

← prev (doc): [Vell-os 8 (147)](vellos.md#vellos8) | next (doc): [Vell-os 9 (149)](vellos.md#vellos9) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation Gövt (128) Spöb |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b357 & b510) & !(b358 \| b361)` | — |
| `OnSuccess` | `b358` | [Vell-os 9 (149)](vellos.md#vellos9) |

**Inbound from**
- [Vell-os 8 (147)](vellos.md#vellos8) — `OnSuccess`

- **id**: `vellos#Vellos8a`
- **html**: [`vellos.html#Vellos8a`](../html/vellos.html#Vellos8a)

---

<a id="Vellos9"></a>
<a id="vellos9"></a>
### [mission] mïsn/crön **149** — Vell-os 9 (149): Insert Bureau Agent

← prev (doc): [Vell-os 8a (148)](vellos.md#vellos8a) | next (doc): [Vell-os 10 (193)](vellos.md#vellos10) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b358` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b359 !b358` | [Vell-os 10 (193)](vellos.md#vellos10) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Vell-os 8a (148)](vellos.md#vellos8a) — `OnSuccess`

- **id**: `vellos#Vellos9`
- **html**: [`vellos.html#Vellos9`](../html/vellos.html#Vellos9)

---

<a id="Vellos10"></a>
<a id="vellos10"></a>
### [mission] mïsn/crön **193** — Vell-os 10 (193): Rebel Insertion

← prev (doc): [Vell-os 9 (149)](vellos.md#vellos9) | next (doc): [mïsn 798](vellos.md#velloslink798) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b359 & !b360` | — |
| `OnSuccess` | `b360 S798` | [Vell-os 11 (194)](vellos.md#vellos11) |

**Inbound from**
- [Vell-os 9 (149)](vellos.md#vellos9) — `OnSuccess`

- **id**: `vellos#Vellos10`
- **html**: [`vellos.html#Vellos10`](../html/vellos.html#Vellos10)

---

<a id="VellosLink798"></a>
<a id="velloslink798"></a>
### [link_mission] mïsn/crön **798** — Vell-os Link (798): Report Back In

← prev (doc): [Vell-os 10 (193)](vellos.md#vellos10) | next (doc): [Vell-os 11 (194)](vellos.md#vellos11) →

| Field | Value |
|---|---|
| Return to | Earth (128) in Sol (130) |

- **id**: `vellos#VellosLink798@pos41169`
- **html**: [`vellos.html#VellosLink798`](../html/vellos.html#VellosLink798)

---

<a id="Vellos11"></a>
<a id="vellos11"></a>
### [mission] mïsn/crön **194** — Vell-os 11 (194): Learn the Rules...

← prev (doc): [mïsn 798](vellos.md#velloslink798) | next (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos44756) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 2 |
| Notes | Accepting this mission grants T4 rank, abilities and Telekinetic Boost. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b360 & !b423` | — |
| `OnAccept` | `L131 K132 G206 D205 G338` | — |
| `OnSuccess` | `b423 b6666` | [Vell-os 12 (195)](vellos.md#vellos12) |

**Inbound from**
- [Vell-os 10 (193)](vellos.md#vellos10) — `OnSuccess`

- **id**: `vellos#Vellos11`
- **html**: [`vellos.html#Vellos11`](../html/vellos.html#Vellos11)

---

<a id="resid-221-Generic_misn_delay_cron-pos44756"></a>
<a id="resid-221-generic_misn_delay_cron-pos44756"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Vell-os 11 (194)](vellos.md#vellos11) | next (doc): [Vell-os 12 (195)](vellos.md#vellos12) →

- **id**: `vellos#resid-221-Generic_misn_delay_cron@pos44756`

---

<a id="Vellos12"></a>
<a id="vellos12"></a>
### [mission] mïsn/crön **195** — Vell-os 12 (195): Scout Moash Space

← prev (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos44756) | next (doc): [Vell-os 13 (196)](vellos.md#vellos13) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | Moash (380) in Moash (366) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b423 & !(b361 \| b6666)` | — |
| `OnSuccess` | `b361` | [Vell-os 13 (196)](vellos.md#vellos13) |

**Inbound from**
- [Vell-os 11 (194)](vellos.md#vellos11) — `OnSuccess`

- **id**: `vellos#Vellos12`
- **html**: [`vellos.html#Vellos12`](../html/vellos.html#Vellos12)

---

<a id="Vellos13"></a>
<a id="vellos13"></a>
### [mission] mïsn/crön **196** — Vell-os 13 (196): Distract Moash House

← prev (doc): [Vell-os 12 (195)](vellos.md#vellos12) | next (doc): [mïsn 905](vellos.md#velloslink905) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | Courageous (379) in Moash Rep (365) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Family Moash (131) and Allies |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b361 & !b362` | — |
| `OnAccept` | `S905 S606` | — |
| `OnSuccess` | `b362 A905 A606` | [Vell-os 14 (197)](vellos.md#vellos14) |

**Inbound from**
- [Vell-os 12 (195)](vellos.md#vellos12) — `OnSuccess`

- **id**: `vellos#Vellos13`
- **html**: [`vellos.html#Vellos13`](../html/vellos.html#Vellos13)

---

<a id="VellosLink905"></a>
<a id="velloslink905"></a>
### [link_mission] mïsn/crön **905** — Vell-os Link (905): pay player misn

← prev (doc): [Vell-os 13 (196)](vellos.md#vellos13) | next (doc): [Vell-os 14 (197)](vellos.md#vellos14) →

| Field | Value |
|---|---|
| Pay Type | Credits |
| Pay Value | 50,000 |

- **id**: `vellos#VellosLink905`
- **html**: [`vellos.html#VellosLink905`](../html/vellos.html#VellosLink905)

---

<a id="Vellos14"></a>
<a id="vellos14"></a>
### [mission] mïsn/crön **197** — Vell-os 14 (197): Learn About Vell-os

← prev (doc): [mïsn 905](vellos.md#velloslink905) | next (doc): [Vell-os 15 (198)](vellos.md#vellos15) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 2 |
| Notes | Accepting this mission grants T3 rank, abilities, Distract Sensors, Physical Sense, Hostility Sense, Flower of Spring and Vell-os Dart. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b423 & !b422` | — |
| `OnAccept` | `b422 L132 K133 H381 G221 G249 g252 g253 T25040 b9812 L148 G207 D206` | [Vell-os 15 (198)](vellos.md#vellos15) |
| `OnAbort` | `!b422 !b9812` | — |

**Inbound from**
- [Vell-os 13 (196)](vellos.md#vellos13) — `OnSuccess`

- **id**: `vellos#Vellos14`
- **html**: [`vellos.html#Vellos14`](../html/vellos.html#Vellos14)

---

<a id="Vellos15"></a>
<a id="vellos15"></a>
### [mission] mïsn/crön **198** — Vell-os 15 (198): Talk to Moash Elders

← prev (doc): [Vell-os 14 (197)](vellos.md#vellos14) | next (doc): [Vell-os 16 (199)](vellos.md#vellos16) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Moash (380) in Moash (366) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Vell-os Dart (381) |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 10 |
| Notes | You must complete both of the preceding branches for this mission to become available. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b362 & !b363` | — |
| `OnSuccess` | `b363` | [Vell-os 16 (199)](vellos.md#vellos16) |

**Inbound from**
- [Vell-os 14 (197)](vellos.md#vellos14) — `OnAccept`

- **id**: `vellos#Vellos15`
- **html**: [`vellos.html#Vellos15`](../html/vellos.html#Vellos15)

---

<a id="Vellos16"></a>
<a id="vellos16"></a>
### [mission] mïsn/crön **199** — Vell-os 16 (199): Return With Response

← prev (doc): [Vell-os 15 (198)](vellos.md#vellos15) | next (doc): [Vell-os ActionMan 1 (849)](vellos.md#vellosam1) →

| Field | Value |
|---|---|
| Available from | Moash (380) in Moash (366) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Vell-os Dart (381) |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b363 & !b364` | — |
| `OnSuccess` | `b364 b6666` | [Vell-os 17 (318)](vellos.md#vellos17) |

**Inbound from**
- [Vell-os 15 (198)](vellos.md#vellos15) — `OnSuccess`

- **id**: `vellos#Vellos16`
- **html**: [`vellos.html#Vellos16`](../html/vellos.html#Vellos16)

---

<a id="VellosAM1"></a>
<a id="vellosam1"></a>
### [mission] mïsn/crön **849** — Vell-os ActionMan 1 (849): Eliminate Traitor

← prev (doc): [Vell-os 16 (199)](vellos.md#vellos16) | next (doc): [Vell-os ActionMan 2 (850)](vellos.md#vellosam2) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Adjacent Sÿst to Initial Sÿst |
| Ship Goal | Destroy |
| Location | Mission Computer |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) and Allies |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Optional repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b424 & b422) & !b367` | — |
| `OnSuccess` | `b5762` | [Vell-os ActionMan 2 (850)](vellos.md#vellosam2) |

- **id**: `vellos#VellosAM1`
- **html**: [`vellos.html#VellosAM1`](../html/vellos.html#VellosAM1)

---

<a id="VellosAM2"></a>
<a id="vellosam2"></a>
### [mission] mïsn/crön **850** — Vell-os ActionMan 2 (850): Capture Traitor

← prev (doc): [Vell-os ActionMan 1 (849)](vellos.md#vellosam1) | next (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos66232) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Adjacent Sÿst to Initial Sÿst |
| Ship Goal | Board |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) and Allies |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Optional repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b422 & b5762) & b424` | — |
| `OnSuccess` | `b5763` | — |

**Inbound from**
- [Vell-os ActionMan 1 (849)](vellos.md#vellosam1) — `OnSuccess`

- **id**: `vellos#VellosAM2`
- **html**: [`vellos.html#VellosAM2`](../html/vellos.html#VellosAM2)

---

<a id="resid-221-Generic_misn_delay_cron-pos66232"></a>
<a id="resid-221-generic_misn_delay_cron-pos66232"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Vell-os ActionMan 2 (850)](vellos.md#vellosam2) | next (doc): [Vell-os 17 (318)](vellos.md#vellos17) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `vellos#resid-221-Generic_misn_delay_cron@pos66232`

---

<a id="Vellos17"></a>
<a id="vellos17"></a>
### [mission] mïsn/crön **318** — Vell-os 17 (318): Deliver Instructions

← prev (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos66232) | next (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos69381) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | Moash (380) in Moash (366) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Vell-os Dart (381) |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 10 |
| Notes | Successful completion of this mission grants Summer Bloom. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b364 & !(b365 \| b6666)` | — |
| `OnSuccess` | `b365 G222 b6666` | [Vell-os 18 (319)](vellos.md#vellos18) |

**Inbound from**
- [Vell-os 16 (199)](vellos.md#vellos16) — `OnSuccess`

- **id**: `vellos#Vellos17`
- **html**: [`vellos.html#Vellos17`](../html/vellos.html#Vellos17)

---

<a id="resid-221-Generic_misn_delay_cron-pos69381"></a>
<a id="resid-221-generic_misn_delay_cron-pos69381"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Vell-os 17 (318)](vellos.md#vellos17) | next (doc): [Vell-os 18 (319)](vellos.md#vellos18) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `vellos#resid-221-Generic_misn_delay_cron@pos69381`

---

<a id="Vellos18"></a>
<a id="vellos18"></a>
### [mission] mïsn/crön **319** — Vell-os 18 (319): Deliver Further Instructions

← prev (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos69381) | next (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos72611) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | Moash (380) in Moash (366) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Vell-os Dart (381) |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b365 & !(b366 \| b6666)` | — |
| `OnSuccess` | `b366 b6666` | [Vell-os 19 (320)](vellos.md#vellos19) |

**Inbound from**
- [Vell-os 17 (318)](vellos.md#vellos17) — `OnSuccess`

- **id**: `vellos#Vellos18`
- **html**: [`vellos.html#Vellos18`](../html/vellos.html#Vellos18)

---

<a id="resid-221-Generic_misn_delay_cron-pos72611"></a>
<a id="resid-221-generic_misn_delay_cron-pos72611"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Vell-os 18 (319)](vellos.md#vellos18) | next (doc): [Vell-os 19 (320)](vellos.md#vellos19) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `vellos#resid-221-Generic_misn_delay_cron@pos72611`

---

<a id="Vellos19"></a>
<a id="vellos19"></a>
### [mission] mïsn/crön **320** — Vell-os 19 (320): Meet With Krane

← prev (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos72611) | next (doc): [Vell-os 20 (321)](vellos.md#vellos20) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Vell-os Dart (381) |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) and Classmates |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 5 |
| Notes | Accepting this mission grants T2 rank, abilities, and Vell-os Arrow. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b366 & !(b367 \| b6666)` | — |
| `OnAccept` | `L133 K134 H382 T25041 G209 D207` | — |
| `OnSuccess` | `b367` | [Vell-os 20 (321)](vellos.md#vellos20) |

**Inbound from**
- [Vell-os 18 (319)](vellos.md#vellos18) — `OnSuccess`

- **id**: `vellos#Vellos19`
- **html**: [`vellos.html#Vellos19`](../html/vellos.html#Vellos19)

---

<a id="Vellos20"></a>
<a id="vellos20"></a>
### [mission] mïsn/crön **321** — Vell-os 20 (321): Find Mu'hari HQ

← prev (doc): [Vell-os 19 (320)](vellos.md#vellos19) | next (doc): [Vell-os 21 (322)](vellos.md#vellos21) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Mu'ar Haro (267) in Mu'hari (245) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b367 & !b368` | — |
| `OnSuccess` | `b368 b90` | [Vell-os 21 (322)](vellos.md#vellos21) |
| `OnShipDone` | `S809` | — |

**Inbound from**
- [Vell-os 19 (320)](vellos.md#vellos19) — `OnSuccess`

- **id**: `vellos#Vellos20`
- **html**: [`vellos.html#Vellos20`](../html/vellos.html#Vellos20)

---

<a id="Vellos21"></a>
<a id="vellos21"></a>
### [mission] mïsn/crön **322** — Vell-os 21 (322): Confirm Mu'hari

← prev (doc): [Vell-os 20 (321)](vellos.md#vellos20) | next (doc): [Vell-os 21a (323-327,355-359): Confirm Mu'hari](vellos.md#vellos21a) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | Earth (128) in Sol (130) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b368 & !b369` | — |
| `OnSuccess` | `b369` | [Vell-os 22 (360)](vellos.md#vellos22) |

**Inbound from**
- [Vell-os 20 (321)](vellos.md#vellos20) — `OnSuccess`

- **id**: `vellos#Vellos21`
- **html**: [`vellos.html#Vellos21`](../html/vellos.html#Vellos21)

---

<a id="Vellos21a"></a>
<a id="vellos21a"></a>
### [other] Vell-os 21a (323-327,355-359): Confirm Mu'hari

← prev (doc): [Vell-os 21 (322)](vellos.md#vellos21) | next (doc): [Vell-os 22 (360)](vellos.md#vellos22) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | Random Federation Gövt (128) Spöb |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 30% - 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 1-2 |
| Notes | Repeating mission. Travel locations also include Earth (128) in Sol (130), Spacedock II (133) in Tichel (129), New Babylon (134) in Nesre Primus (132), Spacedock III (136) in Alphara (131), Port Kane (137) in Kania (128), Las Vegas (140) in Vega (137), Spacedock IV (142) in Nesre Primus (132), and Spacedock V (150) in Nesre Secundus (133). |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b369 & !b370` | — |

- **id**: `vellos#Vellos21a`
- **html**: [`vellos.html#Vellos21a`](../html/vellos.html#Vellos21a)

---

<a id="Vellos22"></a>
<a id="vellos22"></a>
### [mission] mïsn/crön **360** — Vell-os 22 (360): Confirm Mu'hari

← prev (doc): [Vell-os 21a (323-327,355-359): Confirm Mu'hari](vellos.md#vellos21a) | next (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos86373) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 30% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b369 & !b370` | — |
| `OnSuccess` | `b370 b6666` | — |

**Inbound from**
- [Vell-os 21 (322)](vellos.md#vellos21) — `OnSuccess`

- **id**: `vellos#Vellos22`
- **html**: [`vellos.html#Vellos22`](../html/vellos.html#Vellos22)

---

<a id="resid-221-Generic_misn_delay_cron-pos86373"></a>
<a id="resid-221-generic_misn_delay_cron-pos86373"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Vell-os 22 (360)](vellos.md#vellos22) | next (doc): [Vell-os 23 (361)](vellos.md#vellos23 - unregistered cutoff) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `vellos#resid-221-Generic_misn_delay_cron@pos86373`

---

<a id="Vellos23 - Unregistered cutoff"></a>
<a id="vellos23 - unregistered cutoff"></a>
### [mission] mïsn/crön **361** — Vell-os 23 (361): Report to Krane

← prev (doc): [mïsn 221](vellos.md#resid-221-generic_misn_delay_cron-pos86373) | next (doc): [mïsn 649](vellos.md#renewdarts) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 5 |
| Notes | Unregistered cutoff. Accepting this mission grants Autumn Petal, Create Dart (Dart Bay), 3 Vell-os Dart fighters, and Vell-os Javelin. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b370) & !(b371 \| b6666)` | — |
| `OnAccept` | `H383 G223 T25042 G225 G226 G226 G226` | — |
| `OnSuccess` | `b371` | [Vell-os 25 (411)](vellos.md#vellos25) |

- **id**: `vellos#Vellos23 - Unregistered cutoff`
- **html**: [`vellos.html#Vellos23 - Unregistered cutoff`](../html/vellos.html#Vellos23 - Unregistered cutoff)

---

<a id="RenewDarts"></a>
<a id="renewdarts"></a>
### [node] mïsn/crön **649** — Vell-os Special (649): Renew darts

← prev (doc): [Vell-os 23 (361)](vellos.md#vellos23 - unregistered cutoff) | next (doc): [Vell-os 25 (411)](vellos.md#vellos25) →

| Field | Value |
|---|---|
| Available from | Random Non-ATMOS Gövt (161) Spöb |
| Travel to | N/A |
| Return to | N/A |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Repeating mission. All three darts must be lost before this mission will be available. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b371 & !O226` | — |
| `OnAccept` | `G226 G226 G226` | — |

- **id**: `vellos#RenewDarts`
- **html**: [`vellos.html#RenewDarts`](../html/vellos.html#RenewDarts)

---

<a id="Vellos25"></a>
<a id="vellos25"></a>
### [mission] mïsn/crön **411** — Vell-os 25 (411): Report Mu'hari

← prev (doc): [mïsn 649](vellos.md#renewdarts) | next (doc): [Vell-os 26 (412)](vellos.md#vellos26) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b371) & !b372` | — |
| `OnAccept` | `b417` | — |
| `OnSuccess` | `b372` | [Vell-os 26 (412)](vellos.md#vellos26) |
| `OnAbort` | `!b417` | — |

**Inbound from**
- [Vell-os 23 (361)](vellos.md#vellos23 - unregistered cutoff) — `OnSuccess`

- **id**: `vellos#Vellos25`
- **html**: [`vellos.html#Vellos25`](../html/vellos.html#Vellos25)

---

<a id="Vellos26"></a>
<a id="vellos26"></a>
### [mission] mïsn/crön **412** — Vell-os 26 (412): Liaise With Aurorans

← prev (doc): [Vell-os 25 (411)](vellos.md#vellos25) | next (doc): [Vell-os 24/24a (362/363-380,402-410): Report Mu'hari](vellos.md#vellos24) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Cunjo (297) in Sender (269) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b372) & !b373` | — |
| `OnSuccess` | `b373 b6031` | [Vell-os 27 (413)](vellos.md#vellos27) |

**Inbound from**
- [Vell-os 25 (411)](vellos.md#vellos25) — `OnSuccess`

- **id**: `vellos#Vellos26`
- **html**: [`vellos.html#Vellos26`](../html/vellos.html#Vellos26)

---

<a id="Vellos24"></a>
<a id="vellos24"></a>
### [other] Vell-os 24/24a (362/363-380,402-410): Report Mu'hari

← prev (doc): [Vell-os 26 (412)](vellos.md#vellos26) | next (doc): [Vell-os 27 (413)](vellos.md#vellos27) →

| Field | Value |
|---|---|
| Available from | See Notes |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |
| Notes | Repeating mission. Available locations include Sirius II (146) in Sirius (148), Diva (147) in Lalande 21185 (149), Menin (149) in Lesten (167), Viking (157) in Tichel (129), Mars (158) in Sol (130), Pyrogenesis I (161) in Nesre Secundus (133), Altia (163) in Altair (135), Snowmelt (164) in Fomalhaut (136), Boral I (167) in Arcturus (138), Haven (170) in Aldebaran (141), Georgia (175) in Nesre Primus (132), Syracuse (177) in Galvan (151), Lodestone (182) in Fire (156), Spacedock I (184) in Gateway (159), Greenwich (185) in Horizon (161), Thraine (188) in Gefjon (163), Helen (194) in Eeniar (169), Ryll (195) in Porto Rillia (170), Herald (204) in Avalon (183), Moonview (207) in Moonrise (184), Notas (208) in Nadir (186), Misfire (211) in Trishka (189), Gineia (213) in Outpost 819 (191), Brass (214) in Glimmer (193), Codec (215) in Codehaven (194), GLi-Tech-nia (216) in Rimshot (197), Goliath (217) in South Manchester (198), and Cornwall (218) in South Manchester (198). |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `[Vell-os 24] (P0 & b371) & !b417 [Vell-os 24a] (P0 & b371) & !(b417 \| b372)` | — |
| `OnAccept` | `b417` | — |
| `OnSuccess` | `!b417` | — |
| `OnAbort` | `!b417` | — |

- **id**: `vellos#Vellos24`
- **html**: [`vellos.html#Vellos24`](../html/vellos.html#Vellos24)

---

<a id="Vellos27"></a>
<a id="vellos27"></a>
### [mission] mïsn/crön **413** — Vell-os 27 (413): Invade Polaris Space

← prev (doc): [Vell-os 24/24a (362/363-380,402-410): Report Mu'hari](vellos.md#vellos24) | next (doc): [Vell-os 28 (414)](vellos.md#vellos28) →

| Field | Value |
|---|---|
| Available from | Cunjo (297) in Sender (269) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) and Allies |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 30 |
| Notes | Successful completion of this mission grants T1 rank, abilities, Winter Tempest and allows normal purchasing of ships and outfits. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b373) & !b374` | — |
| `OnSuccess` | `b374 !b424 L134 K135 G224 G336 D209` | [Vell-os 28 (414)](vellos.md#vellos28) |

**Inbound from**
- [Vell-os 26 (412)](vellos.md#vellos26) — `OnSuccess`

- **id**: `vellos#Vellos27`
- **html**: [`vellos.html#Vellos27`](../html/vellos.html#Vellos27)

---

<a id="Vellos28"></a>
<a id="vellos28"></a>
### [mission] mïsn/crön **414** — Vell-os 28 (414): Speak With Llyrell

← prev (doc): [Vell-os 27 (413)](vellos.md#vellos27) | next (doc): [Vell-os 29 (415)](vellos.md#vellos29) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Krypt (140) |
| Comp Govt. | Krypt (140) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b374) & !b375` | — |
| `OnSuccess` | `b375` | [Vell-os 29 (415)](vellos.md#vellos29) |

**Inbound from**
- [Vell-os 27 (413)](vellos.md#vellos27) — `OnSuccess`

- **id**: `vellos#Vellos28`
- **html**: [`vellos.html#Vellos28`](../html/vellos.html#Vellos28)

---

<a id="Vellos29"></a>
<a id="vellos29"></a>
### [mission] mïsn/crön **415** — Vell-os 29 (415): Speak With Krypt

← prev (doc): [Vell-os 28 (414)](vellos.md#vellos28) | next (doc): [mïsn 800](vellos.md#velloslink800) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Vellos (408) in Vellos (424) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Krypt (140) |
| Comp Legal Reward | 30 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b375) & !b376` | — |
| `OnSuccess` | `b376 S800` | [Vell-os 30 (416)](vellos.md#vellos30) |

**Inbound from**
- [Vell-os 28 (414)](vellos.md#vellos28) — `OnSuccess`

- **id**: `vellos#Vellos29`
- **html**: [`vellos.html#Vellos29`](../html/vellos.html#Vellos29)

---

<a id="VellosLink800"></a>
<a id="velloslink800"></a>
### [link_mission] mïsn/crön **800** — Vell-os Link (800): Head to Goliath

← prev (doc): [Vell-os 29 (415)](vellos.md#vellos29) | next (doc): [Vell-os 30 (416)](vellos.md#vellos30) →

| Field | Value |
|---|---|
| Return to | Goliath (217) in South Manchester (198) |

- **id**: `vellos#VellosLink800`
- **html**: [`vellos.html#VellosLink800`](../html/vellos.html#VellosLink800)

---

<a id="Vellos30"></a>
<a id="vellos30"></a>
### [mission] mïsn/crön **416** — Vell-os 30 (416): Attack Bureau HQ

← prev (doc): [mïsn 800](vellos.md#velloslink800) | next (doc): [Vell-os 31 (417)](vellos.md#vellos31 last) →

| Field | Value |
|---|---|
| Available from | Goliath (217) in South Manchester (198) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Auroran Empire (129) and Allies |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 50 |
| Notes | Successful completion of this mission grants T0 rank and abilities. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b376) & !b377` | — |
| `OnSuccess` | `b377 L135 K136 G337 D336` | [Vell-os 31 (417)](vellos.md#vellos31 last) |

**Inbound from**
- [Vell-os 29 (415)](vellos.md#vellos29) — `OnSuccess`

- **id**: `vellos#Vellos30`
- **html**: [`vellos.html#Vellos30`](../html/vellos.html#Vellos30)

---

<a id="Vellos31 LAST"></a>
<a id="vellos31 last"></a>
### [mission] mïsn/crön **417** — Vell-os 31 (417): Take Llyrell to Korell

← prev (doc): [Vell-os 30 (416)](vellos.md#vellos30)

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Korell (407) in Korell (414) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Krypt (140) |
| Comp Legal Reward | 10 |
| Notes | Final Vell-os mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b377) & !b330` | — |
| `OnAccept` | `b148 S718` | — |
| `OnSuccess` | `b330 !b90 b331 b332 b333 b334 b613 b9995 A718 b9500 M472 Q25048` | — |
| `OnFailure` | `A718` | — |
| `OnAbort` | `A718 !b148` | — |

**Inbound from**
- [Vell-os 30 (416)](vellos.md#vellos30) — `OnSuccess`

- **id**: `vellos#Vellos31 LAST`
- **html**: [`vellos.html#Vellos31 LAST`](../html/vellos.html#Vellos31 LAST)

---
