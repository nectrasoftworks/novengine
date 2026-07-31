# Federation Walkthrough

**Kind**: major  
**Source HTML**: [`html/federation.html`](../html/federation.html)  
**Nodes**: 68  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `428` [Federation 1 (428): Federation Resupply](#federation1) → [Federation 2 (429)](federation.md#federation2)
2. [mission] `429` [Federation 2 (429): Federation Resupply](#federation2) → [Federation 3 (430)](federation.md#federation3)
3. [mission] `430` [Federation 3 (430): Federation Resupply](#federation3) → [Federation 4 (431)](federation.md#federation4)
4. [mission] `431` [Federation 4 (431): Federation Resupply](#federation4) → [Federation 5 (432)](federation.md#federation5)
5. [mission] `432` [Federation 5 (432): Federation Resupply](#federation5) → [Federation 6 (433)](federation.md#federation6)
6. [mission] `433` [Federation 6 (433): Federation Resupply](#federation6) → [Federation 7 (434)](federation.md#federation7)
7. [mission] `434` [Federation 7 (434): Bring in Terrorist](#federation7) → [Federation 8 (435)](federation.md#federation8)
8. [mission] `435` [Federation 8 (435): Bring in Spy](#federation8) → [Federation 9 (436)](federation.md#federation9)
9. [mission] `436` [Federation 9 (436): Bring in Dissident](#federation9) → [Federation 10 (437)](federation.md#federation10)
10. [mission] `437` [Federation 10 (437): Bring in Political Dissident](#federation10) → [Federation 11 (438)](federation.md#federation11)
11. [mission] `438` [Federation 11 (438): Bring in Political Dissident](#federation11) → [Federation 12 (439)](federation.md#federation12)
12. [mission] `439` [Federation 12 (439): Bring in Fed Councilor](#federation12) → [Federation 13 (443)](federation.md#federation13)
13. [mission] `443` [Federation 13 (443): Infiltrate the Rebels](#federation13) → [Federation 14 (441)](federation.md#federation14)
14. [mission] `440` [Federation 13 (440): Infiltrate the Rebels](#federation13frombountyhunter) → [Federation 14 (441)](federation.md#federation14)
15. [link_mission] `783` [Federation Link (783): Meet With Merrol DockMaster](#federationlink783)
16. [mission] `441` [Federation 14 (441): Rebel Food Drop](#federation14) → [Federation 15 (444)](federation.md#federation15)
17. [mission] `442` [Federation 14a (442): Regular Food Run](#federation14a)
18. [link_mission] `819` [Federation Link (819): Drop By Merrol Bar](#federationlink819)
19. [other] — [Federation Link From Rebel](#federation13fromrebel)
20. [mission] `444` [Federation 15 (444): Rebel Equipment Drop](#federation15) → [Federation 16 (446)](federation.md#federation16)
21. [mission] `445` [Federation 15a (445): Regular Equipment Run](#federation15a)
22. [link_mission] `819` [Federation Link (819): Drop By Merrol Bar](#federationlink819)
23. [mission] `446` [Federation 16 (446): Rescue Agent](#federation16) → [Federation 8 (435)](federation.md#federation8)
24. [link_mission] `819` [Federation Link (819): Drop By Merrol Bar](#federationlink819)
25. [mission] `447` [Federation 17 (447): Receive Instructions from Krane](#federation17) → [Federation 19 (450)](federation.md#federation19)
26. [mission] `448` [Federation 17 (448): Receive Instructions from Krane](#federation17) → [Federation 19 (450)](federation.md#federation19)
27. [mission] `450` [Federation 19 (450): Rescue Rebel](#federation19) → [Federation 20 (451)](federation.md#federation20)
28. [mission] `449` [Federation 18 (449): Regain your life](#federation18) → [Rebel Link From Federation](rebellion.md#rebel4linkfromfederation)
29. [mission] `452` [Federation 21 (452): Rebel Insertion](#federation21) → [Federation 22 (453)](federation.md#federation22)
30. [mission] `451` [Federation 20 (451): Insert Bureau Agent](#federation20) → [Federation 19 (450)](federation.md#federation19)
31. [mission] `453` [Federation 22 (453): Scout Moash Space](#federation22) → [Federation 23 (454)](federation.md#federation23)
32. [mission] `454` [Federation 23 (454): Distract Moash House](#federation23) → [Federation 24 (455)](federation.md#federation24)
33. [mission] `455` [Federation 24 (455): Talk to Moash Elders](#federation24) → [Federation 25 (456)](federation.md#federation25)
34. [mission] `456` [Federation 25 (456): Return With Response](#federation25) → [Federation 26 (457)](federation.md#federation26)
35. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos63050)
36. [mission] `457` [Federation 26 (457): Deliver Instructions](#federation26) → [Federation 27 (458)](federation.md#federation27)
37. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos65337)
38. [mission] `458` [Federation 27 (458): Deliver Further Instructions](#federation27) → [Federation 28 (459)](federation.md#federation28)
39. [mission] `459` [Federation 28 (459): Re-Infiltrate Rebels](#federation28) → [Federation 29 (460)](federation.md#federation29)
40. [mission] `460` [Federation 29 (460): Carry Rebel Message](#federation29) → [Federation 30 (461)](federation.md#federation30)
41. [mission] `461` [Federation 30 (461): Carry Reply](#federation30) → [Federation 31 (462)](federation.md#federation31)
42. [mission] `462` [Federation 31 (462): Organize Meeting](#federation31) → [Federation 32 (463)](federation.md#federation32)
43. [mission] `463` [Federation 32 (463): Lead Attack on Rebels](#federation32) → [Federation 33 (464)](federation.md#federation33)
44. [mission] `464` [Federation 33 (464): Deliver Final Instructions](#federation33) → [Federation 34 (465)](federation.md#federation34)
45. [mission] `465` [Federation 34 (465): Chat With Federation President](#federation34) → [Federation 35 (466)](federation.md#federation35)
46. [mission] `466` [Federation 35 (466): Polaris Diplomatic Mission](#federation35) → [Federation 36 (467)](federation.md#federation36)
47. [mission] `467` [Federation 36 (467): Return With Polaris Proposal](#federation36) → [Federation 37 (468)](federation.md#federation37)
48. [mission] `468` [Federation 37 (468): Scout Polaris Space](#federation37) → [Federation 38 (469)](federation.md#federation38)
49. [mission] `469` [Federation 38 (469): Scout Polaris Space](#federation38) → [Federation 39 (470)](federation.md#federation39)
50. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos88310)
51. [mission] `470` [Federation 39 (470): Fetch Polaris Leader](#federation39) → [Federation 40 (471)](federation.md#federation40)
52. [mission] `471` [Federation 40 (471): Meet Auroran Forces](#federation40) → [Federation 41 (472)](federation.md#federation41)
53. [mission] `472` [Federation 41 (472): Lead Auroran Forces](#federation41) → [Federation 42 (473)](federation.md#federation42)
54. [link_mission] `786` [Federation Link (786): Report Back to Krane](#federationlink786)
55. [mission] `473` [Federation 42 (473): Destroy Polaris Raven](#federation42) → [Federation 43 (474)](federation.md#federation43)
56. [mission] `613` [Federation 46 (613): Destroy Polaris Cruiser](#federation46) → [Federation 43 (474)](federation.md#federation43)
57. [mission] `474` [Federation 43 (474): Take Krane to Earth](#federation43)
58. [other] — [Federation Forced](#federationforced)
59. [node] `575` [Federation 18 - forced (575): Rescue Rebel](#federation18forced) → [mïsn 590](federation.md#federation20forced)
60. [node] `576` [Federation 19 - forced (576): Insert Bureau Agent](#federation19forced) → [mïsn 575](federation.md#federation18forced)
61. [node] `590` [Federation 20 - forced (590): Rebel Insertion](#federation20forced)
62. [node] `592` [Federation 22 - forced (592): Pass on Message](#federation22forced) → [mïsn 593](federation.md#federation23forced)
63. [node] `591` [Federation 21 - forced (591): Regain your life](#federation21forced) → [Rebel Link From Federation](rebellion.md#rebel5linkfromfederation)
64. [node] `593` [Federation 23 - forced (593): Pass on Message](#federation23forced) → [mïsn 591](federation.md#federation21forced)
65. [other] — [Federation Forced End](#federationforced3005end)
66. [node] `594` [Federation 24 - forced (594): Steal Wraith Technology](#federation24forced) → [mïsn 595](federation.md#federation25forced)
67. [node] `595` [Federation 25 - forced (595): Steal Wraith Technology](#federation25forced) → [mïsn 596](federation.md#federation26forced)
68. [node] `596` [Federation 26 - forced (596): A Parting Gift](#federation26forced)

## Nodes

<a id="Federation1"></a>
<a id="federation1"></a>
### [mission] mïsn/crön **428** — Federation 1 (428): Federation Resupply

next (doc): [Federation 2 (429)](federation.md#federation2) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) spöb |
| Travel to | N/A |
| Return to | Spacedock III (136) in Alphara (131) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 50% |
| Legal Record | 2 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | 20 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!(b511 \| b515) & !(b50 \| b6666)` | — |
| `OnAccept` | `b511` | — |
| `OnRefuse` | `b6666` | — |
| `OnSuccess` | `b50 b512 b515 b518` | [Federation 2 (429)](federation.md#federation2) |
| `OnFailure` | `b50 !b511` | — |
| `OnAbort` | `b50 !b511` | — |

- **id**: `federation#Federation1`
- **html**: [`federation.html#Federation1`](../html/federation.html#Federation1)

---

<a id="Federation2"></a>
<a id="federation2"></a>
### [mission] mïsn/crön **429** — Federation 2 (429): Federation Resupply

← prev (doc): [Federation 1 (428)](federation.md#federation1) | next (doc): [Federation 3 (430)](federation.md#federation3) →

| Field | Value |
|---|---|
| Available from | Spacedock III (136) in Alphara (131) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Spacedock II (133) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 20 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b50 & !b51` | — |
| `OnSuccess` | `b51` | [Federation 3 (430)](federation.md#federation3) |

**Inbound from**
- [Federation 1 (428)](federation.md#federation1) — `OnSuccess`

- **id**: `federation#Federation2`
- **html**: [`federation.html#Federation2`](../html/federation.html#Federation2)

---

<a id="Federation3"></a>
<a id="federation3"></a>
### [mission] mïsn/crön **430** — Federation 3 (430): Federation Resupply

← prev (doc): [Federation 2 (429)](federation.md#federation2) | next (doc): [Federation 4 (431)](federation.md#federation4) →

| Field | Value |
|---|---|
| Available from | Spacedock II (133) in Tichel (129) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Spacedock II (133) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 55% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 20 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b51 & !b52` | — |
| `OnSuccess` | `b52` | [Federation 4 (431)](federation.md#federation4) |

**Inbound from**
- [Federation 2 (429)](federation.md#federation2) — `OnSuccess`

- **id**: `federation#Federation3`
- **html**: [`federation.html#Federation3`](../html/federation.html#Federation3)

---

<a id="Federation4"></a>
<a id="federation4"></a>
### [mission] mïsn/crön **431** — Federation 4 (431): Federation Resupply

← prev (doc): [Federation 3 (430)](federation.md#federation3) | next (doc): [Federation 5 (432)](federation.md#federation5) →

| Field | Value |
|---|---|
| Available from | Spacedock II (133) in Tichel (129) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Spacedock III (136) in Alphara (131) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 20 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b52 & !b53` | — |
| `OnSuccess` | `b53` | [Federation 5 (432)](federation.md#federation5) |

**Inbound from**
- [Federation 3 (430)](federation.md#federation3) — `OnSuccess`

- **id**: `federation#Federation4`
- **html**: [`federation.html#Federation4`](../html/federation.html#Federation4)

---

<a id="Federation5"></a>
<a id="federation5"></a>
### [mission] mïsn/crön **432** — Federation 5 (432): Federation Resupply

← prev (doc): [Federation 4 (431)](federation.md#federation4) | next (doc): [Federation 6 (433)](federation.md#federation6) →

| Field | Value |
|---|---|
| Available from | Spacedock III (136) in Alphara (131) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Spacedock V (150) in Nesre Secundus (133) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 55% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 20 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b53 & !b54` | — |
| `OnSuccess` | `b54` | [Federation 6 (433)](federation.md#federation6) |

**Inbound from**
- [Federation 4 (431)](federation.md#federation4) — `OnSuccess`

- **id**: `federation#Federation5`
- **html**: [`federation.html#Federation5`](../html/federation.html#Federation5)

---

<a id="Federation6"></a>
<a id="federation6"></a>
### [mission] mïsn/crön **433** — Federation 6 (433): Federation Resupply

← prev (doc): [Federation 5 (432)](federation.md#federation5) | next (doc): [Federation 7 (434)](federation.md#federation7) →

| Field | Value |
|---|---|
| Available from | Spacedock V (150) in Nesre Secundus (133) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Spacedock II (133) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 20 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b54 & !b55` | — |
| `OnSuccess` | `b55` | [Federation 7 (434)](federation.md#federation7) |

**Inbound from**
- [Federation 5 (432)](federation.md#federation5) — `OnSuccess`

- **id**: `federation#Federation6`
- **html**: [`federation.html#Federation6`](../html/federation.html#Federation6)

---

<a id="Federation7"></a>
<a id="federation7"></a>
### [mission] mïsn/crön **434** — Federation 7 (434): Bring in Terrorist

← prev (doc): [Federation 6 (433)](federation.md#federation6) | next (doc): [Federation 8 (435)](federation.md#federation8) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Random Federation (128) spöb |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b55 & !b56` | — |
| `OnSuccess` | `b56` | [Federation 8 (435)](federation.md#federation8) |

**Inbound from**
- [Federation 6 (433)](federation.md#federation6) — `OnSuccess`

- **id**: `federation#Federation7`
- **html**: [`federation.html#Federation7`](../html/federation.html#Federation7)

---

<a id="Federation8"></a>
<a id="federation8"></a>
### [mission] mïsn/crön **435** — Federation 8 (435): Bring in Spy

← prev (doc): [Federation 7 (434)](federation.md#federation7) | next (doc): [Federation 9 (436)](federation.md#federation9) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Random Federation (128) spöb |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 45% |
| Legal Record | 3 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b56 & !b57` | — |
| `OnSuccess` | `b57` | [Federation 9 (436)](federation.md#federation9) |

**Inbound from**
- [Federation 7 (434)](federation.md#federation7) — `OnSuccess`
- [Federation 16 (446)](federation.md#federation16) — `OnSuccess`

- **id**: `federation#Federation8`
- **html**: [`federation.html#Federation8`](../html/federation.html#Federation8)

---

<a id="Federation9"></a>
<a id="federation9"></a>
### [mission] mïsn/crön **436** — Federation 9 (436): Bring in Dissident

← prev (doc): [Federation 8 (435)](federation.md#federation8) | next (doc): [Federation 10 (437)](federation.md#federation10) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Random Federation (128) spöb |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 45% |
| Legal Record | 4 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b57 & !b58` | — |
| `OnSuccess` | `b58` | [Federation 10 (437)](federation.md#federation10) |

**Inbound from**
- [Federation 8 (435)](federation.md#federation8) — `OnSuccess`

- **id**: `federation#Federation9`
- **html**: [`federation.html#Federation9`](../html/federation.html#Federation9)

---

<a id="Federation10"></a>
<a id="federation10"></a>
### [mission] mïsn/crön **437** — Federation 10 (437): Bring in Political Dissident

← prev (doc): [Federation 9 (436)](federation.md#federation9) | next (doc): [Federation 11 (438)](federation.md#federation11) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Random Federation (128) spöb |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 45% |
| Legal Record | 5 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 45,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 4 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b58 & !b59` | — |
| `OnSuccess` | `b59` | [Federation 11 (438)](federation.md#federation11) |

**Inbound from**
- [Federation 9 (436)](federation.md#federation9) — `OnSuccess`

- **id**: `federation#Federation10`
- **html**: [`federation.html#Federation10`](../html/federation.html#Federation10)

---

<a id="Federation11"></a>
<a id="federation11"></a>
### [mission] mïsn/crön **438** — Federation 11 (438): Bring in Political Dissident

← prev (doc): [Federation 10 (437)](federation.md#federation10) | next (doc): [Federation 12 (439)](federation.md#federation12) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Port Kane (137) in Kania (128) |
| Return to | N/A |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 35% |
| Legal Record | 10 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b59 & !b60` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b60` | [Federation 12 (439)](federation.md#federation12) |

**Inbound from**
- [Federation 10 (437)](federation.md#federation10) — `OnSuccess`

- **id**: `federation#Federation11`
- **html**: [`federation.html#Federation11`](../html/federation.html#Federation11)

---

<a id="Federation12"></a>
<a id="federation12"></a>
### [mission] mïsn/crön **439** — Federation 12 (439): Bring in Fed Councilor

← prev (doc): [Federation 11 (438)](federation.md#federation11) | next (doc): [Federation 13 (443)](federation.md#federation13) →

| Field | Value |
|---|---|
| Available from | Port Kane (137) in Kania (128) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 150,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 6 |
| Notes | Refusing this mission leads to the Rebel storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b60 & !b124` | — |
| `OnRefuse` | `b124 S787` | [mïsn 787](rebellion.md#rebel1fromfederation) |
| `OnSuccess` | `b61 b510 b124 K128` | [Federation 13 (443)](federation.md#federation13) |

**References**
- via Notes: [rebellion](rebellion.md)

**Inbound from**
- [Federation 11 (438)](federation.md#federation11) — `OnSuccess`

- **id**: `federation#Federation12`
- **html**: [`federation.html#Federation12`](../html/federation.html#Federation12)

---

<a id="Federation13"></a>
<a id="federation13"></a>
### [mission] mïsn/crön **443** — Federation 13 (443): Infiltrate the Rebels

← prev (doc): [Federation 12 (439)](federation.md#federation12) | next (doc): [Federation 13 (440)](federation.md#federation13frombountyhunter) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Rebellion (141) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 4 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b61 & !(b8 \| b62)` | — |
| `OnAccept` | `k148` | — |
| `OnRefuse` | `D188 G348` | — |
| `OnSuccess` | `b62 b510 S783` | [Federation 14 (441)](federation.md#federation14) |

**Inbound from**
- [Federation 12 (439)](federation.md#federation12) — `OnSuccess`

- **id**: `federation#Federation13`
- **html**: [`federation.html#Federation13`](../html/federation.html#Federation13)

---

<a id="Federation13FromBountyHunter"></a>
<a id="federation13frombountyhunter"></a>
### [mission] mïsn/crön **440** — Federation 13 (440): Infiltrate the Rebels

← prev (doc): [Federation 13 (443)](federation.md#federation13) | next (doc): [mïsn 783](federation.md#federationlink783) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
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
| Pay Value | Rebellion (141) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |
| Notes | From Bounty Hunter storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b61 & (b8 \| b500)) & !b62` | — |
| `OnAccept` | `k148` | — |
| `OnSuccess` | `b62 S783` | [Federation 14 (441)](federation.md#federation14) |

**References**
- via Notes: [bountyhunter](bountyhunter.md)

**Inbound from**
- [Bounty Hunter 9 (279)](bountyhunter.md#bountyhunter9) — `OnFailure`

- **id**: `federation#Federation13FromBountyHunter`
- **html**: [`federation.html#Federation13FromBountyHunter`](../html/federation.html#Federation13FromBountyHunter)

---

<a id="FederationLink783"></a>
<a id="federationlink783"></a>
### [link_mission] mïsn/crön **783** — Federation Link (783): Meet With Merrol DockMaster

← prev (doc): [Federation 13 (440)](federation.md#federation13frombountyhunter) | next (doc): [Federation 14 (441)](federation.md#federation14) →

| Field | Value |
|---|---|
| Return to | Merrol (171) in Aldebaran (141) |
| Cargo | 1 ton |

- **id**: `federation#FederationLink783`
- **html**: [`federation.html#FederationLink783`](../html/federation.html#FederationLink783)

---

<a id="Federation14"></a>
<a id="federation14"></a>
### [mission] mïsn/crön **441** — Federation 14 (441): Rebel Food Drop

← prev (doc): [mïsn 783](federation.md#federationlink783) | next (doc): [Federation 14a (442)](federation.md#federation14a) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Las Vegas (140) in Vega (137) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b62 & !b63` | — |
| `OnSuccess` | `b63 S819` | [Federation 15 (444)](federation.md#federation15) |

**Inbound from**
- [Federation 13 (443)](federation.md#federation13) — `OnSuccess`
- [Federation 13 (440)](federation.md#federation13frombountyhunter) — `OnSuccess`

- **id**: `federation#Federation14`
- **html**: [`federation.html#Federation14`](../html/federation.html#Federation14)

---

<a id="Federation14a"></a>
<a id="federation14a"></a>
### [mission] mïsn/crön **442** — Federation 14a (442): Regular Food Run

← prev (doc): [Federation 14 (441)](federation.md#federation14) | next (doc): [mïsn 819](federation.md#federationlink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Las Vegas (140) in Vega (137) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 85% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 1 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b63 & !b148` | — |

- **id**: `federation#Federation14a`
- **html**: [`federation.html#Federation14a`](../html/federation.html#Federation14a)

---

<a id="FederationLink819"></a>
<a id="federationlink819"></a>
### [link_mission] mïsn/crön **819** — Federation Link (819): Drop By Merrol Bar

← prev (doc): [Federation 14a (442)](federation.md#federation14a) | next (doc): [Federation Link From Rebel](federation.md#federation13fromrebel) →

- **id**: `federation#FederationLink819@pos34839`
- **html**: [`federation.html#FederationLink819`](../html/federation.html#FederationLink819)

---

<a id="Federation13FromRebel"></a>
<a id="federation13fromrebel"></a>
### [other] Federation Link From Rebel

← prev (doc): [mïsn 819](federation.md#federationlink819) | next (doc): [Federation 15 (444)](federation.md#federation15) →

**Inbound from**
- [Federation 13 (611)](rebellion.md#federation13fromrebel) — `OnSuccess`

- **id**: `federation#Federation13FromRebel`
- **html**: [`federation.html#Federation13FromRebel`](../html/federation.html#Federation13FromRebel)

---

<a id="Federation15"></a>
<a id="federation15"></a>
### [mission] mïsn/crön **444** — Federation 15 (444): Rebel Equipment Drop

← prev (doc): [Federation Link From Rebel](federation.md#federation13fromrebel) | next (doc): [Federation 15a (445)](federation.md#federation15a) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Menin (149) in Lesten (167) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 15 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b63 & !b64` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b64 S819` | [Federation 16 (446)](federation.md#federation16) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Federation 14 (441)](federation.md#federation14) — `OnSuccess`

- **id**: `federation#Federation15`
- **html**: [`federation.html#Federation15`](../html/federation.html#Federation15)

---

<a id="Federation15a"></a>
<a id="federation15a"></a>
### [mission] mïsn/crön **445** — Federation 15a (445): Regular Equipment Run

← prev (doc): [Federation 15 (444)](federation.md#federation15) | next (doc): [mïsn 819](federation.md#federationlink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Menin (149) in Lesten (167) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 70% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 15 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b64 & !b148` | — |

- **id**: `federation#Federation15a`
- **html**: [`federation.html#Federation15a`](../html/federation.html#Federation15a)

---

<a id="FederationLink819"></a>
<a id="federationlink819"></a>
### [link_mission] mïsn/crön **819** — Federation Link (819): Drop By Merrol Bar

← prev (doc): [Federation 15a (445)](federation.md#federation15a) | next (doc): [Federation 16 (446)](federation.md#federation16) →

- **id**: `federation#FederationLink819@pos39812`
- **html**: [`federation.html#FederationLink819`](../html/federation.html#FederationLink819)

---

<a id="Federation16"></a>
<a id="federation16"></a>
### [mission] mïsn/crön **446** — Federation 16 (446): Rescue Agent

← prev (doc): [mïsn 819](federation.md#federationlink819) | next (doc): [mïsn 819](federation.md#federationlink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation (128) Spöb |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b64 & !b65` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b65 S819` | [Federation 8 (435)](federation.md#federation8) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Federation 15 (444)](federation.md#federation15) — `OnSuccess`

- **id**: `federation#Federation16`
- **html**: [`federation.html#Federation16`](../html/federation.html#Federation16)

---

<a id="FederationLink819"></a>
<a id="federationlink819"></a>
### [link_mission] mïsn/crön **819** — Federation Link (819): Drop By Merrol Bar

← prev (doc): [Federation 16 (446)](federation.md#federation16) | next (doc): [Federation 17 (447)](federation.md#federation17) →

- **id**: `federation#FederationLink819@pos41999`
- **html**: [`federation.html#FederationLink819`](../html/federation.html#FederationLink819)

---

<a id="Federation17"></a>
<a id="federation17"></a>
### [mission] mïsn/crön **447** — Federation 17 (447): Receive Instructions from Krane

← prev (doc): [mïsn 819](federation.md#federationlink819) | next (doc): [Federation 17 (448)](federation.md#federation17) →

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
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b65 & !(b8 \| b66)` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b66 b509` | [Federation 19 (450)](federation.md#federation19) |

- **id**: `federation#Federation17@pos42621`
- **html**: [`federation.html#Federation17`](../html/federation.html#Federation17)

---

<a id="Federation17"></a>
<a id="federation17"></a>
### [mission] mïsn/crön **448** — Federation 17 (448): Receive Instructions from Krane

← prev (doc): [Federation 17 (447)](federation.md#federation17) | next (doc): [Federation 19 (450)](federation.md#federation19) →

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
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 2 |
| Notes | From Bounty Hunter or Rebel storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b65 & (b8 \| b500)) & !(b66 \| b3000)` | — |
| `OnSuccess` | `R(b66 b3000)` | [Federation 19 (450)](federation.md#federation19) |

**References**
- via Notes: [bountyhunter](bountyhunter.md)
- via Notes: [rebellion](rebellion.md)

- **id**: `federation#Federation17@pos44488`
- **html**: [`federation.html#Federation17`](../html/federation.html#Federation17)

---

<a id="Federation19"></a>
<a id="federation19"></a>
### [mission] mïsn/crön **450** — Federation 19 (450): Rescue Rebel

← prev (doc): [Federation 17 (448)](federation.md#federation17) | next (doc): [Federation 18 (449)](federation.md#federation18) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation (128) Spöb |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b66 & !(b123 \| b148)` | — |
| `OnSuccess` | `b123` | [Federation 20 (451)](federation.md#federation20) |

**Inbound from**
- [Federation 17 (447)](federation.md#federation17) — `OnSuccess`
- [Federation 17 (448)](federation.md#federation17) — `OnSuccess`
- [Federation 20 (451)](federation.md#federation20) — `OnSuccess`

- **id**: `federation#Federation19`
- **html**: [`federation.html#Federation19`](../html/federation.html#Federation19)

---

<a id="Federation18"></a>
<a id="federation18"></a>
### [mission] mïsn/crön **449** — Federation 18 (449): Regain your life

← prev (doc): [Federation 19 (450)](federation.md#federation19) | next (doc): [Federation 21 (452)](federation.md#federation21) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Rebel I (419) in Evlei (468) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |
| Notes | From Bounty Hunter or Rebel storyline. Successful completion of this mission leads to the Rebel storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b66 & (b8 \| b500)) & !b509` | — |
| `OnSuccess` | `b509 b128` | [Rebel Link From Federation](rebellion.md#rebel4linkfromfederation) |

**References**
- via Notes: [bountyhunter](bountyhunter.md)
- via Notes: [rebellion](rebellion.md)
- via Notes: [rebellion](rebellion.md)

- **id**: `federation#Federation18`
- **html**: [`federation.html#Federation18`](../html/federation.html#Federation18)

---

<a id="Federation21"></a>
<a id="federation21"></a>
### [mission] mïsn/crön **452** — Federation 21 (452): Rebel Insertion

← prev (doc): [Federation 18 (449)](federation.md#federation18) | next (doc): [Federation 20 (451)](federation.md#federation20) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b66 & !b67` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b67` | [Federation 22 (453)](federation.md#federation22) |
| `OnAbort` | `S819` | — |

- **id**: `federation#Federation21`
- **html**: [`federation.html#Federation21`](../html/federation.html#Federation21)

---

<a id="Federation20"></a>
<a id="federation20"></a>
### [mission] mïsn/crön **451** — Federation 20 (451): Insert Bureau Agent

← prev (doc): [Federation 21 (452)](federation.md#federation21) | next (doc): [Federation 22 (453)](federation.md#federation22) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b123` | — |
| `OnSuccess` | `!b123` | [Federation 19 (450)](federation.md#federation19) |

**Inbound from**
- [Federation 19 (450)](federation.md#federation19) — `OnSuccess`

- **id**: `federation#Federation20`
- **html**: [`federation.html#Federation20`](../html/federation.html#Federation20)

---

<a id="Federation22"></a>
<a id="federation22"></a>
### [mission] mïsn/crön **453** — Federation 22 (453): Scout Moash Space

← prev (doc): [Federation 20 (451)](federation.md#federation20) | next (doc): [Federation 23 (454)](federation.md#federation23) →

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
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b67 & !b68` | — |
| `OnAccept` | `L148` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b68` | [Federation 23 (454)](federation.md#federation23) |

**Inbound from**
- [Federation 21 (452)](federation.md#federation21) — `OnSuccess`

- **id**: `federation#Federation22`
- **html**: [`federation.html#Federation22`](../html/federation.html#Federation22)

---

<a id="Federation23"></a>
<a id="federation23"></a>
### [mission] mïsn/crön **454** — Federation 23 (454): Distract Moash House

← prev (doc): [Federation 22 (453)](federation.md#federation22) | next (doc): [Federation 24 (455)](federation.md#federation24) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | Courageous (379) in Moash Rep (365) |
| Return to | New England (138) in Wolf 359 (162) |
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
| Pay Value | Family Moash (131) |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b68 & !b69` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b69` | [Federation 24 (455)](federation.md#federation24) |

**Inbound from**
- [Federation 22 (453)](federation.md#federation22) — `OnSuccess`

- **id**: `federation#Federation23`
- **html**: [`federation.html#Federation23`](../html/federation.html#Federation23)

---

<a id="Federation24"></a>
<a id="federation24"></a>
### [mission] mïsn/crön **455** — Federation 24 (455): Talk to Moash Elders

← prev (doc): [Federation 23 (454)](federation.md#federation23) | next (doc): [Federation 25 (456)](federation.md#federation25) →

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
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b69 & !b70` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b70` | [Federation 25 (456)](federation.md#federation25) |

**Inbound from**
- [Federation 23 (454)](federation.md#federation23) — `OnSuccess`

- **id**: `federation#Federation24`
- **html**: [`federation.html#Federation24`](../html/federation.html#Federation24)

---

<a id="Federation25"></a>
<a id="federation25"></a>
### [mission] mïsn/crön **456** — Federation 25 (456): Return With Response

← prev (doc): [Federation 24 (455)](federation.md#federation24) | next (doc): [mïsn 221](federation.md#resid-221-generic_misn_delay_cron-pos63050) →

| Field | Value |
|---|---|
| Available from | Moash (380) in Moash (366) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b70 & !b71` | — |
| `OnSuccess` | `b71 b6666` | [Federation 26 (457)](federation.md#federation26) |

**Inbound from**
- [Federation 24 (455)](federation.md#federation24) — `OnSuccess`

- **id**: `federation#Federation25`
- **html**: [`federation.html#Federation25`](../html/federation.html#Federation25)

---

<a id="resid-221-Generic_misn_delay_cron-pos63050"></a>
<a id="resid-221-generic_misn_delay_cron-pos63050"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Federation 25 (456)](federation.md#federation25) | next (doc): [Federation 26 (457)](federation.md#federation26) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `federation#resid-221-Generic_misn_delay_cron@pos63050`

---

<a id="Federation26"></a>
<a id="federation26"></a>
### [mission] mïsn/crön **457** — Federation 26 (457): Deliver Instructions

← prev (doc): [mïsn 221](federation.md#resid-221-generic_misn_delay_cron-pos63050) | next (doc): [mïsn 221](federation.md#resid-221-generic_misn_delay_cron-pos65337) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Moash (380) in Moash (366) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b71 & !(b72 \| b6666)` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b72 b6666` | [Federation 27 (458)](federation.md#federation27) |

**Inbound from**
- [Federation 25 (456)](federation.md#federation25) — `OnSuccess`

- **id**: `federation#Federation26`
- **html**: [`federation.html#Federation26`](../html/federation.html#Federation26)

---

<a id="resid-221-Generic_misn_delay_cron-pos65337"></a>
<a id="resid-221-generic_misn_delay_cron-pos65337"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Federation 26 (457)](federation.md#federation26) | next (doc): [Federation 27 (458)](federation.md#federation27) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `federation#resid-221-Generic_misn_delay_cron@pos65337`

---

<a id="Federation27"></a>
<a id="federation27"></a>
### [mission] mïsn/crön **458** — Federation 27 (458): Deliver Further Instructions

← prev (doc): [mïsn 221](federation.md#resid-221-generic_misn_delay_cron-pos65337) | next (doc): [Federation 28 (459)](federation.md#federation28) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) Spöb |
| Travel to | Moash (380) in Moash (366) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b72 & !(b73 \| b6666)` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b73` | [Federation 28 (459)](federation.md#federation28) |

**Inbound from**
- [Federation 26 (457)](federation.md#federation26) — `OnSuccess`

- **id**: `federation#Federation27`
- **html**: [`federation.html#Federation27`](../html/federation.html#Federation27)

---

<a id="Federation28"></a>
<a id="federation28"></a>
### [mission] mïsn/crön **459** — Federation 28 (459): Re-Infiltrate Rebels

← prev (doc): [Federation 27 (458)](federation.md#federation27) | next (doc): [Federation 29 (460)](federation.md#federation29) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b73 & !b74` | — |
| `OnAccept` | `k148` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b74` | [Federation 29 (460)](federation.md#federation29) |

**Inbound from**
- [Federation 27 (458)](federation.md#federation27) — `OnSuccess`

- **id**: `federation#Federation28`
- **html**: [`federation.html#Federation28`](../html/federation.html#Federation28)

---

<a id="Federation29"></a>
<a id="federation29"></a>
### [mission] mïsn/crön **460** — Federation 29 (460): Carry Rebel Message

← prev (doc): [Federation 28 (459)](federation.md#federation28) | next (doc): [Federation 30 (461)](federation.md#federation30) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Rebel II (421) in Koria (483) |
| Return to | New Babylon (134) in Nesre Primus (132) |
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
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b74 & !b75` | — |
| `OnSuccess` | `b75` | [Federation 30 (461)](federation.md#federation30) |

**Inbound from**
- [Federation 28 (459)](federation.md#federation28) — `OnSuccess`

- **id**: `federation#Federation29`
- **html**: [`federation.html#Federation29`](../html/federation.html#Federation29)

---

<a id="Federation30"></a>
<a id="federation30"></a>
### [mission] mïsn/crön **461** — Federation 30 (461): Carry Reply

← prev (doc): [Federation 29 (460)](federation.md#federation29) | next (doc): [Federation 31 (462)](federation.md#federation31) →

| Field | Value |
|---|---|
| Available from | New Babylon (134) in Nesre Primus (132) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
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
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |
| Notes | Unregistered cutoff. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(p0 & b75) & !b76` | — |
| `OnSuccess` | `b76` | [Federation 31 (462)](federation.md#federation31) |

**Inbound from**
- [Federation 29 (460)](federation.md#federation29) — `OnSuccess`

- **id**: `federation#Federation30`
- **html**: [`federation.html#Federation30`](../html/federation.html#Federation30)

---

<a id="Federation31"></a>
<a id="federation31"></a>
### [mission] mïsn/crön **462** — Federation 31 (462): Organize Meeting

← prev (doc): [Federation 30 (461)](federation.md#federation30) | next (doc): [Federation 32 (463)](federation.md#federation32) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | New Babylon (134) in Nesre Primus (132) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b76) & !b77` | — |
| `OnSuccess` | `b77` | [Federation 32 (463)](federation.md#federation32) |

**Inbound from**
- [Federation 30 (461)](federation.md#federation30) — `OnSuccess`

- **id**: `federation#Federation31`
- **html**: [`federation.html#Federation31`](../html/federation.html#Federation31)

---

<a id="Federation32"></a>
<a id="federation32"></a>
### [mission] mïsn/crön **463** — Federation 32 (463): Lead Attack on Rebels

← prev (doc): [Federation 31 (462)](federation.md#federation31) | next (doc): [Federation 33 (464)](federation.md#federation33) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | Rebel II (421) in Koria (483) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 15 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b77) & !b78` | — |
| `OnAccept` | `L148` | — |
| `OnSuccess` | `b78 b148 b6031 b8900` | [Federation 33 (464)](federation.md#federation33) |

**Inbound from**
- [Federation 31 (462)](federation.md#federation31) — `OnSuccess`

- **id**: `federation#Federation32`
- **html**: [`federation.html#Federation32`](../html/federation.html#Federation32)

---

<a id="Federation33"></a>
<a id="federation33"></a>
### [mission] mïsn/crön **464** — Federation 33 (464): Deliver Final Instructions

← prev (doc): [Federation 32 (463)](federation.md#federation32) | next (doc): [Federation 34 (465)](federation.md#federation34) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) Spöb |
| Travel to | Moash (380) in Moash (366) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Family Moash (131) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b78) & !b79` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b79 b332` | [Federation 34 (465)](federation.md#federation34) |

**Inbound from**
- [Federation 32 (463)](federation.md#federation32) — `OnSuccess`

- **id**: `federation#Federation33`
- **html**: [`federation.html#Federation33`](../html/federation.html#Federation33)

---

<a id="Federation34"></a>
<a id="federation34"></a>
### [mission] mïsn/crön **465** — Federation 34 (465): Chat With Federation President

← prev (doc): [Federation 33 (464)](federation.md#federation33) | next (doc): [Federation 35 (466)](federation.md#federation35) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | Diva (147) in Lalande 21185 (149) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) and allies |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b79) & !b80` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b80 b90` | [Federation 35 (466)](federation.md#federation35) |

**Inbound from**
- [Federation 33 (464)](federation.md#federation33) — `OnSuccess`
- [Gli-tech 7 (597)](sidemissions.md#gli-tech7) — `Notes`

- **id**: `federation#Federation34`
- **html**: [`federation.html#Federation34`](../html/federation.html#Federation34)

---

<a id="Federation35"></a>
<a id="federation35"></a>
### [mission] mïsn/crön **466** — Federation 35 (466): Polaris Diplomatic Mission

← prev (doc): [Federation 34 (465)](federation.md#federation34) | next (doc): [Federation 36 (467)](federation.md#federation36) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) and allies |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |
| Notes | Accepting this mission grants a Fed Cloaking Device. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b80) & !b81` | — |
| `OnAccept` | `G211 K150` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b81` | [Federation 36 (467)](federation.md#federation36) |

**Inbound from**
- [Federation 34 (465)](federation.md#federation34) — `OnSuccess`

- **id**: `federation#Federation35`
- **html**: [`federation.html#Federation35`](../html/federation.html#Federation35)

---

<a id="Federation36"></a>
<a id="federation36"></a>
### [mission] mïsn/crön **467** — Federation 36 (467): Return With Polaris Proposal

← prev (doc): [Federation 35 (466)](federation.md#federation35) | next (doc): [Federation 37 (468)](federation.md#federation37) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b81) & !b82` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b82` | [Federation 37 (468)](federation.md#federation37) |

**Inbound from**
- [Federation 35 (466)](federation.md#federation35) — `OnSuccess`

- **id**: `federation#Federation36`
- **html**: [`federation.html#Federation36`](../html/federation.html#Federation36)

---

<a id="Federation37"></a>
<a id="federation37"></a>
### [mission] mïsn/crön **468** — Federation 37 (468): Scout Polaris Space

← prev (doc): [Federation 36 (467)](federation.md#federation36) | next (doc): [Federation 38 (469)](federation.md#federation38) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Nil'a Ca (256) in Ne'helipar (238) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b82) & !b83` | — |
| `OnAccept` | `L128 K129` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b83` | [Federation 38 (469)](federation.md#federation38) |

**Inbound from**
- [Federation 36 (467)](federation.md#federation36) — `OnSuccess`

- **id**: `federation#Federation37`
- **html**: [`federation.html#Federation37`](../html/federation.html#Federation37)

---

<a id="Federation38"></a>
<a id="federation38"></a>
### [mission] mïsn/crön **469** — Federation 38 (469): Scout Polaris Space

← prev (doc): [Federation 37 (468)](federation.md#federation37) | next (doc): [mïsn 221](federation.md#resid-221-generic_misn_delay_cron-pos88310) →

| Field | Value |
|---|---|
| Available from | Nil'a Ca (256) in Ne'helipar (238) |
| Travel to | Nil'ar Kemorya (232) in Nil'kemorya (218) |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b83) & !b84` | — |
| `OnAccept` | `Q25046` | — |
| `OnSuccess` | `b84 b6666` | [Federation 39 (470)](federation.md#federation39) |

**Inbound from**
- [Federation 37 (468)](federation.md#federation37) — `OnSuccess`

- **id**: `federation#Federation38`
- **html**: [`federation.html#Federation38`](../html/federation.html#Federation38)

---

<a id="resid-221-Generic_misn_delay_cron-pos88310"></a>
<a id="resid-221-generic_misn_delay_cron-pos88310"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Federation 38 (469)](federation.md#federation38) | next (doc): [Federation 39 (470)](federation.md#federation39) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `federation#resid-221-Generic_misn_delay_cron@pos88310`

---

<a id="Federation39"></a>
<a id="federation39"></a>
### [mission] mïsn/crön **470** — Federation 39 (470): Fetch Polaris Leader

← prev (doc): [mïsn 221](federation.md#resid-221-generic_misn_delay_cron-pos88310) | next (doc): [Federation 40 (471)](federation.md#federation40) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) Spöb |
| Travel to | Kel'ar Iy (254) in Kel'ariy (237) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | -50 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b84) & !(b85 \| b6666)` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b85 b340 b8902` | [Federation 40 (471)](federation.md#federation40) |

**Inbound from**
- [Federation 38 (469)](federation.md#federation38) — `OnSuccess`

- **id**: `federation#Federation39`
- **html**: [`federation.html#Federation39`](../html/federation.html#Federation39)

---

<a id="Federation40"></a>
<a id="federation40"></a>
### [mission] mïsn/crön **471** — Federation 40 (471): Meet Auroran Forces

← prev (doc): [Federation 39 (470)](federation.md#federation39) | next (doc): [Federation 41 (472)](federation.md#federation41) →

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
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b85) & !b86` | — |
| `OnSuccess` | `b86` | [Federation 41 (472)](federation.md#federation41) |

**Inbound from**
- [Federation 39 (470)](federation.md#federation39) — `OnSuccess`

- **id**: `federation#Federation40`
- **html**: [`federation.html#Federation40`](../html/federation.html#Federation40)

---

<a id="Federation41"></a>
<a id="federation41"></a>
### [mission] mïsn/crön **472** — Federation 41 (472): Lead Auroran Forces

← prev (doc): [Federation 40 (471)](federation.md#federation40) | next (doc): [mïsn 786](federation.md#federationlink786) →

| Field | Value |
|---|---|
| Available from | Cunjo (297) in Sender (269) |
| Travel to | Nil'ar Kemorya (232) in Nil'kemorya (218) |
| Return to | Nil'a Ca (256) in Ne'helipar (238) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | -20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b86) & !b87` | — |
| `OnSuccess` | `b87 S786` | [Federation 42 (473)](federation.md#federation42) |

**Inbound from**
- [Federation 40 (471)](federation.md#federation40) — `OnSuccess`

- **id**: `federation#Federation41`
- **html**: [`federation.html#Federation41`](../html/federation.html#Federation41)

---

<a id="FederationLink786"></a>
<a id="federationlink786"></a>
### [link_mission] mïsn/crön **786** — Federation Link (786): Report Back to Krane

← prev (doc): [Federation 41 (472)](federation.md#federation41) | next (doc): [Federation 42 (473)](federation.md#federation42) →

| Field | Value |
|---|---|
| Return to | New England (138) in Wolf 359 (162) |

- **id**: `federation#FederationLink786`
- **html**: [`federation.html#FederationLink786`](../html/federation.html#FederationLink786)

---

<a id="Federation42"></a>
<a id="federation42"></a>
### [mission] mïsn/crön **473** — Federation 42 (473): Destroy Polaris Raven

← prev (doc): [mïsn 786](federation.md#federationlink786) | next (doc): [Federation 46 (613)](federation.md#federation46) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Tichel (129) |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b87) & !(b88 \| b1000)` | — |
| `OnAccept` | `S795` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b88 b333 A795 b8904` | [Federation 43 (474)](federation.md#federation43) |
| `OnAbort` | `A795` | — |

**Inbound from**
- [Federation 41 (472)](federation.md#federation41) — `OnSuccess`

- **id**: `federation#Federation42`
- **html**: [`federation.html#Federation42`](../html/federation.html#Federation42)

---

<a id="Federation46"></a>
<a id="federation46"></a>
### [mission] mïsn/crön **613** — Federation 46 (613): Destroy Polaris Cruiser

← prev (doc): [Federation 42 (473)](federation.md#federation42) | next (doc): [Federation 43 (474)](federation.md#federation43) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Tichel (129) |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 800 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b87 & b1000) & !b88` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b88` | [Federation 43 (474)](federation.md#federation43) |

- **id**: `federation#Federation46`
- **html**: [`federation.html#Federation46`](../html/federation.html#Federation46)

---

<a id="Federation43"></a>
<a id="federation43"></a>
### [mission] mïsn/crön **474** — Federation 43 (474): Take Krane to Earth

← prev (doc): [Federation 46 (613)](federation.md#federation46) | next (doc): [Federation Forced](federation.md#federationforced) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 250,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 20 |
| Notes | Final Federation mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b88) & !b89` | — |
| `OnRefuse` | `G348` | — |
| `OnSuccess` | `b89 b9995 b9500 M472 L129 K149 Q25048` | — |

**Inbound from**
- [Federation 42 (473)](federation.md#federation42) — `OnSuccess`
- [Federation 46 (613)](federation.md#federation46) — `OnSuccess`

- **id**: `federation#Federation43`
- **html**: [`federation.html#Federation43`](../html/federation.html#Federation43)

---

<a id="FederationForced"></a>
<a id="federationforced"></a>
### [other] Federation Forced

← prev (doc): [Federation 43 (474)](federation.md#federation43) | next (doc): [mïsn 575](federation.md#federation18forced) →

- **id**: `federation#FederationForced`
- **html**: [`federation.html#FederationForced`](../html/federation.html#FederationForced)

---

<a id="Federation18Forced"></a>
<a id="federation18forced"></a>
### [node] mïsn/crön **575** — Federation 18 - forced (575): Rescue Rebel

← prev (doc): [Federation Forced](federation.md#federationforced) | next (doc): [mïsn 576](federation.md#federation19forced) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation (128) Spöb |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Federation (128) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3000 & !b123` | — |
| `OnSuccess` | `b123` | [mïsn 590](federation.md#federation20forced) |

**Inbound from**
- [mïsn 576](federation.md#federation19forced) — `OnSuccess`

- **id**: `federation#Federation18Forced`
- **html**: [`federation.html#Federation18Forced`](../html/federation.html#Federation18Forced)

---

<a id="Federation19Forced"></a>
<a id="federation19forced"></a>
### [node] mïsn/crön **576** — Federation 19 - forced (576): Insert Bureau Agent

← prev (doc): [mïsn 575](federation.md#federation18forced) | next (doc): [mïsn 590](federation.md#federation20forced) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3000 & b123` | — |
| `OnSuccess` | `!b123` | [mïsn 575](federation.md#federation18forced) |

- **id**: `federation#Federation19Forced`
- **html**: [`federation.html#Federation19Forced`](../html/federation.html#Federation19Forced)

---

<a id="Federation20Forced"></a>
<a id="federation20forced"></a>
### [node] mïsn/crön **590** — Federation 20 - forced (590): Rebel Insertion

← prev (doc): [mïsn 576](federation.md#federation19forced) | next (doc): [mïsn 592](federation.md#federation22forced) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3000 & !(b3001 \| b3002)` | — |
| `OnSuccess` | `R(` | — |

**Inbound from**
- [mïsn 575](federation.md#federation18forced) — `OnSuccess`

- **id**: `federation#Federation20Forced`
- **html**: [`federation.html#Federation20Forced`](../html/federation.html#Federation20Forced)

---

<a id="Federation22Forced"></a>
<a id="federation22forced"></a>
### [node] mïsn/crön **592** — Federation 22 - forced (592): Pass on Message

← prev (doc): [mïsn 590](federation.md#federation20forced) | next (doc): [mïsn 591](federation.md#federation21forced) →

| Field | Value |
|---|---|
| Available from | Random Spöb in Sÿst adjacent to Kania (128) |
| Travel to | N/A |
| Return to | Spacedock I (184) in Gateway (159) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 20% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3001 & !(b3003 \| b3025)` | — |
| `OnRefuse` | `b3007 b3025 b148` | — |
| `OnSuccess` | `b3003` | [mïsn 593](federation.md#federation23forced) |
| `OnFailure` | `b3007 b3025 b148` | — |
| `OnAbort` | `b3007 b3025 b148` | — |

- **id**: `federation#Federation22Forced`
- **html**: [`federation.html#Federation22Forced`](../html/federation.html#Federation22Forced)

---

<a id="Federation21Forced"></a>
<a id="federation21forced"></a>
### [node] mïsn/crön **591** — Federation 21 - forced (591): Regain your life

← prev (doc): [mïsn 592](federation.md#federation22forced) | next (doc): [mïsn 593](federation.md#federation23forced) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Rebel I (419) in Evlei (468) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |
| Notes | Successful completion of this mission leads to the Rebel storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3002 & !b509` | — |
| `OnSuccess` | `b509 b128 b126 b127 b129` | [Rebel Link From Federation](rebellion.md#rebel5linkfromfederation) |

**References**
- via Notes: [rebellion](rebellion.md)

**Inbound from**
- [mïsn 593](federation.md#federation23forced) — `OnSuccess`

- **id**: `federation#Federation21Forced`
- **html**: [`federation.html#Federation21Forced`](../html/federation.html#Federation21Forced)

---

<a id="Federation23Forced"></a>
<a id="federation23forced"></a>
### [node] mïsn/crön **593** — Federation 23 - forced (593): Pass on Message

← prev (doc): [mïsn 591](federation.md#federation21forced) | next (doc): [Federation Forced End](federation.md#federationforced3005end) →

| Field | Value |
|---|---|
| Available from | Random Spöb in Sÿst adjacent to Kania (128) |
| Travel to | N/A |
| Return to | Spacedock I (184) in Gateway (159) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 10% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3003 & !((b3004 \| b3005) \| b3025)` | — |
| `OnRefuse` | `b3007 b3025 b148` | — |
| `OnSuccess` | `R(b3004 b3005)` | [mïsn 591](federation.md#federation21forced) |
| `OnFailure` | `b3007 b3025 b148` | — |
| `OnAbort` | `b3007 b3025 b148` | — |

**Inbound from**
- [mïsn 592](federation.md#federation22forced) — `OnSuccess`

- **id**: `federation#Federation23Forced`
- **html**: [`federation.html#Federation23Forced`](../html/federation.html#Federation23Forced)

---

<a id="FederationForced3005End"></a>
<a id="federationforced3005end"></a>
### [other] Federation Forced End

← prev (doc): [mïsn 593](federation.md#federation23forced) | next (doc): [mïsn 594](federation.md#federation24forced) →

- **id**: `federation#FederationForced3005End`
- **html**: [`federation.html#FederationForced3005End`](../html/federation.html#FederationForced3005End)

---

<a id="Federation24Forced"></a>
<a id="federation24forced"></a>
### [node] mïsn/crön **594** — Federation 24 - forced (594): Steal Wraith Technology

← prev (doc): [Federation Forced End](federation.md#federationforced3005end) | next (doc): [mïsn 595](federation.md#federation25forced) →

| Field | Value |
|---|---|
| Available from | Random Spöb in Sÿst adjacent to Kania (128) |
| Travel to | N/A |
| Return to | Nil'a Mjolnir (220) in Mjolnir (206) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 10% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3004 & !(b3006 \| b3007)` | — |
| `OnRefuse` | `b3007 b148` | — |
| `OnSuccess` | `b3006` | [mïsn 595](federation.md#federation25forced) |
| `OnFailure` | `b3015` | — |
| `OnAbort` | `b3007 b148` | — |

- **id**: `federation#Federation24Forced`
- **html**: [`federation.html#Federation24Forced`](../html/federation.html#Federation24Forced)

---

<a id="Federation25Forced"></a>
<a id="federation25forced"></a>
### [node] mïsn/crön **595** — Federation 25 - forced (595): Steal Wraith Technology

← prev (doc): [mïsn 594](federation.md#federation24forced) | next (doc): [mïsn 596](federation.md#federation26forced) →

| Field | Value |
|---|---|
| Available from | Nil'a Mjolnir (220) in Mjolnir (206) |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Outfitter |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Bureau (153) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3006 & !(b3007 \| b3015)` | — |
| `OnRefuse` | `b3007 b148` | — |
| `OnSuccess` | `b3007 b148` | [mïsn 596](federation.md#federation26forced) |
| `OnFailure` | `b3007 b3009 b148` | — |
| `OnAbort` | `b3007 b148` | — |

**Inbound from**
- [mïsn 594](federation.md#federation24forced) — `OnSuccess`

- **id**: `federation#Federation25Forced`
- **html**: [`federation.html#Federation25Forced`](../html/federation.html#Federation25Forced)

---

<a id="Federation26Forced"></a>
<a id="federation26forced"></a>
### [node] mïsn/crön **596** — Federation 26 - forced (596): A Parting Gift

← prev (doc): [mïsn 595](federation.md#federation25forced)

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | N/A |
| Ship Location | Player Location |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 35% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Final Federation Forced mission. ="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/ |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3007` | — |
| `OnAccept` | `b3009 b3015` | — |
| `OnShipDone` | `G348` | — |

**Inbound from**
- [mïsn 595](federation.md#federation25forced) — `OnSuccess`

- **id**: `federation#Federation26Forced`
- **html**: [`federation.html#Federation26Forced`](../html/federation.html#Federation26Forced)

---
