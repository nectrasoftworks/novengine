# Rebellion Walkthrough

**Kind**: major  
**Source HTML**: [`html/rebellion.html`](../html/rebellion.html)  
**Nodes**: 68  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [link_mission] `787` [Rebel Link (787): Meet With DockMaster](#rebel1fromfederation)
2. [mission] `330` [Rebel 1 (330): Rebel Food Drop](#rebel1) → [Rebel 2 (331)](rebellion.md#rebel2)
3. [link_mission] `783` [Rebel Link (783): Meet With Merrol DockMaster](#rebellinkfrombountyhunter)
4. [mission] `328` [Rebel 1 (328): Rebel Food Drop](#rebel1) → [Rebel 2 (331)](rebellion.md#rebel2)
5. [link_mission] `819` [Rebel Link (819): Drop By Merrol Bar](#rebellink819)
6. [mission] `329` [Rebel 1a (329): Regular Food Run](#rebel1a)
7. [mission] `331` [Rebel 2 (331): Rebel Equipment Drop](#rebel2) → [Rebel 3 (333)](rebellion.md#rebel3)
8. [mission] `611` [Federation 13 (611): Infiltrate the Rebels](#federation13fromrebel) → [Federation Link From Rebel](federation.md#federation13fromrebel)
9. [link_mission] `819` [Rebel Link (819): Drop By Merrol Bar](#rebellink819)
10. [mission] `332` [Rebel 2a (332): Regular Equipment Run](#rebel2a)
11. [mission] `333` [Rebel 3 (333): Rescue Agent](#rebel3) → [Rebel 4 (335)](rebellion.md#rebel4)
12. [mission] `334` [Rebel 3a (334): Rescue Rebel](#rebel3a)
13. [link_mission] `819` [Rebel Link (819): Drop By Merrol Bar](#rebellink819)
14. [other] — [Rebel Link From Federation](#rebel4linkfromfederation)
15. [mission] `335` [Rebel 4 (335): Rebel Insertion](#rebel4) → [Rebel 5 (337)](rebellion.md#rebel5)
16. [mission] `336` [Rebel 4a (336): Rebel Insertion](#rebel4a)
17. [link_mission] `819` [Rebel Link (819): Drop By Merrol Bar](#rebellink819)
18. [other] — [Rebel Link From Federation](#rebel5linkfromfederation)
19. [mission] `337` [Rebel 5 (337): Intel Re-assignment](#rebel5) → [Rebel 6 (338)](rebellion.md#rebel6)
20. [cron] `154` [Rebel Hypergate Availability cron (154)](#resid-154-rebel_hypergate_availability_c)
21. [node] `608` [Rebel Sideline (608): Steal Hypergate Codes](#rebelhgcode)
22. [mission] `338` [Rebel 6 (338): Answer Polaris Summons](#rebel6) → [Rebel 7 (339)](rebellion.md#rebel7)
23. [mission] `853` [Rebel ActionMan 1 (853): Defend Rebel II](#rebelam1)
24. [mission] `339` [Rebel 7 (339): Take Mu'Randa Home](#rebel7) → [Rebel Track I](rebellion.md#rebeltracki)
25. [other] — [Rebel Track I](#rebeltracki)
26. [mission] `340` [Rebel I 8 (340): Get Polaris Tech](#rebeli8) → [Rebel I 9 (341)](rebellion.md#rebeli9)
27. [cron] `145` [Polaris Cloak general v1.0 cron (145)](#resid-145-polaris_cloak_general_v1_0_cro)
28. [cron] `158` [Rebel Cloaking Device cron (158)](#resid-158-rebel_cloaking_device_cron)
29. [node] `612` [Rebel Cloak (612): Test Rebel Cloaking Device](#rebelcloak)
30. [mission] `341` [Rebel I 9 (341): Test Polaris Tech](#rebeli9) → [Rebel I 10 (342)](rebellion.md#rebeli10)
31. [mission] `859` [Rebel I 9a (859): Rumour misn](#rebeli9a)
32. [mission] `342` [Rebel I 10 (342): Check Out Roughnecks](#rebeli10) → [Rebel I 11 (343)](rebellion.md#rebeli11)
33. [mission] `343` [Rebel I 11 (343): Contact Wild Geese](#rebeli11) → [Rebel I 12 (344)](rebellion.md#rebeli12)
34. [mission] `344` [Rebel I 12 (344): Scout Aurora](#rebeli12) → [Rebel I 13 (345)](rebellion.md#rebeli13)
35. [mission] `345` [Rebel I 13 (345): Scout Moash](#rebeli13) → [Rebel I 14 (346)](rebellion.md#rebeli14)
36. [mission] `346` [Rebel I 14 (346): Warn Wild Geese](#rebeli14) → [Rebel I 15 (347)](rebellion.md#rebeli15)
37. [mission] `347` [Rebel I 15 (347): Warn Heraan House](#rebeli15) → [Rebel I 16 (348)](rebellion.md#rebeli16)
38. [mission] `348` [Rebel I 16 (348): Warn Dechtakars](#rebeli16) → [Rebel I 17 (349)](rebellion.md#rebeli17)
39. [mission] `349` [Rebel I 17 (349): Return to Rebel II](#rebeli17) → [Rebel I 18 (350)](rebellion.md#rebeli18)
40. [mission] `350` [Rebel I 18 (350): Capture Commander Krane](#rebeli18) → [Rebel I 19 (351)](rebellion.md#rebeli19)
41. [mission] `351` [Rebel I 19 (351): Collect Polaris Telepaths](#rebeli19) → [Rebel I 20 (352)](rebellion.md#rebeli20)
42. [mission] `352` [Rebel I 20 (352): Bring Krane to Trial](#rebeli20) → [Rebel I 21 (353)](rebellion.md#rebeli21)
43. [mission] `353` [Rebel I 21 (353): Fetch Rebel Leaders](#rebeli21) → [Rebel I 22 (354)](rebellion.md#rebeli22)
44. [mission] `354` [Rebel I 22 (354): Take Polaris Home](#rebeli22)
45. [other] — [Rebel Track II](#rebeltrackii)
46. [mission] `401` [Rebel II 8 (401): Return Empty Handed](#rebelii8) → [Rebel II 9 (400)](rebellion.md#rebelii9)
47. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos76679)
48. [mission] `400` [Rebel II 9 (400): Scout Aurora](#rebelii9) → [Rebel II 10 (399)](rebellion.md#rebelii10)
49. [mission] `399` [Rebel II 10 (399): Scout Moash](#rebelii10) → [Rebel II 11 (398)](rebellion.md#rebelii11)
50. [mission] `398` [Rebel II 11 (398): Check Out Roughnecks](#rebelii11) → [Rebel II 12 (397)](rebellion.md#rebelii12)
51. [mission] `397` [Rebel II 12 (397): Warn Heraan House](#rebelii12) → [Rebel II 13 (396)](rebellion.md#rebelii13)
52. [mission] `396` [Rebel II 13 (396): Attack Moash House](#rebelii13) → [Rebel II 14 (395)](rebellion.md#rebelii14)
53. [mission] `395` [Rebel II 14 (395): Drop by Heraan House](#rebelii14) → [Rebel II 15 (394)](rebellion.md#rebelii15)
54. [mission] `394` [Rebel II 15 (394): Rescue Raczak](#rebelii15) → [Rebel II 16 (393)](rebellion.md#rebelii16)
55. [mission] `393` [Rebel II 16 (393): Take People Home](#rebelii16) → [Rebel II 17 (392)](rebellion.md#rebelii17)
56. [mission] `392` [Rebel II 17 (392): Return to Rebel II](#rebelii17) → [Rebel II 18 (391)](rebellion.md#rebelii18)
57. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos93693)
58. [mission] `391` [Rebel II 18 (391): Defend Rebel II](#rebelii18) → [Rebel II 19 (389)](rebellion.md#rebelii19)
59. [mission] `390` [Rebel II 18a (390): Defend Rebel II](#rebelii18a)
60. [mission] `389` [Rebel II 19 (389): Talk to Vell-os](#rebelii19) → [Rebel II 20 (388)](rebellion.md#rebelii20)
61. [mission] `388` [Rebel II 20 (388): Talk With Vell-os](#rebelii20) → [Rebel II 21 (387)](rebellion.md#rebelii21)
62. [mission] `387` [Rebel II 21 (387): Talk to Polaris](#rebelii21) → [Rebel II 22 (386)](rebellion.md#rebelii22)
63. [mission] `386` [Rebel II 22 (386): Observe Polaris Experiment](#rebelii22) → [Rebel II 23 (385)](rebellion.md#rebelii23)
64. [mission] `385` [Rebel II 23 (385): Capture Vell-os](#rebelii23) → [Rebel II 24 (384)](rebellion.md#rebelii24)
65. [mission] `384` [Rebel II 24 (384): Capture Commander Krane](#rebelii24) → [Rebel II 25 (383)](rebellion.md#rebelii25)
66. [mission] `383` [Rebel II 25 (383): Bring Krane to Trial](#rebelii25) → [Rebel II 26 (382)](rebellion.md#rebelii26)
67. [mission] `382` [Rebel II 26 (382): Fetch Rebel Leaders](#rebelii26) → [Rebel II 27 (381)](rebellion.md#rebelii27)
68. [mission] `381` [Rebel II 27 (381): Take Mu'Randa Home](#rebelii27)

## Nodes

<a id="Rebel1FromFederation"></a>
<a id="rebel1fromfederation"></a>
### [link_mission] mïsn/crön **787** — Rebel Link (787): Meet With DockMaster

next (doc): [Rebel 1 (330)](rebellion.md#rebel1) →

| Field | Value |
|---|---|
| Return to | Merrol (171) in Aldebaran (141) |
| Cargo | None |
| Notes | From Federation storyline. |

**References**
- via Notes: [federation](federation.md)

**Inbound from**
- [Federation 12 (439)](federation.md#federation12) — `OnRefuse`

- **id**: `rebellion#Rebel1FromFederation`
- **html**: [`rebellion.html#Rebel1FromFederation`](../html/rebellion.html#Rebel1FromFederation)

---

<a id="Rebel1"></a>
<a id="rebel1"></a>
### [mission] mïsn/crön **330** — Rebel 1 (330): Rebel Food Drop

← prev (doc): [mïsn 787](rebellion.md#rebel1fromfederation) | next (doc): [mïsn 783](rebellion.md#rebellinkfrombountyhunter) →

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
| Comp Legal Reward | 3 |
| Notes | From Federation storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b124 & !(b126 \| b61)` | — |
| `OnAccept` | `b518` | — |
| `OnSuccess` | `b126 b510 b512 k148 S819` | [Rebel 2 (331)](rebellion.md#rebel2) |
| `OnAbort` | `!b518` | — |

**References**
- via Notes: [federation](federation.md)

- **id**: `rebellion#Rebel1@pos4093`
- **html**: [`rebellion.html#Rebel1`](../html/rebellion.html#Rebel1)

---

<a id="RebelLinkFromBountyHunter"></a>
<a id="rebellinkfrombountyhunter"></a>
### [link_mission] mïsn/crön **783** — Rebel Link (783): Meet With Merrol DockMaster

← prev (doc): [Rebel 1 (330)](rebellion.md#rebel1) | next (doc): [Rebel 1 (328)](rebellion.md#rebel1) →

| Field | Value |
|---|---|
| Return to | Merrol (171) in Aldebaran (141) |
| Cargo | 1 ton |
| Notes | From Bounty Hunter storyline. |

**References**
- via Notes: [bountyhunter](bountyhunter.md)

**Inbound from**
- [mïsn 280](bountyhunter.md#bountyhunter10) — `OnSuccess`

- **id**: `rebellion#RebelLinkFromBountyHunter`
- **html**: [`rebellion.html#RebelLinkFromBountyHunter`](../html/rebellion.html#RebelLinkFromBountyHunter)

---

<a id="Rebel1"></a>
<a id="rebel1"></a>
### [mission] mïsn/crön **328** — Rebel 1 (328): Rebel Food Drop

← prev (doc): [mïsn 783](rebellion.md#rebellinkfrombountyhunter) | next (doc): [mïsn 819](rebellion.md#rebellink819) →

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
| Comp Legal Reward | 3 |
| Notes | From Bounty Hunter storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b125 & !b61) & !(b516 \| b124)` | — |
| `OnSuccess` | `b126 b124 b512 b515 k148 S819` | [Rebel 2 (331)](rebellion.md#rebel2) |
| `OnFailure` | `b516 !b511` | — |
| `OnAbort` | `b516 !b511` | — |

**References**
- via Notes: [bountyhunter](bountyhunter.md)

- **id**: `rebellion#Rebel1@pos6578`
- **html**: [`rebellion.html#Rebel1`](../html/rebellion.html#Rebel1)

---

<a id="RebelLink819"></a>
<a id="rebellink819"></a>
### [link_mission] mïsn/crön **819** — Rebel Link (819): Drop By Merrol Bar

← prev (doc): [Rebel 1 (328)](rebellion.md#rebel1) | next (doc): [Rebel 1a (329)](rebellion.md#rebel1a) →

- **id**: `rebellion#RebelLink819@pos8937`
- **html**: [`rebellion.html#RebelLink819`](../html/rebellion.html#RebelLink819)

---

<a id="Rebel1a"></a>
<a id="rebel1a"></a>
### [mission] mïsn/crön **329** — Rebel 1a (329): Regular Food Run

← prev (doc): [mïsn 819](rebellion.md#rebellink819) | next (doc): [Rebel 2 (331)](rebellion.md#rebel2) →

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
| Comp Legal Reward | 2 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b126 & !b147` | — |

- **id**: `rebellion#Rebel1a`
- **html**: [`rebellion.html#Rebel1a`](../html/rebellion.html#Rebel1a)

---

<a id="Rebel2"></a>
<a id="rebel2"></a>
### [mission] mïsn/crön **331** — Rebel 2 (331): Rebel Equipment Drop

← prev (doc): [Rebel 1a (329)](rebellion.md#rebel1a) | next (doc): [Federation 13 (611)](rebellion.md#federation13fromrebel) →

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
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b126 & !b127` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b127 S819` | [Rebel 3 (333)](rebellion.md#rebel3) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Rebel 1 (330)](rebellion.md#rebel1) — `OnSuccess`
- [Rebel 1 (328)](rebellion.md#rebel1) — `OnSuccess`
- [Federation 13 (611)](rebellion.md#federation13fromrebel) — `Notes`

- **id**: `rebellion#Rebel2`
- **html**: [`rebellion.html#Rebel2`](../html/rebellion.html#Rebel2)

---

<a id="Federation13FromRebel"></a>
<a id="federation13fromrebel"></a>
### [mission] mïsn/crön **611** — Federation 13 (611): Infiltrate the Rebels

← prev (doc): [Rebel 2 (331)](rebellion.md#rebel2) | next (doc): [mïsn 819](rebellion.md#rebellink819) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) Spöb |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 5% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |
| Notes | This is a random mission that leads to Federation storyline. It will only be available until the successful completion of Rebel 2. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b126 & !(b127 \| b63)` | — |
| `OnSuccess` | `b63 b500` | [Federation Link From Rebel](federation.md#federation13fromrebel) |

**References**
- via Notes: [federation](federation.md)
- via Notes: [Rebel 2](rebellion.md#rebel2)

- **id**: `rebellion#Federation13FromRebel`
- **html**: [`rebellion.html#Federation13FromRebel`](../html/rebellion.html#Federation13FromRebel)

---

<a id="RebelLink819"></a>
<a id="rebellink819"></a>
### [link_mission] mïsn/crön **819** — Rebel Link (819): Drop By Merrol Bar

← prev (doc): [Federation 13 (611)](rebellion.md#federation13fromrebel) | next (doc): [Rebel 2a (332)](rebellion.md#rebel2a) →

- **id**: `rebellion#RebelLink819@pos15781`
- **html**: [`rebellion.html#RebelLink819`](../html/rebellion.html#RebelLink819)

---

<a id="Rebel2a"></a>
<a id="rebel2a"></a>
### [mission] mïsn/crön **332** — Rebel 2a (332): Regular Equipment Run

← prev (doc): [mïsn 819](rebellion.md#rebellink819) | next (doc): [Rebel 3 (333)](rebellion.md#rebel3) →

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
| Comp Legal Reward | 3 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b127 & !b147` | — |

- **id**: `rebellion#Rebel2a`
- **html**: [`rebellion.html#Rebel2a`](../html/rebellion.html#Rebel2a)

---

<a id="Rebel3"></a>
<a id="rebel3"></a>
### [mission] mïsn/crön **333** — Rebel 3 (333): Rescue Agent

← prev (doc): [Rebel 2a (332)](rebellion.md#rebel2a) | next (doc): [Rebel 3a (334)](rebellion.md#rebel3a) →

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
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b127 & !b128` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b128 S819` | [Rebel 4 (335)](rebellion.md#rebel4) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Rebel 2 (331)](rebellion.md#rebel2) — `OnSuccess`

- **id**: `rebellion#Rebel3`
- **html**: [`rebellion.html#Rebel3`](../html/rebellion.html#Rebel3)

---

<a id="Rebel3a"></a>
<a id="rebel3a"></a>
### [mission] mïsn/crön **334** — Rebel 3a (334): Rescue Rebel

← prev (doc): [Rebel 3 (333)](rebellion.md#rebel3) | next (doc): [mïsn 819](rebellion.md#rebellink819) →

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
| Comp Legal Reward | 4 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b128 & !b147` | — |

- **id**: `rebellion#Rebel3a`
- **html**: [`rebellion.html#Rebel3a`](../html/rebellion.html#Rebel3a)

---

<a id="RebelLink819"></a>
<a id="rebellink819"></a>
### [link_mission] mïsn/crön **819** — Rebel Link (819): Drop By Merrol Bar

← prev (doc): [Rebel 3a (334)](rebellion.md#rebel3a) | next (doc): [Rebel Link From Federation](rebellion.md#rebel4linkfromfederation) →

- **id**: `rebellion#RebelLink819@pos22327`
- **html**: [`rebellion.html#RebelLink819`](../html/rebellion.html#RebelLink819)

---

<a id="Rebel4LinkFromFederation"></a>
<a id="rebel4linkfromfederation"></a>
### [other] Rebel Link From Federation

← prev (doc): [mïsn 819](rebellion.md#rebellink819) | next (doc): [Rebel 4 (335)](rebellion.md#rebel4) →

**Inbound from**
- [Federation 18 (449)](federation.md#federation18) — `OnSuccess`

- **id**: `rebellion#Rebel4LinkFromFederation`
- **html**: [`rebellion.html#Rebel4LinkFromFederation`](../html/rebellion.html#Rebel4LinkFromFederation)

---

<a id="Rebel4"></a>
<a id="rebel4"></a>
### [mission] mïsn/crön **335** — Rebel 4 (335): Rebel Insertion

← prev (doc): [Rebel Link From Federation](rebellion.md#rebel4linkfromfederation) | next (doc): [Rebel 4a (336)](rebellion.md#rebel4a) →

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
| Comp Legal Reward | 8 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b128 & !b129` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b129 S819` | [Rebel 5 (337)](rebellion.md#rebel5) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Rebel 3 (333)](rebellion.md#rebel3) — `OnSuccess`

- **id**: `rebellion#Rebel4`
- **html**: [`rebellion.html#Rebel4`](../html/rebellion.html#Rebel4)

---

<a id="Rebel4a"></a>
<a id="rebel4a"></a>
### [mission] mïsn/crön **336** — Rebel 4a (336): Rebel Insertion

← prev (doc): [Rebel 4 (335)](rebellion.md#rebel4) | next (doc): [mïsn 819](rebellion.md#rebellink819) →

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
| Comp Legal Reward | 6 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b129 & !b147` | — |

- **id**: `rebellion#Rebel4a`
- **html**: [`rebellion.html#Rebel4a`](../html/rebellion.html#Rebel4a)

---

<a id="RebelLink819"></a>
<a id="rebellink819"></a>
### [link_mission] mïsn/crön **819** — Rebel Link (819): Drop By Merrol Bar

← prev (doc): [Rebel 4a (336)](rebellion.md#rebel4a) | next (doc): [Rebel Link From Federation](rebellion.md#rebel5linkfromfederation) →

- **id**: `rebellion#RebelLink819@pos27178`
- **html**: [`rebellion.html#RebelLink819`](../html/rebellion.html#RebelLink819)

---

<a id="Rebel5LinkFromFederation"></a>
<a id="rebel5linkfromfederation"></a>
### [other] Rebel Link From Federation

← prev (doc): [mïsn 819](rebellion.md#rebellink819) | next (doc): [Rebel 5 (337)](rebellion.md#rebel5) →

**Inbound from**
- [mïsn 591](federation.md#federation21forced) — `OnSuccess`

- **id**: `rebellion#Rebel5LinkFromFederation`
- **html**: [`rebellion.html#Rebel5LinkFromFederation`](../html/rebellion.html#Rebel5LinkFromFederation)

---

<a id="Rebel5"></a>
<a id="rebel5"></a>
### [mission] mïsn/crön **337** — Rebel 5 (337): Intel Re-assignment

← prev (doc): [Rebel Link From Federation](rebellion.md#rebel5linkfromfederation) | next (doc): [mïsn 154](rebellion.md#resid-154-rebel_hypergate_availability_c) →

| Field | Value |
|---|---|
| Available from | Merrol (171) in Aldebaran (141) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b129 & !b130` | — |
| `OnAccept` | `A819` | — |
| `OnSuccess` | `b130` | [Rebel 6 (338)](rebellion.md#rebel6) |
| `OnAbort` | `S819` | — |

**Inbound from**
- [Rebel 4 (335)](rebellion.md#rebel4) — `OnSuccess`

- **id**: `rebellion#Rebel5`
- **html**: [`rebellion.html#Rebel5`](../html/rebellion.html#Rebel5)

---

<a id="resid-154-Rebel_Hypergate_Availability_c"></a>
<a id="resid-154-rebel_hypergate_availability_c"></a>
### [cron] mïsn/crön **154** — Rebel Hypergate Availability cron (154)

← prev (doc): [Rebel 5 (337)](rebellion.md#rebel5) | next (doc): [mïsn 608](rebellion.md#rebelhgcode) →

| Field | Value |
|---|---|
| Random | 50% |
| Pre-Holdoff | 100 days |

- **id**: `rebellion#resid-154-Rebel_Hypergate_Availability_c`

---

<a id="RebelHGCode"></a>
<a id="rebelhgcode"></a>
### [node] mïsn/crön **608** — Rebel Sideline (608): Steal Hypergate Codes

← prev (doc): [mïsn 154](rebellion.md#resid-154-rebel_hypergate_availability_c) | next (doc): [Rebel 6 (338)](rebellion.md#rebel6) →

| Field | Value |
|---|---|
| Available from | Random Spöb in Sÿst adjacent to Aldebaran (141) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Rebel I (419) in Evlei (468) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 50 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |
| Notes | You must not have completed the initial Sigma Shipyards mission for this mission to be available. This mission must be started within 243 days of it's initial availability. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b152 & !(b153 \| b33)` | — |
| `OnAccept` | `b153` | — |
| `OnRefuse` | `b153` | — |
| `OnSuccess` | `b149 k147` | — |
| `OnAbort` | `!b153` | — |

- **id**: `rebellion#RebelHGCode`
- **html**: [`rebellion.html#RebelHGCode`](../html/rebellion.html#RebelHGCode)

---

<a id="Rebel6"></a>
<a id="rebel6"></a>
### [mission] mïsn/crön **338** — Rebel 6 (338): Answer Polaris Summons

← prev (doc): [mïsn 608](rebellion.md#rebelhgcode) | next (doc): [Rebel ActionMan 1 (853)](rebellion.md#rebelam1) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Kel'ar Iy (254) in Kel'ariy (237) |
| Return to | Rebel II (421) in Koria (483) |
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
| Pay Value | 50,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b130 & !b131` | — |
| `OnAccept` | `K137` | — |
| `OnSuccess` | `b131` | [Rebel 7 (339)](rebellion.md#rebel7) |

**Inbound from**
- [Rebel 5 (337)](rebellion.md#rebel5) — `OnSuccess`

- **id**: `rebellion#Rebel6`
- **html**: [`rebellion.html#Rebel6`](../html/rebellion.html#Rebel6)

---

<a id="RebelAM1"></a>
<a id="rebelam1"></a>
### [mission] mïsn/crön **853** — Rebel ActionMan 1 (853): Defend Rebel II

← prev (doc): [Rebel 6 (338)](rebellion.md#rebel6) | next (doc): [Rebel 7 (339)](rebellion.md#rebel7) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Koria (483) |
| Ship Goal | Chase off |
| Location | Bar |
| Random | 25% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b131` | — |

- **id**: `rebellion#RebelAM1`
- **html**: [`rebellion.html#RebelAM1`](../html/rebellion.html#RebelAM1)

---

<a id="Rebel7"></a>
<a id="rebel7"></a>
### [mission] mïsn/crön **339** — Rebel 7 (339): Take Mu'Randa Home

← prev (doc): [Rebel ActionMan 1 (853)](rebellion.md#rebelam1) | next (doc): [Rebel Track I](rebellion.md#rebeltracki) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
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
| Pay Value | 50,000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b131 & !b132` | — |
| `OnSuccess` | `b132` | [Rebel Track I](rebellion.md#rebeltracki) |
| `OnFailure` | `b199 b132` | [Rebel Track II](rebellion.md#rebeltrackii) |

**Inbound from**
- [Rebel 6 (338)](rebellion.md#rebel6) — `OnSuccess`

- **id**: `rebellion#Rebel7`
- **html**: [`rebellion.html#Rebel7`](../html/rebellion.html#Rebel7)

---

<a id="RebelTrackI"></a>
<a id="rebeltracki"></a>
### [other] Rebel Track I

← prev (doc): [Rebel 7 (339)](rebellion.md#rebel7) | next (doc): [Rebel I 8 (340)](rebellion.md#rebeli8) →

**Inbound from**
- [Rebel 7 (339)](rebellion.md#rebel7) — `OnSuccess`

- **id**: `rebellion#RebelTrackI`
- **html**: [`rebellion.html#RebelTrackI`](../html/rebellion.html#RebelTrackI)

---

<a id="RebelI8"></a>
<a id="rebeli8"></a>
### [mission] mïsn/crön **340** — Rebel I 8 (340): Get Polaris Tech

← prev (doc): [Rebel Track I](rebellion.md#rebeltracki) | next (doc): [mïsn 145](rebellion.md#resid-145-polaris_cloak_general_v1_0_cro) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
| Travel to | Ver'ar Shan (242) in Ver'ashan (226) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 75,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b132 & !b199` | — |
| `OnSuccess` | `b133 b199 b502 b8898` | [Rebel I 9 (341)](rebellion.md#rebeli9) |

- **id**: `rebellion#RebelI8`
- **html**: [`rebellion.html#RebelI8`](../html/rebellion.html#RebelI8)

---

<a id="resid-145-Polaris_Cloak_general_v1_0_cro"></a>
<a id="resid-145-polaris_cloak_general_v1_0_cro"></a>
### [cron] mïsn/crön **145** — Polaris Cloak general v1.0 cron (145)

← prev (doc): [Rebel I 8 (340)](rebellion.md#rebeli8) | next (doc): [mïsn 158](rebellion.md#resid-158-rebel_cloaking_device_cron) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1871 days |

- **id**: `rebellion#resid-145-Polaris_Cloak_general_v1_0_cro`

---

<a id="resid-158-Rebel_Cloaking_Device_cron"></a>
<a id="resid-158-rebel_cloaking_device_cron"></a>
### [cron] mïsn/crön **158** — Rebel Cloaking Device cron (158)

← prev (doc): [mïsn 145](rebellion.md#resid-145-polaris_cloak_general_v1_0_cro) | next (doc): [mïsn 612](rebellion.md#rebelcloak) →

| Field | Value |
|---|---|
| Pre-Holdoff | 365 days |
| OnEnd | !b750 b749 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b750 b749` | — |

- **id**: `rebellion#resid-158-Rebel_Cloaking_Device_cron`

---

<a id="RebelCloak"></a>
<a id="rebelcloak"></a>
### [node] mïsn/crön **612** — Rebel Cloak (612): Test Rebel Cloaking Device

← prev (doc): [mïsn 158](rebellion.md#resid-158-rebel_cloaking_device_cron) | next (doc): [Rebel I 9 (341)](rebellion.md#rebeli9) →

| Field | Value |
|---|---|
| Available from | Random Rebellion (141) Spöb |
| Travel to | Random Rebellion (141) Enemy Spöb |
| Return to | Initial Spöb |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 30% |
| Legal Record | 0 |
| Combat Rating | 1500 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |
| Notes | Accepting this mission grants a Legal Rebel Cloaking Device. Failing this mission replaces it with an Illegal Rebel Cloaking Device. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b750 & !(b749 \| b751)` | — |
| `OnAccept` | `G234` | — |
| `OnRefuse` | `b751` | — |
| `OnSuccess` | `b751` | — |
| `OnFailure` | `b751 b752 D234 G347` | — |

- **id**: `rebellion#RebelCloak`
- **html**: [`rebellion.html#RebelCloak`](../html/rebellion.html#RebelCloak)

---

<a id="RebelI9"></a>
<a id="rebeli9"></a>
### [mission] mïsn/crön **341** — Rebel I 9 (341): Test Polaris Tech

← prev (doc): [mïsn 612](rebellion.md#rebelcloak) | next (doc): [Rebel I 9a (859)](rebellion.md#rebeli9a) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | New England (138) in Wolf 359 (162) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Travel sÿst |
| Ship Goal | Observe |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 3 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b133 & !b134` | — |
| `OnAccept` | `S791 b5770` | — |
| `OnSuccess` | `b134 A791` | [Rebel I 10 (342)](rebellion.md#rebeli10) |
| `OnFailure` | `A791` | — |
| `OnAbort` | `!b5770 A791` | — |
| `OnShipDone` | `!b5770` | — |

**Inbound from**
- [Rebel I 8 (340)](rebellion.md#rebeli8) — `OnSuccess`

- **id**: `rebellion#RebelI9`
- **html**: [`rebellion.html#RebelI9`](../html/rebellion.html#RebelI9)

---

<a id="RebelI9a"></a>
<a id="rebeli9a"></a>
### [mission] mïsn/crön **859** — Rebel I 9a (859): Rumour misn

← prev (doc): [Rebel I 9 (341)](rebellion.md#rebeli9) | next (doc): [Rebel I 10 (342)](rebellion.md#rebeli10) →

| Field | Value |
|---|---|
| Available from | Random Federation (128) Spöb |
| Travel to | N/A |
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
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Optional mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5770` | — |
| `OnAccept` | `!b5770` | — |
| `OnAbort` | `b5770` | — |

- **id**: `rebellion#RebelI9a`
- **html**: [`rebellion.html#RebelI9a`](../html/rebellion.html#RebelI9a)

---

<a id="RebelI10"></a>
<a id="rebeli10"></a>
### [mission] mïsn/crön **342** — Rebel I 10 (342): Check Out Roughnecks

← prev (doc): [Rebel I 9a (859)](rebellion.md#rebeli9a) | next (doc): [Rebel I 11 (343)](rebellion.md#rebeli11) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Spacedock V (150) in Nesre Secundus (133) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b134 & !b135` | — |
| `OnSuccess` | `b135` | [Rebel I 11 (343)](rebellion.md#rebeli11) |

**Inbound from**
- [Rebel I 9 (341)](rebellion.md#rebeli9) — `OnSuccess`

- **id**: `rebellion#RebelI10`
- **html**: [`rebellion.html#RebelI10`](../html/rebellion.html#RebelI10)

---

<a id="RebelI11"></a>
<a id="rebeli11"></a>
### [mission] mïsn/crön **343** — Rebel I 11 (343): Contact Wild Geese

← prev (doc): [Rebel I 10 (342)](rebellion.md#rebeli10) | next (doc): [Rebel I 12 (344)](rebellion.md#rebeli12) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | New Ireland (139) in Tuatha (185) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 35,000 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |
| Notes | Unregistered cutoff. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b135) & !b136` | — |
| `OnSuccess` | `b136` | [Rebel I 12 (344)](rebellion.md#rebeli12) |

**Inbound from**
- [Rebel I 10 (342)](rebellion.md#rebeli10) — `OnSuccess`

- **id**: `rebellion#RebelI11`
- **html**: [`rebellion.html#RebelI11`](../html/rebellion.html#RebelI11)

---

<a id="RebelI12"></a>
<a id="rebeli12"></a>
### [mission] mïsn/crön **344** — Rebel I 12 (344): Scout Aurora

← prev (doc): [Rebel I 11 (343)](rebellion.md#rebeli11) | next (doc): [Rebel I 13 (345)](rebellion.md#rebeli13) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Aurora (315) |
| Ship Goal | Observe |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 75,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b136) & !b137` | — |
| `OnSuccess` | `b137` | [Rebel I 13 (345)](rebellion.md#rebeli13) |
| `OnShipDone` | `Q25058` | — |

**Inbound from**
- [Rebel I 11 (343)](rebellion.md#rebeli11) — `OnSuccess`

- **id**: `rebellion#RebelI12`
- **html**: [`rebellion.html#RebelI12`](../html/rebellion.html#RebelI12)

---

<a id="RebelI13"></a>
<a id="rebeli13"></a>
### [mission] mïsn/crön **345** — Rebel I 13 (345): Scout Moash

← prev (doc): [Rebel I 12 (344)](rebellion.md#rebeli12) | next (doc): [Rebel I 14 (346)](rebellion.md#rebeli14) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Moash (380) in Moash (366) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 90% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b137) & !b138` | — |
| `OnSuccess` | `b138 b6031` | [Rebel I 14 (346)](rebellion.md#rebeli14) |

**Inbound from**
- [Rebel I 12 (344)](rebellion.md#rebeli12) — `OnSuccess`

- **id**: `rebellion#RebelI13`
- **html**: [`rebellion.html#RebelI13`](../html/rebellion.html#RebelI13)

---

<a id="RebelI14"></a>
<a id="rebeli14"></a>
### [mission] mïsn/crön **346** — Rebel I 14 (346): Warn Wild Geese

← prev (doc): [Rebel I 13 (345)](rebellion.md#rebeli13) | next (doc): [Rebel I 15 (347)](rebellion.md#rebeli15) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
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
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b138) & !b139` | — |
| `OnSuccess` | `b139` | [Rebel I 15 (347)](rebellion.md#rebeli15) |

**Inbound from**
- [Rebel I 13 (345)](rebellion.md#rebeli13) — `OnSuccess`

- **id**: `rebellion#RebelI14`
- **html**: [`rebellion.html#RebelI14`](../html/rebellion.html#RebelI14)

---

<a id="RebelI15"></a>
<a id="rebeli15"></a>
### [mission] mïsn/crön **347** — Rebel I 15 (347): Warn Heraan House

← prev (doc): [Rebel I 14 (346)](rebellion.md#rebeli14) | next (doc): [Rebel I 16 (348)](rebellion.md#rebeli16) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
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
| Pay Value | 0 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b139) & !b140` | — |
| `OnAccept` | `b175` | — |
| `OnSuccess` | `b140` | [Rebel I 16 (348)](rebellion.md#rebeli16) |
| `OnAbort` | `!b175` | — |

**Inbound from**
- [Rebel I 14 (346)](rebellion.md#rebeli14) — `OnSuccess`

- **id**: `rebellion#RebelI15`
- **html**: [`rebellion.html#RebelI15`](../html/rebellion.html#RebelI15)

---

<a id="RebelI16"></a>
<a id="rebeli16"></a>
### [mission] mïsn/crön **348** — Rebel I 16 (348): Warn Dechtakars

← prev (doc): [Rebel I 15 (347)](rebellion.md#rebeli15) | next (doc): [Rebel I 17 (349)](rebellion.md#rebeli17) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Rimerta (335) in Pimen (312) |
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
| Pay Value | 0 |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b140) & !b141` | — |
| `OnSuccess` | `b141` | [Rebel I 17 (349)](rebellion.md#rebeli17) |

**Inbound from**
- [Rebel I 15 (347)](rebellion.md#rebeli15) — `OnSuccess`

- **id**: `rebellion#RebelI16`
- **html**: [`rebellion.html#RebelI16`](../html/rebellion.html#RebelI16)

---

<a id="RebelI17"></a>
<a id="rebeli17"></a>
### [mission] mïsn/crön **349** — Rebel I 17 (349): Return to Rebel II

← prev (doc): [Rebel I 16 (348)](rebellion.md#rebeli16) | next (doc): [Rebel I 18 (350)](rebellion.md#rebeli18) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | New Ireland (139) in Tuatha (185) |
| Return to | Rebel II (421) in Koria (483) |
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
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b141) & !b142` | — |
| `OnSuccess` | `b142 !b175` | [Rebel I 18 (350)](rebellion.md#rebeli18) |

**Inbound from**
- [Rebel I 16 (348)](rebellion.md#rebeli16) — `OnSuccess`

- **id**: `rebellion#RebelI17`
- **html**: [`rebellion.html#RebelI17`](../html/rebellion.html#RebelI17)

---

<a id="RebelI18"></a>
<a id="rebeli18"></a>
### [mission] mïsn/crön **350** — Rebel I 18 (350): Capture Commander Krane

← prev (doc): [Rebel I 17 (349)](rebellion.md#rebeli17) | next (doc): [Rebel I 19 (351)](rebellion.md#rebeli19) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Wolf 359 (162) |
| Ship Goal | Board |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b142) & !b143` | — |
| `OnSuccess` | `b143` | [Rebel I 19 (351)](rebellion.md#rebeli19) |

**Inbound from**
- [Rebel I 17 (349)](rebellion.md#rebeli17) — `OnSuccess`

- **id**: `rebellion#RebelI18`
- **html**: [`rebellion.html#RebelI18`](../html/rebellion.html#RebelI18)

---

<a id="RebelI19"></a>
<a id="rebeli19"></a>
### [mission] mïsn/crön **351** — Rebel I 19 (351): Collect Polaris Telepaths

← prev (doc): [Rebel I 18 (350)](rebellion.md#rebeli18) | next (doc): [Rebel I 20 (352)](rebellion.md#rebeli20) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Mu'ar Haro (267) in Mu'hari (245) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b143) & !b144` | — |
| `OnSuccess` | `b144` | [Rebel I 20 (352)](rebellion.md#rebeli20) |

**Inbound from**
- [Rebel I 18 (350)](rebellion.md#rebeli18) — `OnSuccess`

- **id**: `rebellion#RebelI19`
- **html**: [`rebellion.html#RebelI19`](../html/rebellion.html#RebelI19)

---

<a id="RebelI20"></a>
<a id="rebeli20"></a>
### [mission] mïsn/crön **352** — Rebel I 20 (352): Bring Krane to Trial

← prev (doc): [Rebel I 19 (351)](rebellion.md#rebeli19) | next (doc): [Rebel I 21 (353)](rebellion.md#rebeli21) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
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
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b144) & !b145` | — |
| `OnSuccess` | `b145 b330` | [Rebel I 21 (353)](rebellion.md#rebeli21) |

**Inbound from**
- [Rebel I 19 (351)](rebellion.md#rebeli19) — `OnSuccess`

- **id**: `rebellion#RebelI20`
- **html**: [`rebellion.html#RebelI20`](../html/rebellion.html#RebelI20)

---

<a id="RebelI21"></a>
<a id="rebeli21"></a>
### [mission] mïsn/crön **353** — Rebel I 21 (353): Fetch Rebel Leaders

← prev (doc): [Rebel I 20 (352)](rebellion.md#rebeli20) | next (doc): [Rebel I 22 (354)](rebellion.md#rebeli22) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Rebel I (419) in Evlei (468) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Auroran Empire (129) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b145) & !b146` | — |
| `OnSuccess` | `b146 b331 b8908` | [Rebel I 22 (354)](rebellion.md#rebeli22) |

**Inbound from**
- [Rebel I 20 (352)](rebellion.md#rebeli20) — `OnSuccess`

- **id**: `rebellion#RebelI21`
- **html**: [`rebellion.html#RebelI21`](../html/rebellion.html#RebelI21)

---

<a id="RebelI22"></a>
<a id="rebeli22"></a>
### [mission] mïsn/crön **354** — Rebel I 22 (354): Take Polaris Home

← prev (doc): [Rebel I 21 (353)](rebellion.md#rebeli21) | next (doc): [Rebel Track II](rebellion.md#rebeltrackii) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Mu'ar Haro (267) in Mu'hari (245) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Polaris (130) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |
| Notes | Final Rebel mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b146) & !b147` | — |
| `OnSuccess` | `b147 b148 b332 b333 b334 b613 b9995 b9500 M472 Q25048` | — |

**Inbound from**
- [Rebel I 21 (353)](rebellion.md#rebeli21) — `OnSuccess`

- **id**: `rebellion#RebelI22`
- **html**: [`rebellion.html#RebelI22`](../html/rebellion.html#RebelI22)

---

<a id="RebelTrackII"></a>
<a id="rebeltrackii"></a>
### [other] Rebel Track II

← prev (doc): [Rebel I 22 (354)](rebellion.md#rebeli22) | next (doc): [Rebel II 8 (401)](rebellion.md#rebelii8) →

**Inbound from**
- [Rebel 7 (339)](rebellion.md#rebel7) — `OnFailure`

- **id**: `rebellion#RebelTrackII`
- **html**: [`rebellion.html#RebelTrackII`](../html/rebellion.html#RebelTrackII)

---

<a id="RebelII8"></a>
<a id="rebelii8"></a>
### [mission] mïsn/crön **401** — Rebel II 8 (401): Return Empty Handed

← prev (doc): [Rebel Track II](rebellion.md#rebeltrackii) | next (doc): [mïsn 221](rebellion.md#resid-221-generic_misn_delay_cron-pos76679) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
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
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b199 & !b502` | — |
| `OnSuccess` | `b198 b502 b6666` | [Rebel II 9 (400)](rebellion.md#rebelii9) |

- **id**: `rebellion#RebelII8`
- **html**: [`rebellion.html#RebelII8`](../html/rebellion.html#RebelII8)

---

<a id="resid-221-Generic_misn_delay_cron-pos76679"></a>
<a id="resid-221-generic_misn_delay_cron-pos76679"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Rebel II 8 (401)](rebellion.md#rebelii8) | next (doc): [Rebel II 9 (400)](rebellion.md#rebelii9) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `rebellion#resid-221-Generic_misn_delay_cron@pos76679`

---

<a id="RebelII9"></a>
<a id="rebelii9"></a>
### [mission] mïsn/crön **400** — Rebel II 9 (400): Scout Aurora

← prev (doc): [mïsn 221](rebellion.md#resid-221-generic_misn_delay_cron-pos76679) | next (doc): [Rebel II 10 (399)](rebellion.md#rebelii10) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Aurora (315) |
| Ship Goal | Observe |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b198 & !(b197 \| b6666)` | — |
| `OnSuccess` | `b197` | [Rebel II 10 (399)](rebellion.md#rebelii10) |
| `OnShipDone` | `Q25058` | — |

**Inbound from**
- [Rebel II 8 (401)](rebellion.md#rebelii8) — `OnSuccess`

- **id**: `rebellion#RebelII9`
- **html**: [`rebellion.html#RebelII9`](../html/rebellion.html#RebelII9)

---

<a id="RebelII10"></a>
<a id="rebelii10"></a>
### [mission] mïsn/crön **399** — Rebel II 10 (399): Scout Moash

← prev (doc): [Rebel II 9 (400)](rebellion.md#rebelii9) | next (doc): [Rebel II 11 (398)](rebellion.md#rebelii11) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Moash (380) in Moash (366) |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 90% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b197 & !b196` | — |
| `OnSuccess` | `b196` | [Rebel II 11 (398)](rebellion.md#rebelii11) |

**Inbound from**
- [Rebel II 9 (400)](rebellion.md#rebelii9) — `OnSuccess`

- **id**: `rebellion#RebelII10`
- **html**: [`rebellion.html#RebelII10`](../html/rebellion.html#RebelII10)

---

<a id="RebelII11"></a>
<a id="rebelii11"></a>
### [mission] mïsn/crön **398** — Rebel II 11 (398): Check Out Roughnecks

← prev (doc): [Rebel II 10 (399)](rebellion.md#rebelii10) | next (doc): [Rebel II 12 (397)](rebellion.md#rebelii12) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Spacedock V (150) in Nesre Secundus (133) |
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
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b196 & !b195` | — |
| `OnSuccess` | `b195 b6031` | [Rebel II 12 (397)](rebellion.md#rebelii12) |

**Inbound from**
- [Rebel II 10 (399)](rebellion.md#rebelii10) — `OnSuccess`

- **id**: `rebellion#RebelII11`
- **html**: [`rebellion.html#RebelII11`](../html/rebellion.html#RebelII11)

---

<a id="RebelII12"></a>
<a id="rebelii12"></a>
### [mission] mïsn/crön **397** — Rebel II 12 (397): Warn Heraan House

← prev (doc): [Rebel II 11 (398)](rebellion.md#rebelii11) | next (doc): [Rebel II 13 (396)](rebellion.md#rebelii13) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | Heraan (360) in Heraan (344) |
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
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b195 & !b194` | — |
| `OnSuccess` | `b194` | [Rebel II 13 (396)](rebellion.md#rebelii13) |

**Inbound from**
- [Rebel II 11 (398)](rebellion.md#rebelii11) — `OnSuccess`

- **id**: `rebellion#RebelII12`
- **html**: [`rebellion.html#RebelII12`](../html/rebellion.html#RebelII12)

---

<a id="RebelII13"></a>
<a id="rebelii13"></a>
### [mission] mïsn/crön **396** — Rebel II 13 (396): Attack Moash House

← prev (doc): [Rebel II 12 (397)](rebellion.md#rebelii12) | next (doc): [Rebel II 14 (395)](rebellion.md#rebelii14) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | New Ireland (139) in Tuatha (185) |
| Return to | Moash (380) in Moash (366) |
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
| Pay Value | 0 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 15 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b194 & !b193` | — |
| `OnAccept` | `b175` | — |
| `OnSuccess` | `b193` | [Rebel II 14 (395)](rebellion.md#rebelii14) |
| `OnAbort` | `!b175` | — |

**Inbound from**
- [Rebel II 12 (397)](rebellion.md#rebelii12) — `OnSuccess`

- **id**: `rebellion#RebelII13`
- **html**: [`rebellion.html#RebelII13`](../html/rebellion.html#RebelII13)

---

<a id="RebelII14"></a>
<a id="rebelii14"></a>
### [mission] mïsn/crön **395** — Rebel II 14 (395): Drop by Heraan House

← prev (doc): [Rebel II 13 (396)](rebellion.md#rebelii13) | next (doc): [Rebel II 15 (394)](rebellion.md#rebelii15) →

| Field | Value |
|---|---|
| Available from | Moash (380) in Moash (366) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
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
| Pay Value | 0 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 10 |
| Notes | Unregistered cutoff. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b193) & !b192` | — |
| `OnSuccess` | `b192 b44` | [Rebel II 15 (394)](rebellion.md#rebelii15) |

**Inbound from**
- [Rebel II 13 (396)](rebellion.md#rebelii13) — `OnSuccess`

- **id**: `rebellion#RebelII14`
- **html**: [`rebellion.html#RebelII14`](../html/rebellion.html#RebelII14)

---

<a id="RebelII15"></a>
<a id="rebelii15"></a>
### [mission] mïsn/crön **394** — Rebel II 15 (394): Rescue Raczak

← prev (doc): [Rebel II 14 (395)](rebellion.md#rebelii14) | next (doc): [Rebel II 16 (393)](rebellion.md#rebelii16) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Heraan Astra (346) |
| Ship Goal | Board |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b192) & !b191` | — |
| `OnSuccess` | `b191` | [Rebel II 16 (393)](rebellion.md#rebelii16) |

**Inbound from**
- [Rebel II 14 (395)](rebellion.md#rebelii14) — `OnSuccess`

- **id**: `rebellion#RebelII15`
- **html**: [`rebellion.html#RebelII15`](../html/rebellion.html#RebelII15)

---

<a id="RebelII16"></a>
<a id="rebelii16"></a>
### [mission] mïsn/crön **393** — Rebel II 16 (393): Take People Home

← prev (doc): [Rebel II 15 (394)](rebellion.md#rebelii15) | next (doc): [Rebel II 17 (392)](rebellion.md#rebelii17) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | Spacedock V (150) in Nesre Secundus (133) |
| Return to | New Ireland (139) in Tuatha (185) |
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
| Pay Value | 0 |
| Comp Govt. | Roughnecks (152) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b191) & !b190` | — |
| `OnSuccess` | `b190` | [Rebel II 17 (392)](rebellion.md#rebelii17) |

**Inbound from**
- [Rebel II 15 (394)](rebellion.md#rebelii15) — `OnSuccess`

- **id**: `rebellion#RebelII16`
- **html**: [`rebellion.html#RebelII16`](../html/rebellion.html#RebelII16)

---

<a id="RebelII17"></a>
<a id="rebelii17"></a>
### [mission] mïsn/crön **392** — Rebel II 17 (392): Return to Rebel II

← prev (doc): [Rebel II 16 (393)](rebellion.md#rebelii16) | next (doc): [mïsn 221](rebellion.md#resid-221-generic_misn_delay_cron-pos93693) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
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
| Pay Type | Credits |
| Pay Value | 250,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b190) & !b189` | — |
| `OnAccept` | `!b175` | — |
| `OnSuccess` | `b189 b6666` | [Rebel II 18 (391)](rebellion.md#rebelii18) |
| `OnAbort` | `b175` | — |

**Inbound from**
- [Rebel II 16 (393)](rebellion.md#rebelii16) — `OnSuccess`

- **id**: `rebellion#RebelII17`
- **html**: [`rebellion.html#RebelII17`](../html/rebellion.html#RebelII17)

---

<a id="resid-221-Generic_misn_delay_cron-pos93693"></a>
<a id="resid-221-generic_misn_delay_cron-pos93693"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Rebel II 17 (392)](rebellion.md#rebelii17) | next (doc): [Rebel II 18 (391)](rebellion.md#rebelii18) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `rebellion#resid-221-Generic_misn_delay_cron@pos93693`

---

<a id="RebelII18"></a>
<a id="rebelii18"></a>
### [mission] mïsn/crön **391** — Rebel II 18 (391): Defend Rebel II

← prev (doc): [mïsn 221](rebellion.md#resid-221-generic_misn_delay_cron-pos93693) | next (doc): [Rebel II 18a (390)](rebellion.md#rebelii18a) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Koria (483) |
| Ship Goal | Chase off |
| Location | Main Spaceport |
| Random | 20% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b189) & !(b188 \| b6666)` | — |
| `OnSuccess` | `b188` | [Rebel II 19 (389)](rebellion.md#rebelii19) |

**Inbound from**
- [Rebel II 17 (392)](rebellion.md#rebelii17) — `OnSuccess`

- **id**: `rebellion#RebelII18`
- **html**: [`rebellion.html#RebelII18`](../html/rebellion.html#RebelII18)

---

<a id="RebelII18a"></a>
<a id="rebelii18a"></a>
### [mission] mïsn/crön **390** — Rebel II 18a (390): Defend Rebel II

← prev (doc): [Rebel II 18 (391)](rebellion.md#rebelii18) | next (doc): [Rebel II 19 (389)](rebellion.md#rebelii19) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Koria (483) |
| Ship Goal | Chase off |
| Location | Bar |
| Random | 25% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b188)` | — |

- **id**: `rebellion#RebelII18a`
- **html**: [`rebellion.html#RebelII18a`](../html/rebellion.html#RebelII18a)

---

<a id="RebelII19"></a>
<a id="rebelii19"></a>
### [mission] mïsn/crön **389** — Rebel II 19 (389): Talk to Vell-os

← prev (doc): [Rebel II 18a (390)](rebellion.md#rebelii18a) | next (doc): [Rebel II 20 (388)](rebellion.md#rebelii20) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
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
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b188) & !b187` | — |
| `OnSuccess` | `b187` | [Rebel II 20 (388)](rebellion.md#rebelii20) |

**Inbound from**
- [Rebel II 18 (391)](rebellion.md#rebelii18) — `OnSuccess`

- **id**: `rebellion#RebelII19`
- **html**: [`rebellion.html#RebelII19`](../html/rebellion.html#RebelII19)

---

<a id="RebelII20"></a>
<a id="rebelii20"></a>
### [mission] mïsn/crön **388** — Rebel II 20 (388): Talk With Vell-os

← prev (doc): [Rebel II 19 (389)](rebellion.md#rebelii19) | next (doc): [Rebel II 21 (387)](rebellion.md#rebelii21) →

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
| Pay Type | Credits |
| Pay Value | 50,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b187) & !b186` | — |
| `OnSuccess` | `b186` | [Rebel II 21 (387)](rebellion.md#rebelii21) |

**Inbound from**
- [Rebel II 19 (389)](rebellion.md#rebelii19) — `OnSuccess`

- **id**: `rebellion#RebelII20`
- **html**: [`rebellion.html#RebelII20`](../html/rebellion.html#RebelII20)

---

<a id="RebelII21"></a>
<a id="rebelii21"></a>
### [mission] mïsn/crön **387** — Rebel II 21 (387): Talk to Polaris

← prev (doc): [Rebel II 20 (388)](rebellion.md#rebelii20) | next (doc): [Rebel II 22 (386)](rebellion.md#rebelii22) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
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
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b186) & !b185` | — |
| `OnSuccess` | `b185` | [Rebel II 22 (386)](rebellion.md#rebelii22) |

**Inbound from**
- [Rebel II 20 (388)](rebellion.md#rebelii20) — `OnSuccess`

- **id**: `rebellion#RebelII21`
- **html**: [`rebellion.html#RebelII21`](../html/rebellion.html#RebelII21)

---

<a id="RebelII22"></a>
<a id="rebelii22"></a>
### [mission] mïsn/crön **386** — Rebel II 22 (386): Observe Polaris Experiment

← prev (doc): [Rebel II 21 (387)](rebellion.md#rebelii21) | next (doc): [Rebel II 23 (385)](rebellion.md#rebelii23) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
| Travel to | N/A |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b185) & !b184` | — |
| `OnSuccess` | `b184` | [Rebel II 23 (385)](rebellion.md#rebelii23) |

**Inbound from**
- [Rebel II 21 (387)](rebellion.md#rebelii21) — `OnSuccess`

- **id**: `rebellion#RebelII22`
- **html**: [`rebellion.html#RebelII22`](../html/rebellion.html#RebelII22)

---

<a id="RebelII23"></a>
<a id="rebelii23"></a>
### [mission] mïsn/crön **385** — Rebel II 23 (385): Capture Vell-os

← prev (doc): [Rebel II 22 (386)](rebellion.md#rebelii22) | next (doc): [Rebel II 24 (384)](rebellion.md#rebelii24) →

| Field | Value |
|---|---|
| Available from | Ver'a Se (270) in Ver'roqi (246) |
| Travel to | Earth (128) in Sol (130) |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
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
| Pay Value | 0 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b184) & !b183` | — |
| `OnSuccess` | `b183` | [Rebel II 24 (384)](rebellion.md#rebelii24) |

**Inbound from**
- [Rebel II 22 (386)](rebellion.md#rebelii22) — `OnSuccess`

- **id**: `rebellion#RebelII23`
- **html**: [`rebellion.html#RebelII23`](../html/rebellion.html#RebelII23)

---

<a id="RebelII24"></a>
<a id="rebelii24"></a>
### [mission] mïsn/crön **384** — Rebel II 24 (384): Capture Commander Krane

← prev (doc): [Rebel II 23 (385)](rebellion.md#rebelii23) | next (doc): [Rebel II 25 (383)](rebellion.md#rebelii25) →

| Field | Value |
|---|---|
| Available from | Ver'a Se (270) in Ver'roqi (246) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Wolf 359 (162) |
| Ship Goal | Board |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 250,000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b183) & !b182` | — |
| `OnSuccess` | `b182` | [Rebel II 25 (383)](rebellion.md#rebelii25) |

**Inbound from**
- [Rebel II 23 (385)](rebellion.md#rebelii23) — `OnSuccess`

- **id**: `rebellion#RebelII24`
- **html**: [`rebellion.html#RebelII24`](../html/rebellion.html#RebelII24)

---

<a id="RebelII25"></a>
<a id="rebelii25"></a>
### [mission] mïsn/crön **383** — Rebel II 25 (383): Bring Krane to Trial

← prev (doc): [Rebel II 24 (384)](rebellion.md#rebelii24) | next (doc): [Rebel II 26 (382)](rebellion.md#rebelii26) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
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
| Pay Type | Clean Record |
| Pay Value | Polaris (130) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b182) & !b181` | — |
| `OnSuccess` | `b181 b330` | [Rebel II 26 (382)](rebellion.md#rebelii26) |

**Inbound from**
- [Rebel II 24 (384)](rebellion.md#rebelii24) — `OnSuccess`

- **id**: `rebellion#RebelII25`
- **html**: [`rebellion.html#RebelII25`](../html/rebellion.html#RebelII25)

---

<a id="RebelII26"></a>
<a id="rebelii26"></a>
### [mission] mïsn/crön **382** — Rebel II 26 (382): Fetch Rebel Leaders

← prev (doc): [Rebel II 25 (383)](rebellion.md#rebelii25) | next (doc): [Rebel II 27 (381)](rebellion.md#rebelii27) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | Rebel I (419) in Evlei (468) |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Auroran Empire (129) |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b181) & !b180` | — |
| `OnSuccess` | `b180 b331 b8908` | [Rebel II 27 (381)](rebellion.md#rebelii27) |

**Inbound from**
- [Rebel II 25 (383)](rebellion.md#rebelii25) — `OnSuccess`

- **id**: `rebellion#RebelII26`
- **html**: [`rebellion.html#RebelII26`](../html/rebellion.html#RebelII26)

---

<a id="RebelII27"></a>
<a id="rebelii27"></a>
### [mission] mïsn/crön **381** — Rebel II 27 (381): Take Mu'Randa Home

← prev (doc): [Rebel II 26 (382)](rebellion.md#rebelii26)

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Mu'ar Haro (267) in Mu'hari (245) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |
| Notes | Final Rebel mission. ="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/ |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b180) & !b147` | — |
| `OnSuccess` | `b147 b148 b332 b333 b334 b613 b9995 b9500 M472 Q25048` | — |

**Inbound from**
- [Rebel II 26 (382)](rebellion.md#rebelii26) — `OnSuccess`

- **id**: `rebellion#RebelII27`
- **html**: [`rebellion.html#RebelII27`](../html/rebellion.html#RebelII27)

---
