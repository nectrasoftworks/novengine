# Pirate Walkthrough

**Kind**: major  
**Source HTML**: [`html/pirate.html`](../html/pirate.html)  
**Nodes**: 45  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `693` [Pirate 1 (693): Pick Up Cargo From Sol](#pirate1) → [Pirate 2 (840)](pirate.md#pirate2)
2. [mission] `694` [Pirate 2 (694): Take Cargo to Misfire](#pirate2) → [Pirate 3 (695)](pirate.md#pirate3)
3. [link_mission] `879` [Pirate Link (879): silent money misn](#piratelink879)
4. [link_mission] `817` [Pirate Link (817): Meet with Your Uncle Olaf](#piratelinkfromwildgeese)
5. [mission] `810` [Pirate 1 (810): Pick Up Cargo From Sol](#pirate1) → [Pirate 2 (840)](pirate.md#pirate2)
6. [mission] `840` [Pirate 2 (840): Take Cargo to Misfire](#pirate2) → [Pirate 3 (695)](pirate.md#pirate3)
7. [mission] `695` [Pirate 3 (695): Take Cargo to SD3](#pirate3) → [Pirate 4 (841)](pirate.md#pirate4)
8. [mission] `696` [Pirate 4 (696): Speak to Dace](#pirate4) → [Pirate 5 (697)](pirate.md#pirate5)
9. [mission] `841` [Pirate 4 (841): Speak to Dace](#pirate4) → [Pirate 5 (697)](pirate.md#pirate5)
10. [mission] `697` [Pirate 5 (697): Meet With Rebels](#pirate5) → [Pirate 5A (698)](pirate.md#pirate5a)
11. [link_mission] `783` [Pirate Link (783): Meet With Merrol DockMaster](#piratelink783)
12. [mission] `698` [Pirate 5A (698): Rebel Food Drop](#pirate5a) → [Pirate 5B (700)](pirate.md#pirate5b)
13. [node] `699` [Pirate 5Ai (699): Regular Food Run](#pirate5ai)
14. [link_mission] `819` [Pirate Link (819): Drop By Merrol Bar](#piratelink819)
15. [mission] `700` [Pirate 5B (700): Rebel Equipment Drop](#pirate5b) → [Pirate 5C (702)](pirate.md#pirate5c)
16. [node] `701` [Pirate 5Bi (701): Regular Equipment Run](#pirate5bi)
17. [link_mission] `819` [Pirate Link (819): Drop By Merrol Bar](#piratelink819)
18. [mission] `702` [Pirate 5C (702): Rescue Agent](#pirate5c) → [Pirate 5D (704)](pirate.md#pirate5d)
19. [node] `703` [Pirate 5Ci (703): Rescue Rebel](#pirate5ci)
20. [link_mission] `819` [Pirate Link (819): Drop By Merrol Bar](#piratelink819)
21. [mission] `704` [Pirate 5D (704): Rebel Insertion](#pirate5d) → [Pirate 6 (706)](pirate.md#pirate6)
22. [node] `705` [Pirate 5Di (705): Rebel Insertion](#pirate5di)
23. [mission] `706` [Pirate 6 (706): Pick Up Blind Charlie](#pirate6) → [Pirate 7 (707)](pirate.md#pirate7)
24. [mission] `707` [Pirate 7 (707): Pick Up Sven Fjordnham](#pirate7) → [Pirate 8 (708)](pirate.md#pirate8)
25. [link_mission] `805` [Pirate Link (805): Return to Viking with Sven](#piratelink805)
26. [mission] `708` [Pirate 8 (708): Pick Up Ferret and Dizzy](#pirate8) → [Pirate 9 (709)](pirate.md#pirate9)
27. [link_mission] `806` [Pirate Link (806): Return to Viking with Ferret and Dizzy](#piratelink806)
28. [mission] `709` [Pirate 9 (709): Investigate Incidents](#pirate9) → [Pirate 10 (710)](pirate.md#pirate10)
29. [link_mission] `807` [Pirate Link (807): Set Up Trap](#piratelink807)
30. [mission] `710` [Pirate 10 (710): Set and Launch Trap](#pirate10) → [Pirate 11 (712)](pirate.md#pirate11)
31. [cron] `375` [Pirate Storyline Penultimate missionbit change cron (375)](#resid-375-pirate_storyline_penultimate_m)
32. [mission] `712` [Pirate 11 (712): Destroy McGowan](#pirate11)
33. [mission] `300` [Pirate Offshoot 1 (300): Rescue Tomak](#pirateos1) → [Pirate Offshoot 1a (720)](pirate.md#pirateos1a)
34. [mission] `720` [Pirate Offshoot 1a (720): Rescue Tomak](#pirateos1a) → [Pirate Offshoot 1b (719)](pirate.md#pirateos1b)
35. [mission] `719` [Pirate Offshoot 1b (719): Rescue Tomak](#pirateos1b)
36. [mission] `721` [Pirate Offshoot 2 (721): Pick Up Cargo](#pirateos2) → [Pirate Offshoot 2a (722)](pirate.md#pirateos2a)
37. [mission] `722` [Pirate Offshoot 2a (722): Pick Up Cargo](#pirateos2a) → [Pirate Offshoot 3 (723)](pirate.md#pirateos3)
38. [mission] `723` [Pirate Offshoot 3 (723): Pick Up Engine Upgrades](#pirateos3) → [Pirate Offshoot 3b (724)](pirate.md#pirateos3b)
39. [mission] `724` [Pirate Offshoot 3b (724): Beat on 'Daring' Dan McGraw](#pirateos3b)
40. [mission] `725` [Pirate Offshoot 3c (725): Return With Upgrades](#pirateos3c) → [Pirate Offshoot 3d (727)](pirate.md#pirateos3d)
41. [mission] `727` [Pirate Offshoot 3d (727): McGraw Family Revenge](#pirateos3d)
42. [node] `726` [Pirate Offshoot 3bi (726): Beat On Skinny](#pirateos3bi) → [Pirate Offshoot 4 (728)](pirate.md#pirateos4)
43. [mission] `728` [Pirate Offshoot 4 (728): Pick Up Alloy from Lodestone](#pirateos4) → [Pirate Offshoot 4a (729)](pirate.md#pirateos4a)
44. [mission] `729` [Pirate Offshoot 4a (729): Locate Ryan's Last Chance](#pirateos4a) → [Pirate Offshoot 4b (730)](pirate.md#pirateos4b)
45. [mission] `730` [Pirate Offshoot 4b (730): Rescue Dr Ralph's Family](#pirateos4b)

## Nodes

<a id="Pirate1"></a>
<a id="pirate1"></a>
### [mission] mïsn/crön **693** — Pirate 1 (693): Pick Up Cargo From Sol

next (doc): [Pirate 2 (694)](pirate.md#pirate2) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!(b600 \| b511) & !b6666` | — |
| `OnAccept` | `b511` | — |
| `OnSuccess` | `b600 b518` | [Pirate 2 (840)](pirate.md#pirate2) |
| `OnFailure` | `b600 !b511 b515` | — |
| `OnAbort` | `!b511` | — |

- **id**: `pirate#Pirate1@pos3552`
- **html**: [`pirate.html#Pirate1`](../html/pirate.html#Pirate1)

---

<a id="Pirate2"></a>
<a id="pirate2"></a>
### [mission] mïsn/crön **694** — Pirate 2 (694): Take Cargo to Misfire

← prev (doc): [Pirate 1 (693)](pirate.md#pirate1) | next (doc): [mïsn 879](pirate.md#piratelink879) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Misfire (211) in Trishka (189) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b600 & b511) & !(b601 \| b800)` | — |
| `OnAccept` | `S879` | — |
| `OnRefuse` | `!b511` | — |
| `OnSuccess` | `b601` | [Pirate 3 (695)](pirate.md#pirate3) |
| `OnFailure` | `!b511 A879` | — |
| `OnAbort` | `!b511 A879` | — |

- **id**: `pirate#Pirate2@pos5407`
- **html**: [`pirate.html#Pirate2`](../html/pirate.html#Pirate2)

---

<a id="PirateLink879"></a>
<a id="piratelink879"></a>
### [link_mission] mïsn/crön **879** — Pirate Link (879): silent money misn

← prev (doc): [Pirate 2 (694)](pirate.md#pirate2) | next (doc): [mïsn 817](pirate.md#piratelinkfromwildgeese) →

| Field | Value |
|---|---|
| Return to | Misfire (211) in Trishka (189) |
| Pay Type | Credits |
| Pay Value | 30,000 |

- **id**: `pirate#PirateLink879`
- **html**: [`pirate.html#PirateLink879`](../html/pirate.html#PirateLink879)

---

<a id="PirateLinkFromWildGeese"></a>
<a id="piratelinkfromwildgeese"></a>
### [link_mission] mïsn/crön **817** — Pirate Link (817): Meet with Your Uncle Olaf

← prev (doc): [mïsn 879](pirate.md#piratelink879) | next (doc): [Pirate 1 (810)](pirate.md#pirate1) →

| Field | Value |
|---|---|
| Return to | Viking (157) in Tichel (129) |
| Notes | From Wild Geese storyline. |

**References**
- via Notes: [wildgeese](wildgeese.md)

**Inbound from**
- [mïsn 640](wildgeese.md#wildgeese7ai) — `OnSuccess`
- [mïsn 648](wildgeese.md#wildgeese8bii) — `OnSuccess`

- **id**: `pirate#PirateLinkFromWildGeese`
- **html**: [`pirate.html#PirateLinkFromWildGeese`](../html/pirate.html#PirateLinkFromWildGeese)

---

<a id="Pirate1"></a>
<a id="pirate1"></a>
### [mission] mïsn/crön **810** — Pirate 1 (810): Pick Up Cargo From Sol

← prev (doc): [mïsn 817](pirate.md#piratelinkfromwildgeese) | next (doc): [Pirate 2 (840)](pirate.md#pirate2) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | From Wild Geese storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b810 & !(b600 & b515)` | — |
| `OnSuccess` | `b511 b515 b600` | [Pirate 2 (840)](pirate.md#pirate2) |
| `OnFailure` | `b600 !b511` | — |

**References**
- via Notes: [wildgeese](wildgeese.md)

- **id**: `pirate#Pirate1@pos8298`
- **html**: [`pirate.html#Pirate1`](../html/pirate.html#Pirate1)

---

<a id="Pirate2"></a>
<a id="pirate2"></a>
### [mission] mïsn/crön **840** — Pirate 2 (840): Take Cargo to Misfire

← prev (doc): [Pirate 1 (810)](pirate.md#pirate1) | next (doc): [Pirate 3 (695)](pirate.md#pirate3) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Misfire (211) in Trishka (189) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | From Wild Geese storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b600 & b511) & (!b601 & b800)` | — |
| `OnRefuse` | `!b511` | — |
| `OnSuccess` | `b601` | [Pirate 3 (695)](pirate.md#pirate3) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [wildgeese](wildgeese.md)

**Inbound from**
- [Pirate 1 (693)](pirate.md#pirate1) — `OnSuccess`
- [Pirate 1 (810)](pirate.md#pirate1) — `OnSuccess`

- **id**: `pirate#Pirate2@pos10201`
- **html**: [`pirate.html#Pirate2`](../html/pirate.html#Pirate2)

---

<a id="Pirate3"></a>
<a id="pirate3"></a>
### [mission] mïsn/crön **695** — Pirate 3 (695): Take Cargo to SD3

← prev (doc): [Pirate 2 (840)](pirate.md#pirate2) | next (doc): [Pirate 4 (696)](pirate.md#pirate4) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Spacedock III (136) in Alphara (131) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b601 & b511) & !b602` | — |
| `OnRefuse` | `!b511` | — |
| `OnSuccess` | `b602` | [Pirate 4 (841)](pirate.md#pirate4) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**Inbound from**
- [Pirate 2 (694)](pirate.md#pirate2) — `OnSuccess`
- [Pirate 2 (840)](pirate.md#pirate2) — `OnSuccess`

- **id**: `pirate#Pirate3`
- **html**: [`pirate.html#Pirate3`](../html/pirate.html#Pirate3)

---

<a id="Pirate4"></a>
<a id="pirate4"></a>
### [mission] mïsn/crön **696** — Pirate 4 (696): Speak to Dace

← prev (doc): [Pirate 3 (695)](pirate.md#pirate3) | next (doc): [Pirate 4 (841)](pirate.md#pirate4) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | N/A |
| Return to | Codec (215) in Codehaven (194) |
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
| Pay Value | 480,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b602 & b511) & !(b603 \| b800)` | — |
| `OnRefuse` | `!b511` | — |
| `OnSuccess` | `b603 k143` | [Pirate 5 (697)](pirate.md#pirate5) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511` | — |

- **id**: `pirate#Pirate4@pos14483`
- **html**: [`pirate.html#Pirate4`](../html/pirate.html#Pirate4)

---

<a id="Pirate4"></a>
<a id="pirate4"></a>
### [mission] mïsn/crön **841** — Pirate 4 (841): Speak to Dace

← prev (doc): [Pirate 4 (696)](pirate.md#pirate4) | next (doc): [Pirate 5 (697)](pirate.md#pirate5) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | N/A |
| Return to | Codec (215) in Codehaven (194) |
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
| Pay Value | 480,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | From Wild Geese storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b602 & b511) & (!b603 & b800)` | — |
| `OnRefuse` | `!b511` | — |
| `OnSuccess` | `b603 k143` | [Pirate 5 (697)](pirate.md#pirate5) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [wildgeese](wildgeese.md)

**Inbound from**
- [Pirate 3 (695)](pirate.md#pirate3) — `OnSuccess`

- **id**: `pirate#Pirate4@pos16324`
- **html**: [`pirate.html#Pirate4`](../html/pirate.html#Pirate4)

---

<a id="Pirate5"></a>
<a id="pirate5"></a>
### [mission] mïsn/crön **697** — Pirate 5 (697): Meet With Rebels

← prev (doc): [Pirate 4 (841)](pirate.md#pirate4) | next (doc): [mïsn 783](pirate.md#piratelink783) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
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
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b603 & b511) & !b604` | — |
| `OnRefuse` | `!b511` | — |
| `OnSuccess` | `b604 S783` | [Pirate 5A (698)](pirate.md#pirate5a) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**Inbound from**
- [Pirate 4 (696)](pirate.md#pirate4) — `OnSuccess`
- [Pirate 4 (841)](pirate.md#pirate4) — `OnSuccess`

- **id**: `pirate#Pirate5`
- **html**: [`pirate.html#Pirate5`](../html/pirate.html#Pirate5)

---

<a id="PirateLink783"></a>
<a id="piratelink783"></a>
### [link_mission] mïsn/crön **783** — Pirate Link (783): Meet With Merrol DockMaster

← prev (doc): [Pirate 5 (697)](pirate.md#pirate5) | next (doc): [Pirate 5A (698)](pirate.md#pirate5a) →

| Field | Value |
|---|---|
| Return to | Merrol (171) in Aldebaran (141) |
| Cargo | 1 ton |

- **id**: `pirate#PirateLink783`
- **html**: [`pirate.html#PirateLink783`](../html/pirate.html#PirateLink783)

---

<a id="Pirate5A"></a>
<a id="pirate5a"></a>
### [mission] mïsn/crön **698** — Pirate 5A (698): Rebel Food Drop

← prev (doc): [mïsn 783](pirate.md#piratelink783) | next (doc): [mïsn 699](pirate.md#pirate5ai) →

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
| Cargo | 15 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 15,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b604 & !b650` | — |
| `OnSuccess` | `b650 S819` | [Pirate 5B (700)](pirate.md#pirate5b) |

**Inbound from**
- [Pirate 5 (697)](pirate.md#pirate5) — `OnSuccess`

- **id**: `pirate#Pirate5A`
- **html**: [`pirate.html#Pirate5A`](../html/pirate.html#Pirate5A)

---

<a id="Pirate5Ai"></a>
<a id="pirate5ai"></a>
### [node] mïsn/crön **699** — Pirate 5Ai (699): Regular Food Run

← prev (doc): [Pirate 5A (698)](pirate.md#pirate5a) | next (doc): [mïsn 819](pirate.md#piratelink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Las Vegas (140) in Vega (137) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 75% |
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
| `AvailBits` | `b650` | — |

- **id**: `pirate#Pirate5Ai`
- **html**: [`pirate.html#Pirate5Ai`](../html/pirate.html#Pirate5Ai)

---

<a id="PirateLink819"></a>
<a id="piratelink819"></a>
### [link_mission] mïsn/crön **819** — Pirate Link (819): Drop By Merrol Bar

← prev (doc): [mïsn 699](pirate.md#pirate5ai) | next (doc): [Pirate 5B (700)](pirate.md#pirate5b) →

- **id**: `pirate#PirateLink819@pos24736`
- **html**: [`pirate.html#PirateLink819`](../html/pirate.html#PirateLink819)

---

<a id="Pirate5B"></a>
<a id="pirate5b"></a>
### [mission] mïsn/crön **700** — Pirate 5B (700): Rebel Equipment Drop

← prev (doc): [mïsn 819](pirate.md#piratelink819) | next (doc): [mïsn 701](pirate.md#pirate5bi) →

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
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b650 & !b651` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b651 S819` | [Pirate 5C (702)](pirate.md#pirate5c) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Pirate 5A (698)](pirate.md#pirate5a) — `OnSuccess`
- [Pirate Offshoot 1 (300)](pirate.md#pirateos1) — `Notes`

- **id**: `pirate#Pirate5B`
- **html**: [`pirate.html#Pirate5B`](../html/pirate.html#Pirate5B)

---

<a id="Pirate5Bi"></a>
<a id="pirate5bi"></a>
### [node] mïsn/crön **701** — Pirate 5Bi (701): Regular Equipment Run

← prev (doc): [Pirate 5B (700)](pirate.md#pirate5b) | next (doc): [mïsn 819](pirate.md#piratelink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Menin (149) in Lesten (167) |
| Return to | Merrol (171) in Aldebaran (141) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 15 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 1 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b651` | — |

- **id**: `pirate#Pirate5Bi`
- **html**: [`pirate.html#Pirate5Bi`](../html/pirate.html#Pirate5Bi)

---

<a id="PirateLink819"></a>
<a id="piratelink819"></a>
### [link_mission] mïsn/crön **819** — Pirate Link (819): Drop By Merrol Bar

← prev (doc): [mïsn 701](pirate.md#pirate5bi) | next (doc): [Pirate 5C (702)](pirate.md#pirate5c) →

- **id**: `pirate#PirateLink819@pos29019`
- **html**: [`pirate.html#PirateLink819`](../html/pirate.html#PirateLink819)

---

<a id="Pirate5C"></a>
<a id="pirate5c"></a>
### [mission] mïsn/crön **702** — Pirate 5C (702): Rescue Agent

← prev (doc): [mïsn 819](pirate.md#piratelink819) | next (doc): [mïsn 703](pirate.md#pirate5ci) →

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
| Comp Legal Reward | 4 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b651 & !b652` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b652 S819` | [Pirate 5D (704)](pirate.md#pirate5d) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Pirate 5B (700)](pirate.md#pirate5b) — `OnSuccess`

- **id**: `pirate#Pirate5C`
- **html**: [`pirate.html#Pirate5C`](../html/pirate.html#Pirate5C)

---

<a id="Pirate5Ci"></a>
<a id="pirate5ci"></a>
### [node] mïsn/crön **703** — Pirate 5Ci (703): Rescue Rebel

← prev (doc): [Pirate 5C (702)](pirate.md#pirate5c) | next (doc): [mïsn 819](pirate.md#piratelink819) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation (128) Spöb |
| Return to | Merrol (171) in Aldebaran (141) |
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
| Pay Value | 35,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b652` | — |

- **id**: `pirate#Pirate5Ci`
- **html**: [`pirate.html#Pirate5Ci`](../html/pirate.html#Pirate5Ci)

---

<a id="PirateLink819"></a>
<a id="piratelink819"></a>
### [link_mission] mïsn/crön **819** — Pirate Link (819): Drop By Merrol Bar

← prev (doc): [mïsn 703](pirate.md#pirate5ci) | next (doc): [Pirate 5D (704)](pirate.md#pirate5d) →

- **id**: `pirate#PirateLink819@pos33297`
- **html**: [`pirate.html#PirateLink819`](../html/pirate.html#PirateLink819)

---

<a id="Pirate5D"></a>
<a id="pirate5d"></a>
### [mission] mïsn/crön **704** — Pirate 5D (704): Rebel Insertion

← prev (doc): [mïsn 819](pirate.md#piratelink819) | next (doc): [mïsn 705](pirate.md#pirate5di) →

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
| Comp Legal Reward | 6 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b652 & !b653` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b653` | [Pirate 6 (706)](pirate.md#pirate6) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Pirate 5C (702)](pirate.md#pirate5c) — `OnSuccess`

- **id**: `pirate#Pirate5D`
- **html**: [`pirate.html#Pirate5D`](../html/pirate.html#Pirate5D)

---

<a id="Pirate5Di"></a>
<a id="pirate5di"></a>
### [node] mïsn/crön **705** — Pirate 5Di (705): Rebel Insertion

← prev (doc): [Pirate 5D (704)](pirate.md#pirate5d) | next (doc): [Pirate 6 (706)](pirate.md#pirate6) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | Random Federation (128) Spöb |
| Return to | Merrol (171) in Aldebaran (141) |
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
| Pay Value | 35,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b653` | — |

- **id**: `pirate#Pirate5Di`
- **html**: [`pirate.html#Pirate5Di`](../html/pirate.html#Pirate5Di)

---

<a id="Pirate6"></a>
<a id="pirate6"></a>
### [mission] mïsn/crön **706** — Pirate 6 (706): Pick Up Blind Charlie

← prev (doc): [mïsn 705](pirate.md#pirate5di) | next (doc): [Pirate 7 (707)](pirate.md#pirate7) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Dunroamin (209) in Journey's End (187) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b604 & (b652 & !b605)` | — |
| `OnSuccess` | `b605` | [Pirate 7 (707)](pirate.md#pirate7) |

**Inbound from**
- [Pirate 5D (704)](pirate.md#pirate5d) — `OnSuccess`

- **id**: `pirate#Pirate6`
- **html**: [`pirate.html#Pirate6`](../html/pirate.html#Pirate6)

---

<a id="Pirate7"></a>
<a id="pirate7"></a>
### [mission] mïsn/crön **707** — Pirate 7 (707): Pick Up Sven Fjordnham

← prev (doc): [Pirate 6 (706)](pirate.md#pirate6) | next (doc): [mïsn 805](pirate.md#piratelink805) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | N/A |
| Return to | Sereneity (199) in Lotus (176) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Unregistered cutoff. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b605 & (p0 & !b606)` | — |
| `OnSuccess` | `b606 S805` | [Pirate 8 (708)](pirate.md#pirate8) |

**Inbound from**
- [Pirate 6 (706)](pirate.md#pirate6) — `OnSuccess`

- **id**: `pirate#Pirate7`
- **html**: [`pirate.html#Pirate7`](../html/pirate.html#Pirate7)

---

<a id="PirateLink805"></a>
<a id="piratelink805"></a>
### [link_mission] mïsn/crön **805** — Pirate Link (805): Return to Viking with Sven

← prev (doc): [Pirate 7 (707)](pirate.md#pirate7) | next (doc): [Pirate 8 (708)](pirate.md#pirate8) →

| Field | Value |
|---|---|
| Return to | Viking (157) in Tichel (129) |

- **id**: `pirate#PirateLink805`
- **html**: [`pirate.html#PirateLink805`](../html/pirate.html#PirateLink805)

---

<a id="Pirate8"></a>
<a id="pirate8"></a>
### [mission] mïsn/crön **708** — Pirate 8 (708): Pick Up Ferret and Dizzy

← prev (doc): [mïsn 805](pirate.md#piratelink805) | next (doc): [mïsn 806](pirate.md#piratelink806) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | N/A |
| Return to | Boral I (167) in Arcturus (138) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b606) & !b607` | — |
| `OnSuccess` | `b607 S806` | [Pirate 9 (709)](pirate.md#pirate9) |

**Inbound from**
- [Pirate 7 (707)](pirate.md#pirate7) — `OnSuccess`

- **id**: `pirate#Pirate8`
- **html**: [`pirate.html#Pirate8`](../html/pirate.html#Pirate8)

---

<a id="PirateLink806"></a>
<a id="piratelink806"></a>
### [link_mission] mïsn/crön **806** — Pirate Link (806): Return to Viking with Ferret and Dizzy

← prev (doc): [Pirate 8 (708)](pirate.md#pirate8) | next (doc): [Pirate 9 (709)](pirate.md#pirate9) →

| Field | Value |
|---|---|
| Return to | Viking (157) in Tichel (129) |

- **id**: `pirate#PirateLink806`
- **html**: [`pirate.html#PirateLink806`](../html/pirate.html#PirateLink806)

---

<a id="Pirate9"></a>
<a id="pirate9"></a>
### [mission] mïsn/crön **709** — Pirate 9 (709): Investigate Incidents

← prev (doc): [mïsn 806](pirate.md#piratelink806) | next (doc): [mïsn 807](pirate.md#piratelink807) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Outcast (193) in Aral (168) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Travel sÿst |
| Ship Goal | Observe |
| Location | Shipyard |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Accepting this mission grants the Unrelenting. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b607) & !b608` | — |
| `OnAccept` | `H374 T25043` | — |
| `OnSuccess` | `b608 S807` | [Pirate 10 (710)](pirate.md#pirate10) |

**Inbound from**
- [Pirate 8 (708)](pirate.md#pirate8) — `OnSuccess`

- **id**: `pirate#Pirate9`
- **html**: [`pirate.html#Pirate9`](../html/pirate.html#Pirate9)

---

<a id="PirateLink807"></a>
<a id="piratelink807"></a>
### [link_mission] mïsn/crön **807** — Pirate Link (807): Set Up Trap

← prev (doc): [Pirate 9 (709)](pirate.md#pirate9) | next (doc): [Pirate 10 (710)](pirate.md#pirate10) →

| Field | Value |
|---|---|
| Return to | Outcast (193) in Aral (168) |

- **id**: `pirate#PirateLink807`
- **html**: [`pirate.html#PirateLink807`](../html/pirate.html#PirateLink807)

---

<a id="Pirate10"></a>
<a id="pirate10"></a>
### [mission] mïsn/crön **710** — Pirate 10 (710): Set and Launch Trap

← prev (doc): [mïsn 807](pirate.md#piratelink807) | next (doc): [mïsn 375](pirate.md#resid-375-pirate_storyline_penultimate_m) →

| Field | Value |
|---|---|
| Available from | Outcast (193) in Aral (168) |
| Travel to | Rebel II (421) in Koria (483) |
| Return to | Rebel I (419) in Evlei (468) |
| Ship Location | Initial sÿst |
| Ship Goal | Board |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b608) & !b609` | — |
| `OnAccept` | `S827 S808` | — |
| `OnSuccess` | `b609 b6666 S895` | [Pirate 11 (712)](pirate.md#pirate11) |
| `OnAbort` | `A827 A808` | — |
| `OnShipDone` | `S711 b8910` | — |

**Inbound from**
- [Pirate 9 (709)](pirate.md#pirate9) — `OnSuccess`

- **id**: `pirate#Pirate10`
- **html**: [`pirate.html#Pirate10`](../html/pirate.html#Pirate10)

---

<a id="resid-375-Pirate_Storyline_Penultimate_m"></a>
<a id="resid-375-pirate_storyline_penultimate_m"></a>
### [cron] mïsn/crön **375** — Pirate Storyline Penultimate missionbit change cron (375)

← prev (doc): [Pirate 10 (710)](pirate.md#pirate10) | next (doc): [Pirate 11 (712)](pirate.md#pirate11) →

- **id**: `pirate#resid-375-Pirate_Storyline_Penultimate_m`

---

<a id="Pirate11"></a>
<a id="pirate11"></a>
### [mission] mïsn/crön **712** — Pirate 11 (712): Destroy McGowan

← prev (doc): [mïsn 375](pirate.md#resid-375-pirate_storyline_penultimate_m) | next (doc): [Pirate Offshoot 1 (300)](pirate.md#pirateos1) →

| Field | Value |
|---|---|
| Available from | Rebel I (419) in Evlei (468) |
| Travel to | N/A |
| Return to | Harbor (422) in Scheall (491) |
| Ship Location | Return sÿst |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Final Pirate Mission |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b610) & !(b611 \| b6666)` | — |
| `OnAccept` | `S713 A895` | — |
| `OnSuccess` | `b611 b9995 b9500 M472 Q25048` | — |
| `OnAbort` | `A713 A895` | — |
| `OnShipDone` | `S711` | — |

**Inbound from**
- [Pirate 10 (710)](pirate.md#pirate10) — `OnSuccess`

- **id**: `pirate#Pirate11`
- **html**: [`pirate.html#Pirate11`](../html/pirate.html#Pirate11)

---

<a id="PirateOS1"></a>
<a id="pirateos1"></a>
### [mission] mïsn/crön **300** — Pirate Offshoot 1 (300): Rescue Tomak

← prev (doc): [Pirate 11 (712)](pirate.md#pirate11) | next (doc): [Pirate Offshoot 1a (720)](pirate.md#pirateos1a) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rauther (191) in Rautherion (166) |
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
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | This is the initial mission of a side thread and may be started anytime after the successful completion of Pirate 5B. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b651 & !b425` | — |
| `OnAccept` | `b425 b426` | — |
| `OnRefuse` | `b425` | — |
| `OnSuccess` | `*(empty)*` | [Pirate Offshoot 1a (720)](pirate.md#pirateos1a) |
| `OnAbort` | `!b425 !b426` | — |

**References**
- via Notes: [Pirate 5B](pirate.md#pirate5b)

- **id**: `pirate#PirateOS1`
- **html**: [`pirate.html#PirateOS1`](../html/pirate.html#PirateOS1)

---

<a id="PirateOS1a"></a>
<a id="pirateos1a"></a>
### [mission] mïsn/crön **720** — Pirate Offshoot 1a (720): Rescue Tomak

← prev (doc): [Pirate Offshoot 1 (300)](pirate.md#pirateos1) | next (doc): [Pirate Offshoot 1b (719)](pirate.md#pirateos1b) →

| Field | Value |
|---|---|
| Available from | Rauther (191) in Rautherion (166) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 12 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Association of Free Traders (176) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b426 & !b427` | — |
| `OnAccept` | `b427 b428` | — |
| `OnRefuse` | `b427` | — |
| `OnSuccess` | `b429` | [Pirate Offshoot 1b (719)](pirate.md#pirateos1b) |
| `OnFailure` | `b427` | — |
| `OnAbort` | `b427 !b428` | — |

**Inbound from**
- [Pirate Offshoot 1 (300)](pirate.md#pirateos1) — `OnSuccess`

- **id**: `pirate#PirateOS1a`
- **html**: [`pirate.html#PirateOS1a`](../html/pirate.html#PirateOS1a)

---

<a id="PirateOS1b"></a>
<a id="pirateos1b"></a>
### [mission] mïsn/crön **719** — Pirate Offshoot 1b (719): Rescue Tomak

← prev (doc): [Pirate Offshoot 1a (720)](pirate.md#pirateos1a) | next (doc): [Pirate Offshoot 2 (721)](pirate.md#pirateos2) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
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
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Accepting this mission grants an Ion Dissipator. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b428` | — |
| `OnAccept` | `!b428 g262 A719` | — |

**Inbound from**
- [Pirate Offshoot 1a (720)](pirate.md#pirateos1a) — `OnSuccess`

- **id**: `pirate#PirateOS1b`
- **html**: [`pirate.html#PirateOS1b`](../html/pirate.html#PirateOS1b)

---

<a id="PirateOS2"></a>
<a id="pirateos2"></a>
### [mission] mïsn/crön **721** — Pirate Offshoot 2 (721): Pick Up Cargo

← prev (doc): [Pirate Offshoot 1b (719)](pirate.md#pirateos1b) | next (doc): [Pirate Offshoot 2a (722)](pirate.md#pirateos2a) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rauther (191) in Rautherion (166) |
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
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b429 & !(b430 \| b431)` | — |
| `OnAccept` | `S896` | — |
| `OnRefuse` | `b430` | — |
| `OnSuccess` | `b431` | [Pirate Offshoot 2a (722)](pirate.md#pirateos2a) |
| `OnFailure` | `b430` | — |
| `OnAbort` | `b430` | — |

- **id**: `pirate#PirateOS2`
- **html**: [`pirate.html#PirateOS2`](../html/pirate.html#PirateOS2)

---

<a id="PirateOS2a"></a>
<a id="pirateos2a"></a>
### [mission] mïsn/crön **722** — Pirate Offshoot 2a (722): Pick Up Cargo

← prev (doc): [Pirate Offshoot 2 (721)](pirate.md#pirateos2) | next (doc): [Pirate Offshoot 3 (723)](pirate.md#pirateos3) →

| Field | Value |
|---|---|
| Available from | Rauther (191) in Rautherion (166) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 12 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Association of Free Traders (176) |
| Comp Legal Reward | 2 |
| Notes | Accepting this mission grants 2 Polaron Cannons. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b431 & !(b430 \| b432)` | — |
| `OnAccept` | `g147 g147` | — |
| `OnRefuse` | `b430` | — |
| `OnSuccess` | `b432` | [Pirate Offshoot 3 (723)](pirate.md#pirateos3) |
| `OnFailure` | `b430` | — |
| `OnAbort` | `b430` | — |

**Inbound from**
- [Pirate Offshoot 2 (721)](pirate.md#pirateos2) — `OnSuccess`

- **id**: `pirate#PirateOS2a`
- **html**: [`pirate.html#PirateOS2a`](../html/pirate.html#PirateOS2a)

---

<a id="PirateOS3"></a>
<a id="pirateos3"></a>
### [mission] mïsn/crön **723** — Pirate Offshoot 3 (723): Pick Up Engine Upgrades

← prev (doc): [Pirate Offshoot 2a (722)](pirate.md#pirateos2a) | next (doc): [Pirate Offshoot 3b (724)](pirate.md#pirateos3b) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | N/A |
| Return to | Altia (163) in Altair (135) |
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
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b432 & !(b430 \| b433)` | — |
| `OnRefuse` | `b430` | — |
| `OnSuccess` | `b433` | [Pirate Offshoot 3b (724)](pirate.md#pirateos3b) |
| `OnFailure` | `b430` | — |
| `OnAbort` | `b430` | — |

**Inbound from**
- [Pirate Offshoot 2a (722)](pirate.md#pirateos2a) — `OnSuccess`

- **id**: `pirate#PirateOS3`
- **html**: [`pirate.html#PirateOS3`](../html/pirate.html#PirateOS3)

---

<a id="PirateOS3b"></a>
<a id="pirateos3b"></a>
### [mission] mïsn/crön **724** — Pirate Offshoot 3b (724): Beat on 'Daring' Dan McGraw

← prev (doc): [Pirate Offshoot 3 (723)](pirate.md#pirateos3) | next (doc): [Pirate Offshoot 3c (725)](pirate.md#pirateos3c) →

| Field | Value |
|---|---|
| Available from | Altia (163) in Altair (135) |
| Travel to | N/A |
| Return to | N/A |
| Ship Location | Lalande 21185 (149) |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b433 & !b435) & !(b430 \| b434)` | — |
| `OnRefuse` | `b435` | [mïsn 726](pirate.md#pirateos3bi) |
| `OnFailure` | `b430` | — |
| `OnAbort` | `b430` | — |
| `OnShipDone` | `b434` | [Pirate Offshoot 3c (725)](pirate.md#pirateos3c) |

**Inbound from**
- [Pirate Offshoot 3 (723)](pirate.md#pirateos3) — `OnSuccess`

- **id**: `pirate#PirateOS3b`
- **html**: [`pirate.html#PirateOS3b`](../html/pirate.html#PirateOS3b)

---

<a id="PirateOS3c"></a>
<a id="pirateos3c"></a>
### [mission] mïsn/crön **725** — Pirate Offshoot 3c (725): Return With Upgrades

← prev (doc): [Pirate Offshoot 3b (724)](pirate.md#pirateos3b) | next (doc): [Pirate Offshoot 3d (727)](pirate.md#pirateos3d) →

| Field | Value |
|---|---|
| Available from | Altia (163) in Altair (135) |
| Travel to | N/A |
| Return to | Viking (157) in Tichel (129) |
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
| Pay Value | 0 |
| Comp Govt. | Association of Free Traders (176) |
| Comp Legal Reward | -10 |
| Notes | Accepting this mission grants a Port & Polish and an Overdrive. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b434 & !(b430 \| b436)` | — |
| `OnAccept` | `g198 g199` | — |
| `OnSuccess` | `b436 l143 k144` | [Pirate Offshoot 3d (727)](pirate.md#pirateos3d) |
| `OnFailure` | `b430` | — |
| `OnAbort` | `b430` | — |

**Inbound from**
- [Pirate Offshoot 3b (724)](pirate.md#pirateos3b) — `OnShipDone`

- **id**: `pirate#PirateOS3c`
- **html**: [`pirate.html#PirateOS3c`](../html/pirate.html#PirateOS3c)

---

<a id="PirateOS3d"></a>
<a id="pirateos3d"></a>
### [mission] mïsn/crön **727** — Pirate Offshoot 3d (727): McGraw Family Revenge

← prev (doc): [Pirate Offshoot 3c (725)](pirate.md#pirateos3c) | next (doc): [mïsn 726](pirate.md#pirateos3bi) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) Spöb |
| Travel to | N/A |
| Return to | N/A |
| Ship Location | Player Location |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b436` | — |

**Inbound from**
- [Pirate Offshoot 3c (725)](pirate.md#pirateos3c) — `OnSuccess`

- **id**: `pirate#PirateOS3d`
- **html**: [`pirate.html#PirateOS3d`](../html/pirate.html#PirateOS3d)

---

<a id="PirateOS3bi"></a>
<a id="pirateos3bi"></a>
### [node] mïsn/crön **726** — Pirate Offshoot 3bi (726): Beat On Skinny

← prev (doc): [Pirate Offshoot 3d (727)](pirate.md#pirateos3d) | next (doc): [Pirate Offshoot 4 (728)](pirate.md#pirateos4) →

| Field | Value |
|---|---|
| Available from | Altia (163) in Altair (135) |
| Travel to | N/A |
| Return to | Viking (157) in Tichel (129) |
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
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Accepting this mission grants a Port & Polish and an Overdrive. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b435 & !(b430 \| b439)` | — |
| `OnAccept` | `g198 g199` | — |
| `OnSuccess` | `b439` | [Pirate Offshoot 4 (728)](pirate.md#pirateos4) |
| `OnFailure` | `b430` | — |
| `OnAbort` | `b430` | — |

**Inbound from**
- [Pirate Offshoot 3b (724)](pirate.md#pirateos3b) — `OnRefuse`

- **id**: `pirate#PirateOS3bi`
- **html**: [`pirate.html#PirateOS3bi`](../html/pirate.html#PirateOS3bi)

---

<a id="PirateOS4"></a>
<a id="pirateos4"></a>
### [mission] mïsn/crön **728** — Pirate Offshoot 4 (728): Pick Up Alloy from Lodestone

← prev (doc): [mïsn 726](pirate.md#pirateos3bi) | next (doc): [Pirate Offshoot 4a (729)](pirate.md#pirateos4a) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Lodestone (182) in Fire (156) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Unrelenting (374) |
| Cargo | 15 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b439 & !(b440 \| b441)` | — |
| `OnRefuse` | `b440` | — |
| `OnSuccess` | `b441` | [Pirate Offshoot 4a (729)](pirate.md#pirateos4a) |
| `OnFailure` | `b440` | — |
| `OnAbort` | `b440` | — |

**Inbound from**
- [mïsn 726](pirate.md#pirateos3bi) — `OnSuccess`

- **id**: `pirate#PirateOS4`
- **html**: [`pirate.html#PirateOS4`](../html/pirate.html#PirateOS4)

---

<a id="PirateOS4a"></a>
<a id="pirateos4a"></a>
### [mission] mïsn/crön **729** — Pirate Offshoot 4a (729): Locate Ryan's Last Chance

← prev (doc): [Pirate Offshoot 4 (728)](pirate.md#pirateos4) | next (doc): [Pirate Offshoot 4b (730)](pirate.md#pirateos4b) →

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | N/A |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | Don'U'Cusyon (497) |
| Ship Goal | Board |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Unrelenting (374) |
| Cargo | 15 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b441 & !(b442 \| b443)` | — |
| `OnRefuse` | `b442` | — |
| `OnSuccess` | `b443` | [Pirate Offshoot 4b (730)](pirate.md#pirateos4b) |
| `OnFailure` | `b442` | — |
| `OnAbort` | `b442` | — |

**Inbound from**
- [Pirate Offshoot 4 (728)](pirate.md#pirateos4) — `OnSuccess`

- **id**: `pirate#PirateOS4a`
- **html**: [`pirate.html#PirateOS4a`](../html/pirate.html#PirateOS4a)

---

<a id="PirateOS4b"></a>
<a id="pirateos4b"></a>
### [mission] mïsn/crön **730** — Pirate Offshoot 4b (730): Rescue Dr Ralph's Family

← prev (doc): [Pirate Offshoot 4a (729)](pirate.md#pirateos4a)

| Field | Value |
|---|---|
| Available from | Viking (157) in Tichel (129) |
| Travel to | Codec (215) in Codehaven (194) |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Unrelenting (374) |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Accepting this mission grants a Sutherland Alluvial Dampener and Armor Repair Droids. ="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/ |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b444 & !b445` | — |
| `OnAccept` | `g201 g437` | — |
| `OnRefuse` | `b445` | — |
| `OnSuccess` | `b445` | — |
| `OnFailure` | `b445` | — |
| `OnAbort` | `b445` | — |

**Inbound from**
- [Pirate Offshoot 4a (729)](pirate.md#pirateos4a) — `OnSuccess`

- **id**: `pirate#PirateOS4b`
- **html**: [`pirate.html#PirateOS4b`](../html/pirate.html#PirateOS4b)

---
