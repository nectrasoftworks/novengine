# Polaris Walkthrough

**Kind**: major  
**Source HTML**: [`html/polaris.html`](../html/polaris.html)  
**Nodes**: 84  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `150` [Polaris 1 (150): Transport Mu'Randa](#polaris1) → [Polaris 2 (151)](polaris.md#polaris2)
2. [mission] `782` [Polaris 1 (782): Transport Mu'Randa](#polaris1fromvellos) → [Polaris 2 (151)](polaris.md#polaris2)
3. [mission] `151` [Polaris 2 (151): Take Mu'Randa to Sol](#polaris2) → [Polaris 3 (152)](polaris.md#polaris3)
4. [mission] `152` [Polaris 3 (152): See Vell-os Remain](#polaris3) → [Polaris 4a (153)](polaris.md#polaris4a)
5. [mission] `153` [Polaris 4a (153): Pick up Bis Andreya](#polaris4a) → [Polaris 4b (717)](polaris.md#polaris4b)
6. [mission] `717` [Polaris 4b (717): Take Bis Andreya to Nil'a Mjolnir](#polaris4b) → [Polaris 5 (154)](polaris.md#polaris5)
7. [link_mission] `836` [Polaris Link (836): Find Mu'ar Haro](#polarislink836)
8. [mission] `154` [Polaris 5 (154): Go to P'ar Aed](#polaris5)
9. [mission] `155` [Polaris 6a (155): Take Sample](#polaris6a) → [Polaris 7a (156)](polaris.md#polaris7a)
10. [mission] `601` [Polaris 6b (601): Observe Wraith](#polaris6b) → [Polaris 7b (602)](polaris.md#polaris7b)
11. [mission] `156` [Polaris 7a (156): Explore Wraith Space](#polaris7a) → [Polaris ActionMan 1 (843)](polaris.md#polarisam1)
12. [mission] `602` [Polaris 7b (602): Take P'Jeena to Ver'a Se](#polaris7b) → [Polaris 8b (603)](polaris.md#polaris8b)
13. [link_mission] `837` [Polaris Link (837): Drop By P'ar Aed Bar](#polarislink837)
14. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos37073)
15. [mission] `603` [Polaris 8b (603): Observe Cloak-Ship](#polaris8b) → [Polaris ActionMan 1 (843)](polaris.md#polarisam1)
16. [mission] `843` [Polaris ActionMan 1 (843): ATTN:](#polarisam1) → [Polaris ActionMan 2 (844)](polaris.md#polarisam2)
17. [cron] `137` [Polaris Cloaking Device v1.0 cron (137)](#resid-137-polaris_cloaking_device_v1_0_c)
18. [mission] `598` [Polaris Spinoff 1 (598): Make fast-jumping available](#polarisso1)
19. [mission] `599` [Polaris Spinoff 2 (599): Return to Ver'a Se](#polarisso2)
20. [mission] `844` [Polaris ActionMan 2 (844): Defend Nil'a Mjolnir](#polarisam2) → [Polaris 8a (157)](polaris.md#polaris8a)
21. [mission] `845` [Polaris ActionMan 2a (845): Defend Nil'a Mjolnir](#polarisam2a)
22. [mission] `157` [Polaris 8a (157): Broadcast Message](#polaris8a) → [Polaris 9a (158)](polaris.md#polaris9a)
23. [link_mission] `838` [Polaris Link (838): Drop By Tre'ar Erma Bar](#polarislink838)
24. [mission] `158` [Polaris 9a (158): Watch Wraith Talks](#polaris9a) → [Polaris 10a (159)](polaris.md#polaris10a)
25. [mission] `159` [Polaris 10a (159): Return From Talks](#polaris10a) → [Polaris 11a (160)](polaris.md#polaris11a)
26. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos64192)
27. [node] `753` [Polaris 8bi (753): Return to Ver'a Se](#polaris8bi)
28. [mission] `604` [Polaris 9b (604): Observe Cloak-Ship](#polaris9b) → [Polaris 11a (160)](polaris.md#polaris11a)
29. [cron] `139` [Polaris Recombination cron (139)](#resid-139-polaris_recombination_cron)
30. [mission] `160` [Polaris 11a (160): Scout Wraith Space](#polaris11a) → [Polaris 11b (600)](polaris.md#polaris11b)
31. [mission] `600` [Polaris 11b (600): Scout Wraith Space](#polaris11b) → [Polaris 12 (161)](polaris.md#polaris12)
32. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos75420)
33. [mission] `161` [Polaris 12 (161): Meet With Rebels](#polaris12) → [Polaris 13 (162)](polaris.md#polaris13)
34. [mission] `162` [Polaris 13 (162): Return to Kel'ar Iy](#polaris13) → [Polaris 14 (163)](polaris.md#polaris14)
35. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos81709)
36. [mission] `163` [Polaris 14 (163): Take Mu'Hari to Port Kane](#polaris14) → [Polaris 15 (164)](polaris.md#polaris15)
37. [mission] `164` [Polaris 15 (164): Return With Message](#polaris15) → [Polaris 16 (165)](polaris.md#polaris16)
38. [mission] `165` [Polaris 16 (165): ATTN: Ory'hara](#polaris16) → [Polaris 17 (166)](polaris.md#polaris17)
39. [mission] `166` [Polaris 17 (166): ATTN: Ory'hara](#polaris17) → [Polaris 18 (167)](polaris.md#polaris18)
40. [mission] `167` [Polaris 18 (167): ATTN: Ory'hara](#polaris18) → [Polaris 19 (168)](polaris.md#polaris19)
41. [mission] `168` [Polaris 19 (168): Eamon's Answer](#polaris19) → [Polaris ActionMan 3 (846)](polaris.md#polarisam3)
42. [mission] `846` [Polaris ActionMan 3 (846): ATTN: Ory'hara](#polarisam3) → [Polaris ActionMan 4 (847)](polaris.md#polarisam4)
43. [mission] `847` [Polaris ActionMan 4 (847): Try to Get Back to Nil'a Ya](#polarisam4) → [Polaris 20 (169)](polaris.md#polaris20)
44. [mission] `169` [Polaris 20 (169): ATTN:Ory'hara](#polaris20) → [Polaris 21 (170)](polaris.md#polaris21)
45. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos105153)
46. [mission] `170` [Polaris 21 (170): Open Rebel Talks](#polaris21) → [Polaris 22 (171)](polaris.md#polaris22)
47. [mission] `171` [Polaris 22 (171): Return With Rebel Ambassador](#polaris22) → [Polaris 23 (172)](polaris.md#polaris23)
48. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos111423)
49. [mission] `172` [Polaris 23 (172): Head to Nil'ar Kemorya](#polaris23) → [Polaris 30 (873)](polaris.md#polaris30)
50. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos114807)
51. [mission] `179` [Polaris 30 (179): Consult Vell-os](#polaris30) → [Polaris 31 (180)](polaris.md#polaris31)
52. [mission] `873` [Polaris 30 (873): Consult Vell-os](#polaris30) → [Polaris 31 (180)](polaris.md#polaris31)
53. [mission] `180` [Polaris 31 (180): Return to P'ar Aed](#polaris31) → [Polaris 24 (173)](polaris.md#polaris24)
54. [mission] `173` [Polaris 24 (173): Defend Polaris Space](#polaris24) → [Polaris 25 (174)](polaris.md#polaris25)
55. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos127103)
56. [mission] `174` [Polaris 25 (174): Defend Polaris Space](#polaris25) → [Polaris 26 (175)](polaris.md#polaris26)
57. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos130131)
58. [mission] `175` [Polaris 26 (175): Scout Auroran Space](#polaris26) → [Polaris 27 (176)](polaris.md#polaris27)
59. [mission] `176` [Polaris 27 (176): Meet With Rimertans](#polaris27) → [Polaris 28 (177)](polaris.md#polaris28)
60. [mission] `177` [Polaris 28 (177): Meet With Heraan House](#polaris28) → [Polaris 29 (178)](polaris.md#polaris29)
61. [mission] `178` [Polaris 29 (178): Return To Mu'ar Haro](#polaris29) → [Polaris 32 (181)](polaris.md#polaris32)
62. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos142309)
63. [mission] `181` [Polaris 32 (181): Find Vellos](#polaris32) → [Polaris 33 (182)](polaris.md#polaris33)
64. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos145543)
65. [mission] `182` [Polaris 33 (182): Observe Experiment](#polaris33) → [Polaris 34 (183)](polaris.md#polaris34)
66. [mission] `183` [Polaris 34 (183): Capture Vell-os](#polaris34) → [Polaris 35 (184)](polaris.md#polaris35)
67. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos151802)
68. [mission] `184` [Polaris 35 (184): Pass on Info](#polaris35) → [Polaris 36 (185)](polaris.md#polaris36)
69. [mission] `185` [Polaris 36 (185): Alert Rimertans](#polaris36) → [Polaris 37 (186)](polaris.md#polaris37)
70. [mission] `186` [Polaris 37 (186): Observe Bureau](#polaris37) → [Polaris 38 (187)](polaris.md#polaris38)
71. [mission] `187` [Polaris 38 (187): Meet the Ruling Council](#polaris38) → [Polaris 39 (188)](polaris.md#polaris39)
72. [mission] `188` [Polaris 39 (188): Return to Kel'ar Iy](#polaris39) → [Polaris 40 (189)](polaris.md#polaris40)
73. [cron] `221` [Generic misn delay cron (221)](#resid-221-generic_misn_delay_cron-pos166546)
74. [mission] `189` [Polaris 40 (189): Find Krypt-tokh](#polaris40) → [Polaris 41 (190)](polaris.md#polaris41)
75. [link_mission] `839` [Polaris Link (839): Head Back to Mu'ar Haro](#polarislink839)
76. [mission] `190` [Polaris 41 (190): Ferry Mu'Randa](#polaris41) → [Polaris 42 (191)](polaris.md#polaris42)
77. [mission] `191` [Polaris 42 (191): Travel to Ar'Za Iusia](#polaris42) → [Polaris 43a (192)](polaris.md#polaris43a)
78. [mission] `192` [Polaris 43a (192): Head to Port Kane](#polaris43a) → [Polaris 44a (882)](polaris.md#polaris44a)
79. [mission] `888` [Polaris 43b (888): Head to Neilha Memorial Station](#polaris43b) → [Polaris 44b (889)](polaris.md#polaris44b)
80. [mission] `882` [Polaris 44a (882): Head to Earth](#polaris44a) → [Polaris 45a (885)](polaris.md#polaris45a)
81. [mission] `885` [Polaris 45a (885): Head to Aurora](#polaris45a) → [Polaris 46 (887)](polaris.md#polaris46)
82. [mission] `889` [Polaris 44b (889): Head to Aurora](#polaris44b) → [Polaris 45b (893)](polaris.md#polaris45b)
83. [mission] `893` [Polaris 45b (893): Head to Earth](#polaris45b) → [Polaris 46 (887)](polaris.md#polaris46)
84. [mission] `887` [Polaris 46 (887): Return to Ar'Za Iusia](#polaris46)

## Nodes

<a id="Polaris1"></a>
<a id="polaris1"></a>
### [mission] mïsn/crön **150** — Polaris 1 (150): Transport Mu'Randa

next (doc): [Polaris 1 (782)](polaris.md#polaris1fromvellos) →

| Field | Value |
|---|---|
| Available from | Random Auroran Empire Gövt (129) Spöb |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!(b275 \| b512) & !((b511 \| b515) \| b6666)` | — |
| `OnAccept` | `b511` | — |
| `OnRefuse` | `b6666` | — |
| `OnSuccess` | `b275 b515 b518` | [Polaris 2 (151)](polaris.md#polaris2) |
| `OnFailure` | `!b511` | — |
| `OnAbort` | `!b511` | — |

- **id**: `polaris#Polaris1`
- **html**: [`polaris.html#Polaris1`](../html/polaris.html#Polaris1)

---

<a id="Polaris1FromVellos"></a>
<a id="polaris1fromvellos"></a>
### [mission] mïsn/crön **782** — Polaris 1 (782): Transport Mu'Randa

← prev (doc): [Polaris 1 (150)](polaris.md#polaris1) | next (doc): [Polaris 2 (151)](polaris.md#polaris2) →

| Field | Value |
|---|---|
| Available from | Random Auroran Empire Gövt (129) Spöb |
| Travel to | N/A |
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
| Pay Value | 20000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 1 |
| Notes | From Vell-os refusal. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b4444 & !(b275 \| b512)) & !(b511 \| b515)` | — |
| `OnAccept` | `b511` | — |
| `OnSuccess` | `b275 b515` | [Polaris 2 (151)](polaris.md#polaris2) |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [vellos](vellos.md)

**Inbound from**
- [Vell-os 2 (129)](vellos.md#vellos2) — `OnRefuse`
- [Vell-os 2 (129)](vellos.md#vellos2) — `OnAbort`

- **id**: `polaris#Polaris1FromVellos`
- **html**: [`polaris.html#Polaris1FromVellos`](../html/polaris.html#Polaris1FromVellos)

---

<a id="Polaris2"></a>
<a id="polaris2"></a>
### [mission] mïsn/crön **151** — Polaris 2 (151): Take Mu'Randa to Sol

← prev (doc): [Polaris 1 (782)](polaris.md#polaris1fromvellos) | next (doc): [Polaris 3 (152)](polaris.md#polaris3) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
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
| Pay Value | 20000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b275 & !b276` | — |
| `OnSuccess` | `b276` | [Polaris 3 (152)](polaris.md#polaris3) |

**Inbound from**
- [Polaris 1 (150)](polaris.md#polaris1) — `OnSuccess`
- [Polaris 1 (782)](polaris.md#polaris1fromvellos) — `OnSuccess`

- **id**: `polaris#Polaris2`
- **html**: [`polaris.html#Polaris2`](../html/polaris.html#Polaris2)

---

<a id="Polaris3"></a>
<a id="polaris3"></a>
### [mission] mïsn/crön **152** — Polaris 3 (152): See Vell-os Remain

← prev (doc): [Polaris 2 (151)](polaris.md#polaris2) | next (doc): [Polaris 4a (153)](polaris.md#polaris4a) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | Goliath (217) in South Manchester (198) |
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
| Pay Value | 20000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b276 & !b277` | — |
| `OnSuccess` | `b277` | [Polaris 4a (153)](polaris.md#polaris4a) |

**Inbound from**
- [Polaris 2 (151)](polaris.md#polaris2) — `OnSuccess`

- **id**: `polaris#Polaris3`
- **html**: [`polaris.html#Polaris3`](../html/polaris.html#Polaris3)

---

<a id="Polaris4a"></a>
<a id="polaris4a"></a>
### [mission] mïsn/crön **153** — Polaris 4a (153): Pick up Bis Andreya

← prev (doc): [Polaris 3 (152)](polaris.md#polaris3) | next (doc): [Polaris 4b (717)](polaris.md#polaris4b) →

| Field | Value |
|---|---|
| Available from | Goliath (217) in South Manchester (198) |
| Travel to | N/A |
| Return to | Port Kane (137) in Kania (128) |
| Ship Location | Kania (128) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Nil'kemorya (147) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 15 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b277 & !(b512 \| b5757)` | — |
| `OnSuccess` | `b5757` | [Polaris 4b (717)](polaris.md#polaris4b) |

**Inbound from**
- [Polaris 3 (152)](polaris.md#polaris3) — `OnSuccess`

- **id**: `polaris#Polaris4a`
- **html**: [`polaris.html#Polaris4a`](../html/polaris.html#Polaris4a)

---

<a id="Polaris4b"></a>
<a id="polaris4b"></a>
### [mission] mïsn/crön **717** — Polaris 4b (717): Take Bis Andreya to Nil'a Mjolnir

← prev (doc): [Polaris 4a (153)](polaris.md#polaris4a) | next (doc): [mïsn 836](polaris.md#polarislink836) →

| Field | Value |
|---|---|
| Available from | Port Kane (137) in Kania (128) |
| Travel to | N/A |
| Return to | Nil'a Mjolnir (220) in Mjolnir (206) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5757 & !(b512 \| b278)` | — |
| `OnSuccess` | `b278` | [Polaris 5 (154)](polaris.md#polaris5) |

**Inbound from**
- [Polaris 4a (153)](polaris.md#polaris4a) — `OnSuccess`

- **id**: `polaris#Polaris4b`
- **html**: [`polaris.html#Polaris4b`](../html/polaris.html#Polaris4b)

---

<a id="PolarisLink836"></a>
<a id="polarislink836"></a>
### [link_mission] mïsn/crön **836** — Polaris Link (836): Find Mu'ar Haro

← prev (doc): [Polaris 4b (717)](polaris.md#polaris4b) | next (doc): [Polaris 5 (154)](polaris.md#polaris5) →

| Field | Value |
|---|---|
| Return to | Mu'ar Haro (267) in Mu'hari (245) |

- **id**: `polaris#PolarisLink836`
- **html**: [`polaris.html#PolarisLink836`](../html/polaris.html#PolarisLink836)

---

<a id="Polaris5"></a>
<a id="polaris5"></a>
### [mission] mïsn/crön **154** — Polaris 5 (154): Go to P'ar Aed

← prev (doc): [mïsn 836](polaris.md#polarislink836) | next (doc): [Polaris 6a (155)](polaris.md#polaris6a) →

| Field | Value |
|---|---|
| Available from | Mu'ar Haro (267) in Mu'hari (245) |
| Travel to | N/A |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Wraith (138) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 1 |
| Notes | Successful completion of this mission randomly selects either the 'A' or the 'B' track for the following missions. Only one track can be done per pilot and you cannot cross-over from one to the other in the middle. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b278 & !b315) & !(b279 \| b316)` | — |
| `OnSuccess` | `R(` | — |

**Inbound from**
- [Polaris 4b (717)](polaris.md#polaris4b) — `OnSuccess`

- **id**: `polaris#Polaris5`
- **html**: [`polaris.html#Polaris5`](../html/polaris.html#Polaris5)

---

<a id="Polaris6a"></a>
<a id="polaris6a"></a>
### [mission] mïsn/crön **155** — Polaris 6a (155): Take Sample

← prev (doc): [Polaris 5 (154)](polaris.md#polaris5) | next (doc): [Polaris 6b (601)](polaris.md#polaris6b) →

| Field | Value |
|---|---|
| Available from | P'ar Aed (286) in P'aedt (259) |
| Travel to | N/A |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | Hot'A'Tanius (521) |
| Ship Goal | Board |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 40000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | -1 |
| Notes | Successful completion of this mission initiates a series of cröns which eventually leads to the availability of the Cloaking Organ v1.0 and the Cloaking Organ v1.1. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b279 & !b280` | — |
| `OnSuccess` | `b280` | [Polaris 7a (156)](polaris.md#polaris7a) |

- **id**: `polaris#Polaris6a`
- **html**: [`polaris.html#Polaris6a`](../html/polaris.html#Polaris6a)

---

<a id="Polaris6b"></a>
<a id="polaris6b"></a>
### [mission] mïsn/crön **601** — Polaris 6b (601): Observe Wraith

← prev (doc): [Polaris 6a (155)](polaris.md#polaris6a) | next (doc): [Polaris 7a (156)](polaris.md#polaris7a) →

| Field | Value |
|---|---|
| Available from | P'ar Aed (286) in P'aedt (259) |
| Travel to | N/A |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | Hot'A'Tanius (521) |
| Ship Goal | Observe |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 8 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Wraith (139) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b316 & !(b317 \| b315)` | — |
| `OnSuccess` | `b317` | [Polaris 7b (602)](polaris.md#polaris7b) |
| `OnShipDone` | `Q25075` | — |

- **id**: `polaris#Polaris6b`
- **html**: [`polaris.html#Polaris6b`](../html/polaris.html#Polaris6b)

---

<a id="Polaris7a"></a>
<a id="polaris7a"></a>
### [mission] mïsn/crön **156** — Polaris 7a (156): Explore Wraith Space

← prev (doc): [Polaris 6b (601)](polaris.md#polaris6b) | next (doc): [Polaris 7b (602)](polaris.md#polaris7b) →

| Field | Value |
|---|---|
| Available from | P'ar Aed (286) in P'aedt (259) |
| Travel to | N/A |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | Hel'A'Forius (510) |
| Ship Goal | Observe |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | -1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b280 & !b281` | — |
| `OnSuccess` | `b281` | [Polaris ActionMan 1 (843)](polaris.md#polarisam1) |
| `OnShipDone` | `Q25059` | — |

**Inbound from**
- [Polaris 6a (155)](polaris.md#polaris6a) — `OnSuccess`

- **id**: `polaris#Polaris7a`
- **html**: [`polaris.html#Polaris7a`](../html/polaris.html#Polaris7a)

---

<a id="Polaris7b"></a>
<a id="polaris7b"></a>
### [mission] mïsn/crön **602** — Polaris 7b (602): Take P'Jeena to Ver'a Se

← prev (doc): [Polaris 7a (156)](polaris.md#polaris7a) | next (doc): [mïsn 837](polaris.md#polarislink837) →

| Field | Value |
|---|---|
| Available from | P'ar Aed (286) in P'aedt (259) |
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
| Pay Value | 50000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b317 & !b318` | — |
| `OnSuccess` | `b318 b6666` | [Polaris 8b (603)](polaris.md#polaris8b) |

**Inbound from**
- [Polaris 6b (601)](polaris.md#polaris6b) — `OnSuccess`

- **id**: `polaris#Polaris7b`
- **html**: [`polaris.html#Polaris7b`](../html/polaris.html#Polaris7b)

---

<a id="PolarisLink837"></a>
<a id="polarislink837"></a>
### [link_mission] mïsn/crön **837** — Polaris Link (837): Drop By P'ar Aed Bar

← prev (doc): [Polaris 7b (602)](polaris.md#polaris7b) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos37073) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#PolarisLink837`
- **html**: [`polaris.html#PolarisLink837`](../html/polaris.html#PolarisLink837)

---

<a id="resid-221-Generic_misn_delay_cron-pos37073"></a>
<a id="resid-221-generic_misn_delay_cron-pos37073"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [mïsn 837](polaris.md#polarislink837) | next (doc): [Polaris 8b (603)](polaris.md#polaris8b) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos37073`

---

<a id="Polaris8b"></a>
<a id="polaris8b"></a>
### [mission] mïsn/crön **603** — Polaris 8b (603): Observe Cloak-Ship

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos37073) | next (doc): [Polaris ActionMan 1 (843)](polaris.md#polarisam1) →

| Field | Value |
|---|---|
| Available from | Ver'a Se (270) in Ver'roqi (246) |
| Travel to | N/A |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | Ver'roqi (246) |
| Ship Goal | Observe |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 3 |
| Notes | Successful completion of this mission leads to the availability of the Cloaking Organ v1.0. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b318 & !(b319 \| b6666)` | — |
| `OnSuccess` | `b319` | [Polaris ActionMan 1 (843)](polaris.md#polarisam1) |
| `OnShipDone` | `Q12000` | — |

**Inbound from**
- [Polaris 7b (602)](polaris.md#polaris7b) — `OnSuccess`

- **id**: `polaris#Polaris8b`
- **html**: [`polaris.html#Polaris8b`](../html/polaris.html#Polaris8b)

---

<a id="PolarisAM1"></a>
<a id="polarisam1"></a>
### [mission] mïsn/crön **843** — Polaris ActionMan 1 (843): ATTN:

← prev (doc): [Polaris 8b (603)](polaris.md#polaris8b) | next (doc): [mïsn 137](polaris.md#resid-137-polaris_cloaking_device_v1_0_c) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Nil'a Mjolnir (220) in Mjolnir (206) |
| Ship Location | Kania (128) |
| Ship Goal | Observe |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b281 \| b319) & !b5758` | — |
| `OnSuccess` | `b5758` | [Polaris ActionMan 2 (844)](polaris.md#polarisam2) |
| `OnShipDone` | `Q25062` | — |

**Inbound from**
- [Polaris 7a (156)](polaris.md#polaris7a) — `OnSuccess`
- [Polaris 8b (603)](polaris.md#polaris8b) — `OnSuccess`

- **id**: `polaris#PolarisAM1`
- **html**: [`polaris.html#PolarisAM1`](../html/polaris.html#PolarisAM1)

---

<a id="resid-137-Polaris_Cloaking_Device_v1_0_c"></a>
<a id="resid-137-polaris_cloaking_device_v1_0_c"></a>
### [cron] mïsn/crön **137** — Polaris Cloaking Device v1.0 cron (137)

← prev (doc): [Polaris ActionMan 1 (843)](polaris.md#polarisam1) | next (doc): [Polaris Spinoff 1 (598)](polaris.md#polarisso1) →

| Field | Value |
|---|---|
| Pre-Holdoff | 100 days |
| OnEnd | b320 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `b320` | — |

- **id**: `polaris#resid-137-Polaris_Cloaking_Device_v1_0_c`

---

<a id="PolarisSO1"></a>
<a id="polarisso1"></a>
### [mission] mïsn/crön **598** — Polaris Spinoff 1 (598): Make fast-jumping available

← prev (doc): [mïsn 137](polaris.md#resid-137-polaris_cloaking_device_v1_0_c) | next (doc): [Polaris Spinoff 2 (599)](polaris.md#polarisso2) →

| Field | Value |
|---|---|
| Available from | Ver'a Se (270) in Ver'roqi (246) |
| Travel to | N/A |
| Return to | Port Kane (137) in Kania (128) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 800 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 0 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b320 & !b3721` | — |
| `OnAccept` | `b3721` | [Polaris Spinoff 2 (599)](polaris.md#polarisso2) |
| `OnAbort` | `!b3721` | — |

- **id**: `polaris#PolarisSO1`
- **html**: [`polaris.html#PolarisSO1`](../html/polaris.html#PolarisSO1)

---

<a id="PolarisSO2"></a>
<a id="polarisso2"></a>
### [mission] mïsn/crön **599** — Polaris Spinoff 2 (599): Return to Ver'a Se

← prev (doc): [Polaris Spinoff 1 (598)](polaris.md#polarisso1) | next (doc): [Polaris ActionMan 2 (844)](polaris.md#polarisam2) →

| Field | Value |
|---|---|
| Available from | Port Kane (137) in Kania (128) |
| Travel to | N/A |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 800 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 40000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |
| Notes | Successful completion of this mission initiates a series of cröns which eventually leads to the availability of the Tunneling Organ, Multi-Jump Organ, and Fire-while-cloaked weapons. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b3721 & !b322` | — |
| `OnSuccess` | `b322` | — |

**Inbound from**
- [Polaris Spinoff 1 (598)](polaris.md#polarisso1) — `OnAccept`

- **id**: `polaris#PolarisSO2`
- **html**: [`polaris.html#PolarisSO2`](../html/polaris.html#PolarisSO2)

---

<a id="PolarisAM2"></a>
<a id="polarisam2"></a>
### [mission] mïsn/crön **844** — Polaris ActionMan 2 (844): Defend Nil'a Mjolnir

← prev (doc): [Polaris Spinoff 2 (599)](polaris.md#polarisso2) | next (doc): [Polaris ActionMan 2a (845)](polaris.md#polarisam2a) →

| Field | Value |
|---|---|
| Available from | Nil'a Mjolnir (220) in Mjolnir (206) |
| Travel to | N/A |
| Return to | Nil'a Mjolnir (220) in Mjolnir (206) |
| Ship Location | Initial Sÿst |
| Ship Goal | Chase Off |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5758 & !b5759` | — |
| `OnSuccess` | `b5759` | [Polaris 8a (157)](polaris.md#polaris8a) |
| `OnShipDone` | `Q25063` | — |

**Inbound from**
- [Polaris ActionMan 1 (843)](polaris.md#polarisam1) — `OnSuccess`

- **id**: `polaris#PolarisAM2`
- **html**: [`polaris.html#PolarisAM2`](../html/polaris.html#PolarisAM2)

---

<a id="PolarisAM2a"></a>
<a id="polarisam2a"></a>
### [mission] mïsn/crön **845** — Polaris ActionMan 2a (845): Defend Nil'a Mjolnir

← prev (doc): [Polaris ActionMan 2 (844)](polaris.md#polarisam2) | next (doc): [Polaris 8a (157)](polaris.md#polaris8a) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Nil'a Mjolnir (220) in Mjolnir (206) |
| Ship Location | Return Sÿst |
| Ship Goal | Chase Off |
| Location | Mission Computer |
| Random | 15% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 5 |
| Notes | Repeating mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5759 & !b5760` | — |
| `OnShipDone` | `Q25063` | — |

- **id**: `polaris#PolarisAM2a`
- **html**: [`polaris.html#PolarisAM2a`](../html/polaris.html#PolarisAM2a)

---

<a id="Polaris8a"></a>
<a id="polaris8a"></a>
### [mission] mïsn/crön **157** — Polaris 8a (157): Broadcast Message

← prev (doc): [Polaris ActionMan 2a (845)](polaris.md#polarisam2a) | next (doc): [mïsn 838](polaris.md#polarislink838) →

| Field | Value |
|---|---|
| Available from | P'ar Aed (286) in P'aedt (259) |
| Travel to | N/A |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | Hot'A'Tanius (521) |
| Ship Goal | Observe |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 10 |
| Ship Type | Any |
| Cargo | 5 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Wraith (139) |
| Comp Legal Reward | 20 |
| Notes | For this mission to be available, the player must be in the "A" track as previously randomly selected prior to Polaris 6a. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b281 & b5759) & !b282` | — |
| `OnAccept` | `A837` | — |
| `OnSuccess` | `b282` | [Polaris 9a (158)](polaris.md#polaris9a) |
| `OnAbort` | `S837` | — |
| `OnShipDone` | `Q25060` | — |

**Inbound from**
- [Polaris ActionMan 2 (844)](polaris.md#polarisam2) — `OnSuccess`

- **id**: `polaris#Polaris8a`
- **html**: [`polaris.html#Polaris8a`](../html/polaris.html#Polaris8a)

---

<a id="PolarisLink838"></a>
<a id="polarislink838"></a>
### [link_mission] mïsn/crön **838** — Polaris Link (838): Drop By Tre'ar Erma Bar

← prev (doc): [Polaris 8a (157)](polaris.md#polaris8a) | next (doc): [Polaris 9a (158)](polaris.md#polaris9a) →

- **id**: `polaris#PolarisLink838`
- **html**: [`polaris.html#PolarisLink838`](../html/polaris.html#PolarisLink838)

---

<a id="Polaris9a"></a>
<a id="polaris9a"></a>
### [mission] mïsn/crön **158** — Polaris 9a (158): Watch Wraith Talks

← prev (doc): [mïsn 838](polaris.md#polarislink838) | next (doc): [Polaris 10a (159)](polaris.md#polaris10a) →

| Field | Value |
|---|---|
| Available from | Tre'ar Erma (290) in Tre'erman (262) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 10 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b282 & !b283` | — |
| `OnAccept` | `A838` | — |
| `OnSuccess` | `b283` | [Polaris 10a (159)](polaris.md#polaris10a) |
| `OnAbort` | `S838` | — |

**Inbound from**
- [Polaris 8a (157)](polaris.md#polaris8a) — `OnSuccess`

- **id**: `polaris#Polaris9a`
- **html**: [`polaris.html#Polaris9a`](../html/polaris.html#Polaris9a)

---

<a id="Polaris10a"></a>
<a id="polaris10a"></a>
### [mission] mïsn/crön **159** — Polaris 10a (159): Return From Talks

← prev (doc): [Polaris 9a (158)](polaris.md#polaris9a) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos64192) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
| Travel to | N/A |
| Return to | Tre'ar Erma (290) in Tre'erman (262) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 10 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Wraith (139) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b283 & !b284` | — |
| `OnSuccess` | `b284 b1300 b6666` | [Polaris 11a (160)](polaris.md#polaris11a) |

**Inbound from**
- [Polaris 9a (158)](polaris.md#polaris9a) — `OnSuccess`

- **id**: `polaris#Polaris10a`
- **html**: [`polaris.html#Polaris10a`](../html/polaris.html#Polaris10a)

---

<a id="resid-221-Generic_misn_delay_cron-pos64192"></a>
<a id="resid-221-generic_misn_delay_cron-pos64192"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 10a (159)](polaris.md#polaris10a) | next (doc): [mïsn 753](polaris.md#polaris8bi) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos64192`

---

<a id="Polaris8bi"></a>
<a id="polaris8bi"></a>
### [node] mïsn/crön **753** — Polaris 8bi (753): Return to Ver'a Se

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos64192) | next (doc): [Polaris 9b (604)](polaris.md#polaris9b) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Mission Computer |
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
| Notes | For this mission to be available, the player must be in the "B" track as previously randomly selected prior to Polaris 6b. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b320 & b5759) & !b178` | — |
| `OnAccept` | `b178` | [Polaris 9b (604)](polaris.md#polaris9b) |
| `OnAbort` | `!b178` | — |

- **id**: `polaris#Polaris8bi`
- **html**: [`polaris.html#Polaris8bi`](../html/polaris.html#Polaris8bi)

---

<a id="Polaris9b"></a>
<a id="polaris9b"></a>
### [mission] mïsn/crön **604** — Polaris 9b (604): Observe Cloak-Ship

← prev (doc): [mïsn 753](polaris.md#polaris8bi) | next (doc): [mïsn 139](polaris.md#resid-139-polaris_recombination_cron) →

| Field | Value |
|---|---|
| Available from | Ver'a Se (270) in Ver'roqi (246) |
| Travel to | N/A |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | Ver'roqi (246) |
| Ship Goal | Observe |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 3 |
| Notes | Successful completion of this mission initiates a series of cröns which eventually leads to the availability of the Cloaking Organ v1.1. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b320 & b5759) & !b321` | — |
| `OnSuccess` | `b321` | [Polaris 11a (160)](polaris.md#polaris11a) |
| `OnShipDone` | `Q12000` | — |

**Inbound from**
- [mïsn 753](polaris.md#polaris8bi) — `OnAccept`

- **id**: `polaris#Polaris9b`
- **html**: [`polaris.html#Polaris9b`](../html/polaris.html#Polaris9b)

---

<a id="resid-139-Polaris_Recombination_cron"></a>
<a id="resid-139-polaris_recombination_cron"></a>
### [cron] mïsn/crön **139** — Polaris Recombination cron (139)

← prev (doc): [Polaris 9b (604)](polaris.md#polaris9b) | next (doc): [Polaris 11a (160)](polaris.md#polaris11a) →

| Field | Value |
|---|---|
| Pre-Holdoff | 30 days |
| OnEnd | b284 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `b284` | — |

- **id**: `polaris#resid-139-Polaris_Recombination_cron`

---

<a id="Polaris11a"></a>
<a id="polaris11a"></a>
### [mission] mïsn/crön **160** — Polaris 11a (160): Scout Wraith Space

← prev (doc): [mïsn 139](polaris.md#resid-139-polaris_recombination_cron) | next (doc): [Polaris 11b (600)](polaris.md#polaris11b) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 10 |
| Combat Rating | 20 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b284 & !b6137) & !(b285 \| b6666)` | — |
| `OnSuccess` | `b6137 S600 Q25076` | [Polaris 11b (600)](polaris.md#polaris11b) |

**Inbound from**
- [Polaris 10a (159)](polaris.md#polaris10a) — `OnSuccess`
- [Polaris 9b (604)](polaris.md#polaris9b) — `OnSuccess`

- **id**: `polaris#Polaris11a`
- **html**: [`polaris.html#Polaris11a`](../html/polaris.html#Polaris11a)

---

<a id="Polaris11b"></a>
<a id="polaris11b"></a>
### [mission] mïsn/crön **600** — Polaris 11b (600): Scout Wraith Space

← prev (doc): [Polaris 11a (160)](polaris.md#polaris11a) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos75420) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Mu'ar Haro (267) in Mu'hari (245) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | N/A |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |
| Notes | This mission is started automatically upon successful completion of Polaris 11a. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `b285 b6666` | [Polaris 12 (161)](polaris.md#polaris12) |

**Inbound from**
- [Polaris 11a (160)](polaris.md#polaris11a) — `OnSuccess`

- **id**: `polaris#Polaris11b`
- **html**: [`polaris.html#Polaris11b`](../html/polaris.html#Polaris11b)

---

<a id="resid-221-Generic_misn_delay_cron-pos75420"></a>
<a id="resid-221-generic_misn_delay_cron-pos75420"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 11b (600)](polaris.md#polaris11b) | next (doc): [Polaris 12 (161)](polaris.md#polaris12) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos75420`

---

<a id="Polaris12"></a>
<a id="polaris12"></a>
### [mission] mïsn/crön **161** — Polaris 12 (161): Meet With Rebels

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos75420) | next (doc): [Polaris 13 (162)](polaris.md#polaris13) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 30 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b285 & !(b286 \| b6666)` | — |
| `OnAccept` | `k148` | — |
| `OnSuccess` | `b286` | [Polaris 13 (162)](polaris.md#polaris13) |

**Inbound from**
- [Polaris 11b (600)](polaris.md#polaris11b) — `OnSuccess`

- **id**: `polaris#Polaris12`
- **html**: [`polaris.html#Polaris12`](../html/polaris.html#Polaris12)

---

<a id="Polaris13"></a>
<a id="polaris13"></a>
### [mission] mïsn/crön **162** — Polaris 13 (162): Return to Kel'ar Iy

← prev (doc): [Polaris 12 (161)](polaris.md#polaris12) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos81709) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Initial Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 200000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b286 & !b287` | — |
| `OnSuccess` | `b287 b6666` | [Polaris 14 (163)](polaris.md#polaris14) |

**Inbound from**
- [Polaris 12 (161)](polaris.md#polaris12) — `OnSuccess`

- **id**: `polaris#Polaris13`
- **html**: [`polaris.html#Polaris13`](../html/polaris.html#Polaris13)

---

<a id="resid-221-Generic_misn_delay_cron-pos81709"></a>
<a id="resid-221-generic_misn_delay_cron-pos81709"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 13 (162)](polaris.md#polaris13) | next (doc): [Polaris 14 (163)](polaris.md#polaris14) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos81709`

---

<a id="Polaris14"></a>
<a id="polaris14"></a>
### [mission] mïsn/crön **163** — Polaris 14 (163): Take Mu'Hari to Port Kane

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos81709) | next (doc): [Polaris 15 (164)](polaris.md#polaris15) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Port Kane (137) in Kania (128) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 60% |
| Legal Record | 30 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b287 & !(b288 \| b6666)` | — |
| `OnAccept` | `K130` | — |
| `OnSuccess` | `b288` | [Polaris 15 (164)](polaris.md#polaris15) |

**Inbound from**
- [Polaris 13 (162)](polaris.md#polaris13) — `OnSuccess`

- **id**: `polaris#Polaris14`
- **html**: [`polaris.html#Polaris14`](../html/polaris.html#Polaris14)

---

<a id="Polaris15"></a>
<a id="polaris15"></a>
### [mission] mïsn/crön **164** — Polaris 15 (164): Return With Message

← prev (doc): [Polaris 14 (163)](polaris.md#polaris14) | next (doc): [Polaris 16 (165)](polaris.md#polaris16) →

| Field | Value |
|---|---|
| Available from | Port Kane (137) in Kania (128) |
| Travel to | N/A |
| Return to | Mu'ar Haro (267) in Mu'hari (245) |
| Ship Location | Initial Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b288 & !b289` | — |
| `OnSuccess` | `b289` | [Polaris 16 (165)](polaris.md#polaris16) |

**Inbound from**
- [Polaris 14 (163)](polaris.md#polaris14) — `OnSuccess`

- **id**: `polaris#Polaris15`
- **html**: [`polaris.html#Polaris15`](../html/polaris.html#Polaris15)

---

<a id="Polaris16"></a>
<a id="polaris16"></a>
### [mission] mïsn/crön **165** — Polaris 16 (165): ATTN: Ory'hara

← prev (doc): [Polaris 15 (164)](polaris.md#polaris15) | next (doc): [Polaris 17 (166)](polaris.md#polaris17) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | Random Polaris Gövt (130) Spöb |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 75000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b289 & !b290` | — |
| `OnSuccess` | `b290` | [Polaris 17 (166)](polaris.md#polaris17) |

**Inbound from**
- [Polaris 15 (164)](polaris.md#polaris15) — `OnSuccess`

- **id**: `polaris#Polaris16`
- **html**: [`polaris.html#Polaris16`](../html/polaris.html#Polaris16)

---

<a id="Polaris17"></a>
<a id="polaris17"></a>
### [mission] mïsn/crön **166** — Polaris 17 (166): ATTN: Ory'hara

← prev (doc): [Polaris 16 (165)](polaris.md#polaris16) | next (doc): [Polaris 18 (167)](polaris.md#polaris18) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | Random Polaris Gövt (130) Spöb |
| Return to | New Babylon (134) in Nesre Primus (132) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 80000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b290 & !b291` | — |
| `OnSuccess` | `b291` | [Polaris 18 (167)](polaris.md#polaris18) |

**Inbound from**
- [Polaris 16 (165)](polaris.md#polaris16) — `OnSuccess`

- **id**: `polaris#Polaris17`
- **html**: [`polaris.html#Polaris17`](../html/polaris.html#Polaris17)

---

<a id="Polaris18"></a>
<a id="polaris18"></a>
### [mission] mïsn/crön **167** — Polaris 18 (167): ATTN: Ory'hara

← prev (doc): [Polaris 17 (166)](polaris.md#polaris17) | next (doc): [Polaris 19 (168)](polaris.md#polaris19) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | Nesre Secundus (133) |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b291 & !b292` | — |
| `OnSuccess` | `b292` | [Polaris 19 (168)](polaris.md#polaris19) |

**Inbound from**
- [Polaris 17 (166)](polaris.md#polaris17) — `OnSuccess`

- **id**: `polaris#Polaris18`
- **html**: [`polaris.html#Polaris18`](../html/polaris.html#Polaris18)

---

<a id="Polaris19"></a>
<a id="polaris19"></a>
### [mission] mïsn/crön **168** — Polaris 19 (168): Eamon's Answer

← prev (doc): [Polaris 18 (167)](polaris.md#polaris18) | next (doc): [Polaris ActionMan 3 (846)](polaris.md#polarisam3) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | Mu'ar Haro (267) in Mu'hari (245) |
| Ship Location | Tuatha (185) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 200000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b292 & !b293` | — |
| `OnSuccess` | `b293 b44` | [Polaris ActionMan 3 (846)](polaris.md#polarisam3) |

**Inbound from**
- [Polaris 18 (167)](polaris.md#polaris18) — `OnSuccess`

- **id**: `polaris#Polaris19`
- **html**: [`polaris.html#Polaris19`](../html/polaris.html#Polaris19)

---

<a id="PolarisAM3"></a>
<a id="polarisam3"></a>
### [mission] mïsn/crön **846** — Polaris ActionMan 3 (846): ATTN: Ory'hara

← prev (doc): [Polaris 19 (168)](polaris.md#polaris19) | next (doc): [Polaris ActionMan 4 (847)](polaris.md#polarisam4) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Fallen (308) in Fallen (279) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b293 & !b5760` | — |
| `OnSuccess` | `b5760` | [Polaris ActionMan 4 (847)](polaris.md#polarisam4) |
| `OnShipDone` | `Q25063` | — |

**Inbound from**
- [Polaris 19 (168)](polaris.md#polaris19) — `OnSuccess`

- **id**: `polaris#PolarisAM3`
- **html**: [`polaris.html#PolarisAM3`](../html/polaris.html#PolarisAM3)

---

<a id="PolarisAM4"></a>
<a id="polarisam4"></a>
### [mission] mïsn/crön **847** — Polaris ActionMan 4 (847): Try to Get Back to Nil'a Ya

← prev (doc): [Polaris ActionMan 3 (846)](polaris.md#polarisam3) | next (doc): [Polaris 20 (169)](polaris.md#polaris20) →

| Field | Value |
|---|---|
| Available from | Fallen (308) in Fallen (279) |
| Travel to | N/A |
| Return to | Nil'a Ya (295) in Nil'ikro (265) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5760 & !b5761` | — |
| `OnAccept` | `S848 Q25065` | — |
| `OnSuccess` | `b5761` | [Polaris 20 (169)](polaris.md#polaris20) |
| `OnAbort` | `A848` | — |

**Inbound from**
- [Polaris ActionMan 3 (846)](polaris.md#polarisam3) — `OnSuccess`

- **id**: `polaris#PolarisAM4`
- **html**: [`polaris.html#PolarisAM4`](../html/polaris.html#PolarisAM4)

---

<a id="Polaris20"></a>
<a id="polaris20"></a>
### [mission] mïsn/crön **169** — Polaris 20 (169): ATTN:Ory'hara

← prev (doc): [Polaris ActionMan 4 (847)](polaris.md#polarisam4) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos105153) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | Random Polaris Gövt (130) Spöb |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | Wolf 359 (162) |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 35% |
| Legal Record | 0 |
| Combat Rating | 75 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 95000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5761 & !b294` | — |
| `OnSuccess` | `b294 b6666` | [Polaris 21 (170)](polaris.md#polaris21) |

**Inbound from**
- [Polaris ActionMan 4 (847)](polaris.md#polarisam4) — `OnSuccess`

- **id**: `polaris#Polaris20`
- **html**: [`polaris.html#Polaris20`](../html/polaris.html#Polaris20)

---

<a id="resid-221-Generic_misn_delay_cron-pos105153"></a>
<a id="resid-221-generic_misn_delay_cron-pos105153"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 20 (169)](polaris.md#polaris20) | next (doc): [Polaris 21 (170)](polaris.md#polaris21) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos105153`

---

<a id="Polaris21"></a>
<a id="polaris21"></a>
### [mission] mïsn/crön **170** — Polaris 21 (170): Open Rebel Talks

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos105153) | next (doc): [Polaris 22 (171)](polaris.md#polaris22) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (483) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b294 & !(b295 \| b6666)` | — |
| `OnSuccess` | `b295` | [Polaris 22 (171)](polaris.md#polaris22) |

**Inbound from**
- [Polaris 20 (169)](polaris.md#polaris20) — `OnSuccess`

- **id**: `polaris#Polaris21`
- **html**: [`polaris.html#Polaris21`](../html/polaris.html#Polaris21)

---

<a id="Polaris22"></a>
<a id="polaris22"></a>
### [mission] mïsn/crön **171** — Polaris 22 (171): Return With Rebel Ambassador

← prev (doc): [Polaris 21 (170)](polaris.md#polaris21) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos111423) →

| Field | Value |
|---|---|
| Available from | Rebel II (421) in Koria (483) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 100 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 100000 |
| Comp Govt. | Rebellion (141) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b295 & !b296` | — |
| `OnSuccess` | `b296 b6666` | [Polaris 23 (172)](polaris.md#polaris23) |

**Inbound from**
- [Polaris 21 (170)](polaris.md#polaris21) — `OnSuccess`
- [Polaris 30 (179)](polaris.md#polaris30) — `Notes`
- [Polaris 30 (873)](polaris.md#polaris30) — `Notes`

- **id**: `polaris#Polaris22`
- **html**: [`polaris.html#Polaris22`](../html/polaris.html#Polaris22)

---

<a id="resid-221-Generic_misn_delay_cron-pos111423"></a>
<a id="resid-221-generic_misn_delay_cron-pos111423"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 22 (171)](polaris.md#polaris22) | next (doc): [Polaris 23 (172)](polaris.md#polaris23) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos111423`

---

<a id="Polaris23"></a>
<a id="polaris23"></a>
### [mission] mïsn/crön **172** — Polaris 23 (172): Head to Nil'ar Kemorya

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos111423) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos114807) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Nil'ar Kemorya (232) in Nil'kemorya (218) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b296 & !(b297 \| b6666)` | — |
| `OnSuccess` | `b297 b6666` | [Polaris 30 (873)](polaris.md#polaris30) |

**Inbound from**
- [Polaris 22 (171)](polaris.md#polaris22) — `OnSuccess`
- [United Shipping 5 (577)](sidemissions.md#unitedshipping5) — `Notes`

- **id**: `polaris#Polaris23`
- **html**: [`polaris.html#Polaris23`](../html/polaris.html#Polaris23)

---

<a id="resid-221-Generic_misn_delay_cron-pos114807"></a>
<a id="resid-221-generic_misn_delay_cron-pos114807"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 23 (172)](polaris.md#polaris23) | next (doc): [Polaris 30 (179)](polaris.md#polaris30) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos114807`

---

<a id="Polaris30"></a>
<a id="polaris30"></a>
### [mission] mïsn/crön **179** — Polaris 30 (179): Consult Vell-os

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos114807) | next (doc): [Polaris 30 (873)](polaris.md#polaris30) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Krypt (140) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 0 |
| Notes | This mission can be done anytime after the successful completion of Polaris 22. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b296 & !b4444) & !(b349 \| b6666)` | — |
| `OnSuccess` | `b349` | [Polaris 31 (180)](polaris.md#polaris31) |

**References**
- via Notes: [Polaris 22](polaris.md#polaris22)

- **id**: `polaris#Polaris30@pos115601`
- **html**: [`polaris.html#Polaris30`](../html/polaris.html#Polaris30)

---

<a id="Polaris30"></a>
<a id="polaris30"></a>
### [mission] mïsn/crön **873** — Polaris 30 (873): Consult Vell-os

← prev (doc): [Polaris 30 (179)](polaris.md#polaris30) | next (doc): [Polaris 31 (180)](polaris.md#polaris31) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | Kania (128) |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Krypt (140) |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 0 |
| Notes | From Vell-os refusal. This mission can be done anytime after the successful completion of Polaris 22. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b296 & b4444) & !(b349 \| b6666)` | — |
| `OnSuccess` | `b349` | [Polaris 31 (180)](polaris.md#polaris31) |

**References**
- via Notes: [vellos](vellos.md)
- via Notes: [Polaris 22](polaris.md#polaris22)

**Inbound from**
- [Polaris 23 (172)](polaris.md#polaris23) — `OnSuccess`

- **id**: `polaris#Polaris30@pos118514`
- **html**: [`polaris.html#Polaris30`](../html/polaris.html#Polaris30)

---

<a id="Polaris31"></a>
<a id="polaris31"></a>
### [mission] mïsn/crön **180** — Polaris 31 (180): Return to P'ar Aed

← prev (doc): [Polaris 30 (873)](polaris.md#polaris30) | next (doc): [Polaris 24 (173)](polaris.md#polaris24) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 140000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 0 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b349 & !b348` | — |
| `OnSuccess` | `b348` | [Polaris 24 (173)](polaris.md#polaris24) |

**Inbound from**
- [Polaris 30 (179)](polaris.md#polaris30) — `OnSuccess`
- [Polaris 30 (873)](polaris.md#polaris30) — `OnSuccess`

- **id**: `polaris#Polaris31`
- **html**: [`polaris.html#Polaris31`](../html/polaris.html#Polaris31)

---

<a id="Polaris24"></a>
<a id="polaris24"></a>
### [mission] mïsn/crön **173** — Polaris 24 (173): Defend Polaris Space

← prev (doc): [Polaris 31 (180)](polaris.md#polaris31) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos127103) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Initial Spöb |
| Ship Location | Nil'ikro (265) |
| Ship Goal | Chase Off |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 250 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b348 & b297) & !(b298 \| b6666)` | — |
| `OnSuccess` | `b298 b6666` | [Polaris 25 (174)](polaris.md#polaris25) |
| `OnShipDone` | `Q25061` | — |

**Inbound from**
- [Polaris 31 (180)](polaris.md#polaris31) — `OnSuccess`

- **id**: `polaris#Polaris24`
- **html**: [`polaris.html#Polaris24`](../html/polaris.html#Polaris24)

---

<a id="resid-221-Generic_misn_delay_cron-pos127103"></a>
<a id="resid-221-generic_misn_delay_cron-pos127103"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 24 (173)](polaris.md#polaris24) | next (doc): [Polaris 25 (174)](polaris.md#polaris25) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos127103`

---

<a id="Polaris25"></a>
<a id="polaris25"></a>
### [mission] mïsn/crön **174** — Polaris 25 (174): Defend Polaris Space

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos127103) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos130131) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Initial Spöb |
| Ship Location | Nil'kemorya (218) |
| Ship Goal | Chase Off |
| Location | Main Spaceport |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b298 & !(b299 \| b6666)` | — |
| `OnSuccess` | `b299 b6666` | [Polaris 26 (175)](polaris.md#polaris26) |
| `OnShipDone` | `Q25061` | — |

**Inbound from**
- [Polaris 24 (173)](polaris.md#polaris24) — `OnSuccess`

- **id**: `polaris#Polaris25`
- **html**: [`polaris.html#Polaris25`](../html/polaris.html#Polaris25)

---

<a id="resid-221-Generic_misn_delay_cron-pos130131"></a>
<a id="resid-221-generic_misn_delay_cron-pos130131"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 25 (174)](polaris.md#polaris25) | next (doc): [Polaris 26 (175)](polaris.md#polaris26) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos130131`

---

<a id="Polaris26"></a>
<a id="polaris26"></a>
### [mission] mïsn/crön **175** — Polaris 26 (175): Scout Auroran Space

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos130131) | next (doc): [Polaris 27 (176)](polaris.md#polaris27) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Cunjo (297) in Sender (269) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 0 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b299 & !(b300 \| b6666)` | — |
| `OnSuccess` | `b300` | [Polaris 27 (176)](polaris.md#polaris27) |

**Inbound from**
- [Polaris 25 (174)](polaris.md#polaris25) — `OnSuccess`

- **id**: `polaris#Polaris26`
- **html**: [`polaris.html#Polaris26`](../html/polaris.html#Polaris26)

---

<a id="Polaris27"></a>
<a id="polaris27"></a>
### [mission] mïsn/crön **176** — Polaris 27 (176): Meet With Rimertans

← prev (doc): [Polaris 26 (175)](polaris.md#polaris26) | next (doc): [Polaris 28 (177)](polaris.md#polaris28) →

| Field | Value |
|---|---|
| Available from | Cunjo (297) in Sender (269) |
| Travel to | N/A |
| Return to | Rimerta (335) in Pimen (312) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Auroran Empire (129) and Classmates |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b300 & !b301` | — |
| `OnSuccess` | `b301` | [Polaris 28 (177)](polaris.md#polaris28) |

**Inbound from**
- [Polaris 26 (175)](polaris.md#polaris26) — `OnSuccess`

- **id**: `polaris#Polaris27`
- **html**: [`polaris.html#Polaris27`](../html/polaris.html#Polaris27)

---

<a id="Polaris28"></a>
<a id="polaris28"></a>
### [mission] mïsn/crön **177** — Polaris 28 (177): Meet With Heraan House

← prev (doc): [Polaris 27 (176)](polaris.md#polaris27) | next (doc): [Polaris 29 (178)](polaris.md#polaris29) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |
| Notes | Unregistered cutoff. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b301) & !b302` | — |
| `OnSuccess` | `b302` | [Polaris 29 (178)](polaris.md#polaris29) |

**Inbound from**
- [Polaris 27 (176)](polaris.md#polaris27) — `OnSuccess`

- **id**: `polaris#Polaris28`
- **html**: [`polaris.html#Polaris28`](../html/polaris.html#Polaris28)

---

<a id="Polaris29"></a>
<a id="polaris29"></a>
### [mission] mïsn/crön **178** — Polaris 29 (178): Return To Mu'ar Haro

← prev (doc): [Polaris 28 (177)](polaris.md#polaris28) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos142309) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Mu'ar Haro (267) in Mu'hari (245) |
| Ship Location | Pimen (312) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 350000 |
| Comp Govt. | Nil'kemorya (147) |
| Comp Legal Reward | 15 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b302) & !b303` | — |
| `OnSuccess` | `b303 b6666` | [Polaris 32 (181)](polaris.md#polaris32) |

**Inbound from**
- [Polaris 28 (177)](polaris.md#polaris28) — `OnSuccess`

- **id**: `polaris#Polaris29`
- **html**: [`polaris.html#Polaris29`](../html/polaris.html#Polaris29)

---

<a id="resid-221-Generic_misn_delay_cron-pos142309"></a>
<a id="resid-221-generic_misn_delay_cron-pos142309"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 29 (178)](polaris.md#polaris29) | next (doc): [Polaris 32 (181)](polaris.md#polaris32) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos142309`

---

<a id="Polaris32"></a>
<a id="polaris32"></a>
### [mission] mïsn/crön **181** — Polaris 32 (181): Find Vellos

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos142309) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos145543) →

| Field | Value |
|---|---|
| Available from | P'ar Aed (286) in P'aedt (259) |
| Travel to | Vellos (408) in Vellos (424) |
| Return to | P'ar Aed (286) in P'aedt (259) |
| Ship Location | Vellos (424) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 140000 |
| Comp Govt. | Krypt (140) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b303) & !b347` | — |
| `OnAccept` | `S862 S863 S864 S865 S866` | — |
| `OnSuccess` | `b347 b6666 D339 A862 A863 A864 A865 A866 A867 A868 A869 A870 A871` | [Polaris 33 (182)](polaris.md#polaris33) |
| `OnAbort` | `A862 A863 A864 A865 A866` | — |

**Inbound from**
- [Polaris 29 (178)](polaris.md#polaris29) — `OnSuccess`

- **id**: `polaris#Polaris32`
- **html**: [`polaris.html#Polaris32`](../html/polaris.html#Polaris32)

---

<a id="resid-221-Generic_misn_delay_cron-pos145543"></a>
<a id="resid-221-generic_misn_delay_cron-pos145543"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 32 (181)](polaris.md#polaris32) | next (doc): [Polaris 33 (182)](polaris.md#polaris33) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos145543`

---

<a id="Polaris33"></a>
<a id="polaris33"></a>
### [mission] mïsn/crön **182** — Polaris 33 (182): Observe Experiment

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos145543) | next (doc): [Polaris 34 (183)](polaris.md#polaris34) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | Ver'roqi (246) |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 400 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 60000 |
| Comp Govt. | Krypt (140) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b347) & !(b304 \| b6666)` | — |
| `OnSuccess` | `b304 b8906` | [Polaris 34 (183)](polaris.md#polaris34) |

**Inbound from**
- [Polaris 32 (181)](polaris.md#polaris32) — `OnSuccess`

- **id**: `polaris#Polaris33`
- **html**: [`polaris.html#Polaris33`](../html/polaris.html#Polaris33)

---

<a id="Polaris34"></a>
<a id="polaris34"></a>
### [mission] mïsn/crön **183** — Polaris 34 (183): Capture Vell-os

← prev (doc): [Polaris 33 (182)](polaris.md#polaris33) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos151802) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | Earth (128) in Sol (130) |
| Return to | Ver'a Se (270) in Ver'roqi (246) |
| Ship Location | Travel Sÿst |
| Ship Goal | Observe |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 500 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 750000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b304) & !b305` | — |
| `OnSuccess` | `b305 b332 b1100 b6666 b8908` | [Polaris 35 (184)](polaris.md#polaris35) |
| `OnShipDone` | `S854` | — |

**Inbound from**
- [Polaris 33 (182)](polaris.md#polaris33) — `OnSuccess`

- **id**: `polaris#Polaris34`
- **html**: [`polaris.html#Polaris34`](../html/polaris.html#Polaris34)

---

<a id="resid-221-Generic_misn_delay_cron-pos151802"></a>
<a id="resid-221-generic_misn_delay_cron-pos151802"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 34 (183)](polaris.md#polaris34) | next (doc): [Polaris 35 (184)](polaris.md#polaris35) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos151802`

---

<a id="Polaris35"></a>
<a id="polaris35"></a>
### [mission] mïsn/crön **184** — Polaris 35 (184): Pass on Info

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos151802) | next (doc): [Polaris 36 (185)](polaris.md#polaris36) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b305) & !(b306 \| b6666)` | — |
| `OnAccept` | `b1100` | — |
| `OnSuccess` | `b306` | [Polaris 36 (185)](polaris.md#polaris36) |
| `OnAbort` | `!b1100` | — |

**Inbound from**
- [Polaris 34 (183)](polaris.md#polaris34) — `OnSuccess`

- **id**: `polaris#Polaris35`
- **html**: [`polaris.html#Polaris35`](../html/polaris.html#Polaris35)

---

<a id="Polaris36"></a>
<a id="polaris36"></a>
### [mission] mïsn/crön **185** — Polaris 36 (185): Alert Rimertans

← prev (doc): [Polaris 35 (184)](polaris.md#polaris35) | next (doc): [Polaris 37 (186)](polaris.md#polaris37) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Rimerta (335) in Pimen (312) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b306) & !b307` | — |
| `OnSuccess` | `b307` | [Polaris 37 (186)](polaris.md#polaris37) |

**Inbound from**
- [Polaris 35 (184)](polaris.md#polaris35) — `OnSuccess`

- **id**: `polaris#Polaris36`
- **html**: [`polaris.html#Polaris36`](../html/polaris.html#Polaris36)

---

<a id="Polaris37"></a>
<a id="polaris37"></a>
### [mission] mïsn/crön **186** — Polaris 37 (186): Observe Bureau

← prev (doc): [Polaris 36 (185)](polaris.md#polaris36) | next (doc): [Polaris 38 (187)](polaris.md#polaris38) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Moash (366) |
| Ship Goal | Observe |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (143) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b307) & !b308` | — |
| `OnSuccess` | `b308` | [Polaris 38 (187)](polaris.md#polaris38) |

**Inbound from**
- [Polaris 36 (185)](polaris.md#polaris36) — `OnSuccess`

- **id**: `polaris#Polaris37`
- **html**: [`polaris.html#Polaris37`](../html/polaris.html#Polaris37)

---

<a id="Polaris38"></a>
<a id="polaris38"></a>
### [mission] mïsn/crön **187** — Polaris 38 (187): Meet the Ruling Council

← prev (doc): [Polaris 37 (186)](polaris.md#polaris37) | next (doc): [Polaris 39 (188)](polaris.md#polaris39) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Aurora (338) in Aurora (315) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | 2 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (143) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b308) & !b309` | — |
| `OnSuccess` | `b309 b6031` | [Polaris 39 (188)](polaris.md#polaris39) |

**Inbound from**
- [Polaris 37 (186)](polaris.md#polaris37) — `OnSuccess`

- **id**: `polaris#Polaris38`
- **html**: [`polaris.html#Polaris38`](../html/polaris.html#Polaris38)

---

<a id="Polaris39"></a>
<a id="polaris39"></a>
### [mission] mïsn/crön **188** — Polaris 39 (188): Return to Kel'ar Iy

← prev (doc): [Polaris 38 (187)](polaris.md#polaris38) | next (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos166546) →

| Field | Value |
|---|---|
| Available from | Aurora (338) in Aurora (315) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 1500000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b309) & !b310` | — |
| `OnSuccess` | `b310 b6666 b323` | [Polaris 40 (189)](polaris.md#polaris40) |

**Inbound from**
- [Polaris 38 (187)](polaris.md#polaris38) — `OnSuccess`

- **id**: `polaris#Polaris39`
- **html**: [`polaris.html#Polaris39`](../html/polaris.html#Polaris39)

---

<a id="resid-221-Generic_misn_delay_cron-pos166546"></a>
<a id="resid-221-generic_misn_delay_cron-pos166546"></a>
### [cron] mïsn/crön **221** — Generic misn delay cron (221)

← prev (doc): [Polaris 39 (188)](polaris.md#polaris39) | next (doc): [Polaris 40 (189)](polaris.md#polaris40) →

| Field | Value |
|---|---|
| Pre-Holdoff | 1 day |
| OnEnd | !b6666 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `!b6666` | — |

- **id**: `polaris#resid-221-Generic_misn_delay_cron@pos166546`

---

<a id="Polaris40"></a>
<a id="polaris40"></a>
### [mission] mïsn/crön **189** — Polaris 40 (189): Find Krypt-tokh

← prev (doc): [mïsn 221](polaris.md#resid-221-generic_misn_delay_cron-pos166546) | next (doc): [mïsn 839](polaris.md#polarislink839) →

| Field | Value |
|---|---|
| Available from | Random Polaris Gövt (130) Spöb |
| Travel to | Vellos (408) in Vellos (424) |
| Return to | Korell (407) in Korell (414) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b310) & !(b311 \| b6666)` | — |
| `OnAccept` | `S872` | — |
| `OnSuccess` | `b311 b330` | [Polaris 41 (190)](polaris.md#polaris41) |
| `OnAbort` | `A872` | — |

**Inbound from**
- [Polaris 39 (188)](polaris.md#polaris39) — `OnSuccess`

- **id**: `polaris#Polaris40`
- **html**: [`polaris.html#Polaris40`](../html/polaris.html#Polaris40)

---

<a id="PolarisLink839"></a>
<a id="polarislink839"></a>
### [link_mission] mïsn/crön **839** — Polaris Link (839): Head Back to Mu'ar Haro

← prev (doc): [Polaris 40 (189)](polaris.md#polaris40) | next (doc): [Polaris 41 (190)](polaris.md#polaris41) →

| Field | Value |
|---|---|
| Return to | Mu'ar Haro (267) in Mu'hari (245) |

- **id**: `polaris#PolarisLink839`
- **html**: [`polaris.html#PolarisLink839`](../html/polaris.html#PolarisLink839)

---

<a id="Polaris41"></a>
<a id="polaris41"></a>
### [mission] mïsn/crön **190** — Polaris 41 (190): Ferry Mu'Randa

← prev (doc): [mïsn 839](polaris.md#polarislink839) | next (doc): [Polaris 42 (191)](polaris.md#polaris42) →

| Field | Value |
|---|---|
| Available from | Mu'ar Haro (267) in Mu'hari (245) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Kel'ariy (237) |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 750000 |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b311) & !b312` | — |
| `OnSuccess` | `b312` | [Polaris 42 (191)](polaris.md#polaris42) |

**Inbound from**
- [Polaris 40 (189)](polaris.md#polaris40) — `OnSuccess`

- **id**: `polaris#Polaris41`
- **html**: [`polaris.html#Polaris41`](../html/polaris.html#Polaris41)

---

<a id="Polaris42"></a>
<a id="polaris42"></a>
### [mission] mïsn/crön **191** — Polaris 42 (191): Travel to Ar'Za Iusia

← prev (doc): [Polaris 41 (190)](polaris.md#polaris41) | next (doc): [Polaris 43a (192)](polaris.md#polaris43a) →

| Field | Value |
|---|---|
| Available from | Kel'ar Iy (254) in Kel'ariy (237) |
| Travel to | Ar'Za Iusia (249) in Za'iuso (233) |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Kel'ariy (237) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b312) & !b313` | — |
| `OnAccept` | `S872` | — |
| `OnSuccess` | `b313 A872` | [Polaris 43a (192)](polaris.md#polaris43a) |
| `OnAbort` | `A872` | — |

**Inbound from**
- [Polaris 41 (190)](polaris.md#polaris41) — `OnSuccess`

- **id**: `polaris#Polaris42`
- **html**: [`polaris.html#Polaris42`](../html/polaris.html#Polaris42)

---

<a id="Polaris43a"></a>
<a id="polaris43a"></a>
### [mission] mïsn/crön **192** — Polaris 43a (192): Head to Port Kane

← prev (doc): [Polaris 42 (191)](polaris.md#polaris42) | next (doc): [Polaris 43b (888)](polaris.md#polaris43b) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Port Kane (137) in Kania (128) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Accept/Refuse labels for this mission are "Federation" and "Auroran" respectively. Selecting either path grants T2 abilities. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b313) & !b314` | — |
| `OnAccept` | `b315 S880 S881 G209` | — |
| `OnRefuse` | `b314 S880 S881 S888 G209` | [Polaris 43b (888)](polaris.md#polaris43b) |
| `OnSuccess` | `b314 S882 S883` | [Polaris 44a (882)](polaris.md#polaris44a) |
| `OnAbort` | `!b315 A880 A881` | — |

**Inbound from**
- [Polaris 42 (191)](polaris.md#polaris42) — `OnSuccess`

- **id**: `polaris#Polaris43a`
- **html**: [`polaris.html#Polaris43a`](../html/polaris.html#Polaris43a)

---

<a id="Polaris43b"></a>
<a id="polaris43b"></a>
### [mission] mïsn/crön **888** — Polaris 43b (888): Head to Neilha Memorial Station

← prev (doc): [Polaris 43a (192)](polaris.md#polaris43a) | next (doc): [Polaris 44a (882)](polaris.md#polaris44a) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Neilha Memorial Station (317) in Neilha (287) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | This mission is started automatically upon refusal of Polaris 43a. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `S889 S891` | [Polaris 44b (889)](polaris.md#polaris44b) |
| `OnShipDone` | `S884` | — |

**Inbound from**
- [Polaris 43a (192)](polaris.md#polaris43a) — `OnRefuse`

- **id**: `polaris#Polaris43b`
- **html**: [`polaris.html#Polaris43b`](../html/polaris.html#Polaris43b)

---

<a id="Polaris44a"></a>
<a id="polaris44a"></a>
### [mission] mïsn/crön **882** — Polaris 44a (882): Head to Earth

← prev (doc): [Polaris 43b (888)](polaris.md#polaris43b) | next (doc): [Polaris 45a (885)](polaris.md#polaris45a) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Earth (426) in Sol (531) |
| Ship Location | Return Sÿst |
| Ship Goal | Observe |
| Location | Main Spaceport |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | This mission is started automatically upon successful completion of Polaris 43a. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `S885 S886 A883 A884` | [Polaris 45a (885)](polaris.md#polaris45a) |
| `OnShipDone` | `S884` | — |

**Inbound from**
- [Polaris 43a (192)](polaris.md#polaris43a) — `OnSuccess`

- **id**: `polaris#Polaris44a`
- **html**: [`polaris.html#Polaris44a`](../html/polaris.html#Polaris44a)

---

<a id="Polaris45a"></a>
<a id="polaris45a"></a>
### [mission] mïsn/crön **885** — Polaris 45a (885): Head to Aurora

← prev (doc): [Polaris 44a (882)](polaris.md#polaris44a) | next (doc): [Polaris 44b (889)](polaris.md#polaris44b) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Aurora (439) in Aurora (603) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | This mission is started automatically upon successful completion of Polaris 44a. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `S887 A879 A880 A881` | [Polaris 46 (887)](polaris.md#polaris46) |

**Inbound from**
- [Polaris 44a (882)](polaris.md#polaris44a) — `OnSuccess`

- **id**: `polaris#Polaris45a`
- **html**: [`polaris.html#Polaris45a`](../html/polaris.html#Polaris45a)

---

<a id="Polaris44b"></a>
<a id="polaris44b"></a>
### [mission] mïsn/crön **889** — Polaris 44b (889): Head to Aurora

← prev (doc): [Polaris 45a (885)](polaris.md#polaris45a) | next (doc): [Polaris 45b (893)](polaris.md#polaris45b) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Aurora (439) in Aurora (603) |
| Ship Location | Return Sÿst |
| Ship Goal | Observe |
| Location | Main Spaceport |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | This mission is started automatically upon successful completion of Polaris 43b. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `S893 S894 A890 A891 A892` | [Polaris 45b (893)](polaris.md#polaris45b) |
| `OnShipDone` | `S890` | — |

**Inbound from**
- [Polaris 43b (888)](polaris.md#polaris43b) — `OnSuccess`

- **id**: `polaris#Polaris44b`
- **html**: [`polaris.html#Polaris44b`](../html/polaris.html#Polaris44b)

---

<a id="Polaris45b"></a>
<a id="polaris45b"></a>
### [mission] mïsn/crön **893** — Polaris 45b (893): Head to Earth

← prev (doc): [Polaris 44b (889)](polaris.md#polaris44b) | next (doc): [Polaris 46 (887)](polaris.md#polaris46) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Earth (426) in Sol (531) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 600 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | This mission is started automatically upon successful completion of Polaris 44b. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `S887 A879 A880 A881` | [Polaris 46 (887)](polaris.md#polaris46) |

**Inbound from**
- [Polaris 44b (889)](polaris.md#polaris44b) — `OnSuccess`

- **id**: `polaris#Polaris45b`
- **html**: [`polaris.html#Polaris45b`](../html/polaris.html#Polaris45b)

---

<a id="Polaris46"></a>
<a id="polaris46"></a>
### [mission] mïsn/crön **887** — Polaris 46 (887): Return to Ar'Za Iusia

← prev (doc): [Polaris 45b (893)](polaris.md#polaris45b)

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Ar'Za Iusia (249) in Za'iuso (233) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Mission Computer |
| Random | 0% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 0 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Federation (128) and Allies |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Final Polaris mission. This mission is started automatically upon successful completion of either Polaris 45a or Polaris 45b. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnSuccess` | `b148 b332 b333 b334 b613 b9995 b9500 M472 Q25048` | — |

**Inbound from**
- [Polaris 45a (885)](polaris.md#polaris45a) — `OnSuccess`
- [Polaris 45b (893)](polaris.md#polaris45b) — `OnSuccess`

- **id**: `polaris#Polaris46`
- **html**: [`polaris.html#Polaris46`](../html/polaris.html#Polaris46)

---
