# Auroran Walkthrough

**Kind**: major  
**Source HTML**: [`html/auroran.html`](../html/auroran.html)  
**Nodes**: 73  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `653` [Auroran 1 (653): Take Supplies to Dominance](#auroran1)
2. [cron] `219` [First Auroran mission second chance cron (219)](#resid-219-first_auroran_mission_second_c)
3. [mission] `784` [Auroran 1 (784): Take Supplies to Dominance](#auroran1secondchance)
4. [mission] `785` [Auroran 1a (785): Pick Up Supplies from Codec](#auroran1a)
5. [mission] `654` [Auroran 2 (654): Take Supplies to Dominance](#auroran2)
6. [mission] `655` [Auroran 3 (655): Take Plans to Bazara](#auroran3)
7. [link_mission] `812` [Auroran Link (812): Head to Dominance](#auroranlinkfromwildgeese)
8. [mission] `687` [Auroran 3 (687): Take Plans to Bazara](#auroran3fromwildgeese)
9. [mission] `656` [Auroran 4 (656): Take Bazara to Dominance](#auroran4)
10. [link_mission] `801` [Auroran Link (801): Find Kuron](#auroranlink801)
11. [mission] `657` [Auroran 5 (657): Defeat Fellow Initiates](#auroran5)
12. [mission] `658` [Auroran 6 (658): Head to Gungungun to be Initiated](#auroran6)
13. [other] — [Auroran Link From Bounty Hunter](#auroranlinkfrombountyhunter)
14. [mission] `691` [Auroran 3 (691): Take Plans to Bazara](#auroran3frombountyhunter)
15. [mission] `692` [Auroran 4 (692): Take Bazara to Dominance](#auroran4frombountyhunter)
16. [link_mission] `789` [Auroran Link (789): Head to Heraan](#auroranlink789)
17. [mission] `659` [Auroran 7 (659): Receive Training from Karlaekaar](#auroran7)
18. [link_mission] `788` [Auroran Link (788): Head to Heraan](#auroranlink788)
19. [mission] `660` [Auroran 8 (660): Find and Return with Bazara](#auroran8)
20. [mission] `780` [Auroran 8b (780): Rumor mission](#auroran8b)
21. [other] — [Auroran ActionMan 1 & 2 (855,856): Defend Heraan Space](#auroranam1)
22. [mission] `661` [Auroran 9 (661): Hunt Down Traitor](#auroran9)
23. [mission] `662` [Auroran 9a (662): Rumourmill - Moash Space](#auroran9a)
24. [mission] `663` [Auroran 9b (663): Rumourmill - Fed Space](#auroran9b)
25. [mission] `664` [Auroran 10 (664): Find and Destroy Supply Fleet](#auroran10)
26. [mission] `665` [Auroran 11 (665): Cause Havoc for Dani](#auroran11)
27. [mission] `666` [Auroran 12 (666): Start Dechtakars Service](#auroran12)
28. [mission] `667` [Auroran 12a (667): Destroy Pirate Menace](#auroran12a)
29. [mission] `668` [Auroran 12b (668): Escort Moash Dignitary](#auroran12b)
30. [mission] `734` [Auroran Off-shoot 1 (734): Rescue Heraan Spy](#auroranos1)
31. [mission] `735` [Auroran Off-shoot 1b (735): Rescue Heraan Spy](#auroranos1b)
32. [mission] `736` [Auroran Off-shoot 2 (736): Steal Jamming Technology](#auroranos2)
33. [mission] `737` [Auroran Off-shoot 3 (737): Destroy Moash Fleet](#auroranos3)
34. [mission] `739` [Auroran Off-shoot 4 (739): Destroy Federation Fleet](#auroranos4)
35. [mission] `669` [Auroran 12c (669): Battle with Wild Geese](#auroran12c)
36. [mission] `688` [Auroran 12c (688): Battle with Wild Geese](#auroran 012c - if done wild geese)
37. [link_mission] `788` [Auroran Link (788): Head to Heraan](#auroranlink788)
38. [mission] `670` [Auroran 13 (670): Fight Duel for House Honor](#auroran13)
39. [cron] `220` [Dechtakar Service Re-Availability cron (220)](#resid-220-dechtakar_service_re-availabil)
40. [node] `796` [Dechtakar Service re-start (796): Redeem Yourself](#auroran dechtakar service re-start)
41. [mission] `671` [Auroran 14 (671): Make a Name for 'The Pack'](#auroran14)
42. [mission] `672` [Auroran 15 (672): Meet With Eiric](#auroran15)
43. [mission] `673` [Auroran 16 (673): Return to Heraan](#auroran16)
44. [mission] `674` [Auroran 17 (674): Fight to be Thurokiir](#auroran17)
45. [mission] `857` [Auroran ActionMan 3 (857): Lead Raid on Moash](#auroranam3)
46. [mission] `675` [Auroran 18 (675): Meet With Hune](#auroran18)
47. [mission] `676` [Auroran 19 (676): Observe Auroran Border](#auroran19)
48. [link_mission] `788` [Auroran Link (788): Head to Heraan](#auroranlink788)
49. [mission] `677` [Auroran 20 (677): Defend Heraan Honor](#auroran20)
50. [mission] `678` [Auroran 21 (678): Defend Heraan Space](#auroran21)
51. [mission] `679` [Auroran 22 (679): Duel with Moash Thurokiir](#auroran22)
52. [mission] `680` [Auroran 23 (680): Speak With Polaris](#auroran23)
53. [link_mission] `804` [Auroran Link (804): Head to Goliath](#auroranlink804)
54. [mission] `681` [Auroran 24 (681): Return to Aurora](#auroran24)
55. [mission] `682` [Auroran 25 (682): Meet with Mu'Randa](#auroran25)
56. [mission] `683` [Auroran 26 (683): Meet with Frandall](#auroran26)
57. [mission] `741` [Auroran Off-shoot 5 (741): Rescue Heraan Operatives](#auroranos5)
58. [mission] `742` [Auroran Off-shoot 7 (742): Rescue Vell-os Slaves](#auroranos7)
59. [mission] `743` [Auroran Off-shoot 7b (743): Rescue Vell-os Slaves](#auroranos7b)
60. [mission] `744` [Auroran Off-shoot 8 (744): Take Vell-os to Korell](#auroranos8)
61. [mission] `745` [Auroran Off-shoot 9 (745): Take Vell-os to Polaris](#auroranos9)
62. [mission] `746` [Auroran Off-shoot 10 (746): Take Vell-os to Kel'ar Iy](#auroranos10)
63. [link_mission] `814` [Auroran Link (814): Take Datacubes Back to Heraan](#auroranlink814)
64. [mission] `747` [Auroran Off-shoot 11 (747): Start mission for Thunderforge cron](#auroran off-shoot 011)
65. [cron] `383` [Thunderforge Availability cron (383)](#resid-383-thunderforge_availability_cron)
66. [mission] `748` [Auroran Off-shoot 12 (748): Thunderforge Availability](#auroranos12)
67. [cron] `384` [Thunderforge Appearance cron (384)](#resid-384-thunderforge_appearance_cron)
68. [link_mission] `816` [Auroran link (816): Head to Aurora](#auroranlink816)
69. [mission] `684` [Auroran 27 (684): Meet With Eamon Flannigan](#auroran27)
70. [other] — [Auroran 27 (690,916-918): Meet With Eamon Flannigan](#auroran27fromwildgeese)
71. [link_mission] `790` [Auroran Link (790): Head to New England](#auroranlink790)
72. [mission] `685` [Auroran 28 (685): Assassinate Krane](#auroran28)
73. [mission] `686` [Auroran 29 (686): Return to Heraan](#auroran29)

## Nodes

<a id="Auroran1"></a>
<a id="auroran1"></a>
### [mission] mïsn/crön **653** — Auroran 1 (653): Take Supplies to Dominance

next (doc): [mïsn 219](auroran.md#resid-219-first_auroran_mission_second_c) →

| Field | Value |
|---|---|
| Available from | Random Non-Family Heraan Gövt (135) Spöb |
| Travel to | N/A |
| Return to | Dominance (353) in Heraan Cov (337) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 30% |
| Legal Record | 0 |
| Combat Rating | 200 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!((b201 \| b511) \| b9111) & !(b517 \| b6666)` | — |
| `OnAccept` | `S749 S750 S751 S752 b511 b517` | — |
| `OnRefuse` | `b201` | — |
| `OnFailure` | `b201 !b511 A749 A750 A751 A752` | — |
| `OnAbort` | `b201 !b511 A749 A750 A751 A752` | — |

- **id**: `auroran#Auroran1`
- **html**: [`auroran.html#Auroran1`](../html/auroran.html#Auroran1)

---

<a id="resid-219-First_Auroran_mission_second_c"></a>
<a id="resid-219-first_auroran_mission_second_c"></a>
### [cron] mïsn/crön **219** — First Auroran mission second chance cron (219)

← prev (doc): [Auroran 1 (653)](auroran.md#auroran1) | next (doc): [Auroran 1 (784)](auroran.md#auroran1secondchance) →

| Field | Value |
|---|---|
| Pre-Holdoff | 183 days |
| OnEnd | b3789 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `b3789` | — |

- **id**: `auroran#resid-219-First_Auroran_mission_second_c`

---

<a id="Auroran1SecondChance"></a>
<a id="auroran1secondchance"></a>
### [mission] mïsn/crön **784** — Auroran 1 (784): Take Supplies to Dominance

← prev (doc): [mïsn 219](auroran.md#resid-219-first_auroran_mission_second_c) | next (doc): [Auroran 1a (785)](auroran.md#auroran1a) →

| Field | Value |
|---|---|
| Available from | Random Non-Family Heraan Gövt (135) Spöb |
| Travel to | N/A |
| Return to | Dominance (353) in Heraan Cov (337) |
| Ship Location | Ivia (334) |
| Ship Goal | N/A |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 50 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b201 & b3789) & !(b511 \| b518)` | — |
| `OnAccept` | `S749 S750 S751 S752 b511` | — |
| `OnRefuse` | `b518` | — |
| `OnAbort` | `b518 !b511 A749 A750 A751 A752` | — |

- **id**: `auroran#Auroran1SecondChance`
- **html**: [`auroran.html#Auroran1SecondChance`](../html/auroran.html#Auroran1SecondChance)

---

<a id="Auroran1a"></a>
<a id="auroran1a"></a>
### [mission] mïsn/crön **785** — Auroran 1a (785): Pick Up Supplies from Codec

← prev (doc): [Auroran 1 (784)](auroran.md#auroran1secondchance) | next (doc): [Auroran 2 (654)](auroran.md#auroran2) →

| Field | Value |
|---|---|
| Return to | Codec (215) in Codehaven (194) |

- **id**: `auroran#Auroran1a`
- **html**: [`auroran.html#Auroran1a`](../html/auroran.html#Auroran1a)

---

<a id="Auroran2"></a>
<a id="auroran2"></a>
### [mission] mïsn/crön **654** — Auroran 2 (654): Take Supplies to Dominance

← prev (doc): [Auroran 1a (785)](auroran.md#auroran1a) | next (doc): [Auroran 3 (655)](auroran.md#auroran3) →

| Field | Value |
|---|---|
| Available from | Codec (215) in Codehaven (194) |
| Travel to | N/A |
| Return to | Dominance (353) in Heraan Cov (337) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b201 & b511) & !(b202 \| b518)` | — |
| `OnAccept` | `b518 S749 S750 S751 S752` | — |
| `OnRefuse` | `!b511 b518` | — |
| `OnFailure` | `!b511 b518 A749 A750 A751 A752` | — |
| `OnAbort` | `!b511 b518 A749 A750 A751 A752` | — |

- **id**: `auroran#Auroran2`
- **html**: [`auroran.html#Auroran2`](../html/auroran.html#Auroran2)

---

<a id="Auroran3"></a>
<a id="auroran3"></a>
### [mission] mïsn/crön **655** — Auroran 3 (655): Take Plans to Bazara

← prev (doc): [Auroran 2 (654)](auroran.md#auroran2) | next (doc): [mïsn 812](auroran.md#auroranlinkfromwildgeese) →

| Field | Value |
|---|---|
| Available from | Dominance (353) in Heraan Cov (337) |
| Travel to | N/A |
| Return to | Skye (181) in Murasaki (154) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b202 & !b203) & b511` | — |
| `OnRefuse` | `!b511` | — |
| `OnAbort` | `!b511` | — |

- **id**: `auroran#Auroran3`
- **html**: [`auroran.html#Auroran3`](../html/auroran.html#Auroran3)

---

<a id="AuroranLinkFromWildGeese"></a>
<a id="auroranlinkfromwildgeese"></a>
### [link_mission] mïsn/crön **812** — Auroran Link (812): Head to Dominance

← prev (doc): [Auroran 3 (655)](auroran.md#auroran3) | next (doc): [Auroran 3 (687)](auroran.md#auroran3fromwildgeese) →

| Field | Value |
|---|---|
| Return to | Dominance (353) in Heraan Cov (337) |
| Notes | From Wild Geese storyline. |

**References**
- via Notes: [wildgeese](wildgeese.md)

**Inbound from**
- [mïsn 641](wildgeese.md#wildgeese7aii) — `OnSuccess`

- **id**: `auroran#AuroranLinkFromWildGeese`
- **html**: [`auroran.html#AuroranLinkFromWildGeese`](../html/auroran.html#AuroranLinkFromWildGeese)

---

<a id="Auroran3FromWildGeese"></a>
<a id="auroran3fromwildgeese"></a>
### [mission] mïsn/crön **687** — Auroran 3 (687): Take Plans to Bazara

← prev (doc): [mïsn 812](auroran.md#auroranlinkfromwildgeese) | next (doc): [Auroran 4 (656)](auroran.md#auroran4) →

| Field | Value |
|---|---|
| Available from | Dominance (353) in Heraan Cov (337) |
| Travel to | N/A |
| Return to | Skye (181) in Murasaki (154) |
| Ship Location | Initial Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | -1 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |
| Notes | From Wild Geese storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b812 & b511) & !b203` | — |
| `OnRefuse` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [wildgeese](wildgeese.md)

- **id**: `auroran#Auroran3FromWildGeese`
- **html**: [`auroran.html#Auroran3FromWildGeese`](../html/auroran.html#Auroran3FromWildGeese)

---

<a id="Auroran4"></a>
<a id="auroran4"></a>
### [mission] mïsn/crön **656** — Auroran 4 (656): Take Bazara to Dominance

← prev (doc): [Auroran 3 (687)](auroran.md#auroran3fromwildgeese) | next (doc): [mïsn 801](auroran.md#auroranlink801) →

| Field | Value |
|---|---|
| Available from | Skye (181) in Murasaki (154) |
| Travel to | N/A |
| Return to | Dominance (353) in Heraan Cov (337) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b203 & b511) & !(b204 \| b2)` | — |
| `OnRefuse` | `!b511` | — |
| `OnAbort` | `!b511` | — |

- **id**: `auroran#Auroran4`
- **html**: [`auroran.html#Auroran4`](../html/auroran.html#Auroran4)

---

<a id="AuroranLink801"></a>
<a id="auroranlink801"></a>
### [link_mission] mïsn/crön **801** — Auroran Link (801): Find Kuron

← prev (doc): [Auroran 4 (656)](auroran.md#auroran4) | next (doc): [Auroran 5 (657)](auroran.md#auroran5) →

| Field | Value |
|---|---|
| Return to | Heraan (360) in Heraan (344) |

- **id**: `auroran#AuroranLink801`
- **html**: [`auroran.html#AuroranLink801`](../html/auroran.html#AuroranLink801)

---

<a id="Auroran5"></a>
<a id="auroran5"></a>
### [mission] mïsn/crön **657** — Auroran 5 (657): Defeat Fellow Initiates

← prev (doc): [mïsn 801](auroran.md#auroranlink801) | next (doc): [Auroran 6 (658)](auroran.md#auroran6) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Laok (329) |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 40 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b204 & b511) & !b205` | — |
| `OnRefuse` | `!b511` | — |
| `OnAbort` | `!b511` | — |

- **id**: `auroran#Auroran5`
- **html**: [`auroran.html#Auroran5`](../html/auroran.html#Auroran5)

---

<a id="Auroran6"></a>
<a id="auroran6"></a>
### [mission] mïsn/crön **658** — Auroran 6 (658): Head to Gungungun to be Initiated

← prev (doc): [Auroran 5 (657)](auroran.md#auroran5) | next (doc): [Auroran Link From Bounty Hunter](auroran.md#auroranlinkfrombountyhunter) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Gungungun (384) in Sect (372) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 150 |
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
| `AvailBits` | `b205 & !b206` | — |

- **id**: `auroran#Auroran6`
- **html**: [`auroran.html#Auroran6`](../html/auroran.html#Auroran6)

---

<a id="AuroranLinkFromBountyHunter"></a>
<a id="auroranlinkfrombountyhunter"></a>
### [other] Auroran Link From Bounty Hunter

← prev (doc): [Auroran 6 (658)](auroran.md#auroran6) | next (doc): [Auroran 3 (691)](auroran.md#auroran3frombountyhunter) →

- **id**: `auroran#AuroranLinkFromBountyHunter`
- **html**: [`auroran.html#AuroranLinkFromBountyHunter`](../html/auroran.html#AuroranLinkFromBountyHunter)

---

<a id="Auroran3FromBountyHunter"></a>
<a id="auroran3frombountyhunter"></a>
### [mission] mïsn/crön **691** — Auroran 3 (691): Take Plans to Bazara

← prev (doc): [Auroran Link From Bounty Hunter](auroran.md#auroranlinkfrombountyhunter) | next (doc): [Auroran 4 (692)](auroran.md#auroran4frombountyhunter) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Skye (181) in Murasaki (154) |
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
| Pay Value | 25000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |
| Notes | From Bounty Hunter storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b200 & b2) & !b203` | — |
| `OnRefuse` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [bountyhunter](bountyhunter.md)

**Inbound from**
- [mïsn 266](bountyhunter.md#bountyhunterauroran) — `OnSuccess`

- **id**: `auroran#Auroran3FromBountyHunter`
- **html**: [`auroran.html#Auroran3FromBountyHunter`](../html/auroran.html#Auroran3FromBountyHunter)

---

<a id="Auroran4FromBountyHunter"></a>
<a id="auroran4frombountyhunter"></a>
### [mission] mïsn/crön **692** — Auroran 4 (692): Take Bazara to Dominance

← prev (doc): [Auroran 3 (691)](auroran.md#auroran3frombountyhunter) | next (doc): [mïsn 789](auroran.md#auroranlink789) →

| Field | Value |
|---|---|
| Available from | Skye (181) in Murasaki (154) |
| Travel to | N/A |
| Return to | Dominance (353) in Heraan Cov (337) |
| Ship Location | Initial Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |
| Notes | From Bounty Hunter storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b203 & b511) & (!b206 & b200)` | — |
| `OnRefuse` | `!b511` | — |
| `OnAbort` | `!b511` | — |

**References**
- via Notes: [bountyhunter](bountyhunter.md)

- **id**: `auroran#Auroran4FromBountyHunter`
- **html**: [`auroran.html#Auroran4FromBountyHunter`](../html/auroran.html#Auroran4FromBountyHunter)

---

<a id="AuroranLink789"></a>
<a id="auroranlink789"></a>
### [link_mission] mïsn/crön **789** — Auroran Link (789): Head to Heraan

← prev (doc): [Auroran 4 (692)](auroran.md#auroran4frombountyhunter) | next (doc): [Auroran 7 (659)](auroran.md#auroran7) →

| Field | Value |
|---|---|
| Return to | Heraan (360) in Heraan (344) |

- **id**: `auroran#AuroranLink789`
- **html**: [`auroran.html#AuroranLink789`](../html/auroran.html#AuroranLink789)

---

<a id="Auroran7"></a>
<a id="auroran7"></a>
### [mission] mïsn/crön **659** — Auroran 7 (659): Receive Training from Karlaekaar

← prev (doc): [mïsn 789](auroran.md#auroranlink789) | next (doc): [mïsn 788](auroran.md#auroranlink788) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Arabus (298) in Caryo (270) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b206 & !b207` | — |

- **id**: `auroran#Auroran7`
- **html**: [`auroran.html#Auroran7`](../html/auroran.html#Auroran7)

---

<a id="AuroranLink788"></a>
<a id="auroranlink788"></a>
### [link_mission] mïsn/crön **788** — Auroran Link (788): Head to Heraan

← prev (doc): [Auroran 7 (659)](auroran.md#auroran7) | next (doc): [Auroran 8 (660)](auroran.md#auroran8) →

| Field | Value |
|---|---|
| Return to | Heraan (360) in Heraan (344) |

- **id**: `auroran#AuroranLink788@pos35565`
- **html**: [`auroran.html#AuroranLink788`](../html/auroran.html#AuroranLink788)

---

<a id="Auroran8"></a>
<a id="auroran8"></a>
### [mission] mïsn/crön **660** — Auroran 8 (660): Find and Return with Bazara

← prev (doc): [mïsn 788](auroran.md#auroranlink788) | next (doc): [Auroran 8b (780)](auroran.md#auroran8b) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | Syracuse (177) in Galvan (151) |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 20000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b207 & !b208` | — |
| `OnAccept` | `b6723` | — |
| `OnAbort` | `!b6723` | — |

**Inbound from**
- [Auroran 8b (780)](auroran.md#auroran8b) — `Notes`

- **id**: `auroran#Auroran8`
- **html**: [`auroran.html#Auroran8`](../html/auroran.html#Auroran8)

---

<a id="Auroran8b"></a>
<a id="auroran8b"></a>
### [mission] mïsn/crön **780** — Auroran 8b (780): Rumor mission

← prev (doc): [Auroran 8 (660)](auroran.md#auroran8) | next (doc): [Auroran ActionMan 1 & 2 (855,856): Defend Heraan Space](auroran.md#auroranam1) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | Syracuse (177) in Galvan (151) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Optional Mission. This mission is available concurrently with Auroran 8. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b6723 & !b6724` | — |
| `OnSuccess` | `b6724 S802` | — |

**References**
- via Notes: [Auroran 8](auroran.md#auroran8)

- **id**: `auroran#Auroran8b`
- **html**: [`auroran.html#Auroran8b`](../html/auroran.html#Auroran8b)

---

<a id="AuroranAM1"></a>
<a id="auroranam1"></a>
### [other] Auroran ActionMan 1 & 2 (855,856): Defend Heraan Space

← prev (doc): [Auroran 8b (780)](auroran.md#auroran8b) | next (doc): [Auroran 9 (661)](auroran.md#auroran9) →

| Field | Value |
|---|---|
| Available from | Random Family Heraan Gövt (135) Spöb |
| Travel to | N/A |
| Return to | Random Family Heraan Gövt (135) Spöb |
| Ship Location | Return Sÿst |
| Ship Goal | Chase Off |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 25000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 2 |
| Notes | Optional Missions. These missions are no longer available after the successful completion of Auroran 13. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b208 & !b220` | — |

**References**
- via Notes: [Auroran 13](auroran.md#auroran13)

- **id**: `auroran#AuroranAM1`
- **html**: [`auroran.html#AuroranAM1`](../html/auroran.html#AuroranAM1)

---

<a id="Auroran9"></a>
<a id="auroran9"></a>
### [mission] mïsn/crön **661** — Auroran 9 (661): Hunt Down Traitor

← prev (doc): [Auroran ActionMan 1 & 2 (855,856): Defend Heraan Space](auroran.md#auroranam1) | next (doc): [Auroran 9a (662)](auroran.md#auroran9a) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | New England (138) in Wolf 359 (162) |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 150 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 15 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b208 & !b212` | — |
| `OnAccept` | `b209` | — |
| `OnAbort` | `!b209` | — |
| `OnShipDone` | `S813` | — |

**Inbound from**
- [Auroran 9a (662)](auroran.md#auroran9a) — `Notes`
- [Auroran 9b (663)](auroran.md#auroran9b) — `Notes`

- **id**: `auroran#Auroran9`
- **html**: [`auroran.html#Auroran9`](../html/auroran.html#Auroran9)

---

<a id="Auroran9a"></a>
<a id="auroran9a"></a>
### [mission] mïsn/crön **662** — Auroran 9a (662): Rumourmill - Moash Space

← prev (doc): [Auroran 9 (661)](auroran.md#auroran9) | next (doc): [Auroran 9b (663)](auroran.md#auroran9b) →

| Field | Value |
|---|---|
| Available from | Random Family Moash Gövt (131) Spöb |
| Travel to | N/A |
| Return to | N/A |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 0 |
| Notes | Optional Mission. This mission is available concurrently with Auroran 9. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b209 & !(b210 \| b212)` | — |
| `OnAccept` | `b210` | — |

**References**
- via Notes: [Auroran 9](auroran.md#auroran9)

- **id**: `auroran#Auroran9a`
- **html**: [`auroran.html#Auroran9a`](../html/auroran.html#Auroran9a)

---

<a id="Auroran9b"></a>
<a id="auroran9b"></a>
### [mission] mïsn/crön **663** — Auroran 9b (663): Rumourmill - Fed Space

← prev (doc): [Auroran 9a (662)](auroran.md#auroran9a) | next (doc): [Auroran 10 (664)](auroran.md#auroran10) →

| Field | Value |
|---|---|
| Available from | Random Federation Gövt (128) Spöb |
| Travel to | N/A |
| Return to | New England (138) in Wolf 359 (162) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 0 |
| Notes | Optional Mission. This mission is available concurrently with Auroran 9. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b209 & !(b211 \| b212)` | — |
| `OnAccept` | `b211` | — |
| `OnSuccess` | `S802` | — |
| `OnAbort` | `!b211` | — |

**References**
- via Notes: [Auroran 9](auroran.md#auroran9)

- **id**: `auroran#Auroran9b`
- **html**: [`auroran.html#Auroran9b`](../html/auroran.html#Auroran9b)

---

<a id="Auroran10"></a>
<a id="auroran10"></a>
### [mission] mïsn/crön **664** — Auroran 10 (664): Find and Destroy Supply Fleet

← prev (doc): [Auroran 9b (663)](auroran.md#auroran9b) | next (doc): [Auroran 11 (665)](auroran.md#auroran11) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Xante (376) |
| Ship Goal | Board |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 500 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b212 & !b213` | — |

- **id**: `auroran#Auroran10`
- **html**: [`auroran.html#Auroran10`](../html/auroran.html#Auroran10)

---

<a id="Auroran11"></a>
<a id="auroran11"></a>
### [mission] mïsn/crön **665** — Auroran 11 (665): Cause Havoc for Dani

← prev (doc): [Auroran 10 (664)](auroran.md#auroran10) | next (doc): [Auroran 12 (666)](auroran.md#auroran12) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Dani Himear (302) |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 700 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Rimerta (142) |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |
| Notes | This is the Main Auroran Thread and runs concurrently with the Off-shoot thread to the right. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b213 & !b214` | — |
| `OnAccept` | `S792` | — |
| `OnAbort` | `A792` | — |
| `OnShipDone` | `Q25052` | — |

- **id**: `auroran#Auroran11`
- **html**: [`auroran.html#Auroran11`](../html/auroran.html#Auroran11)

---

<a id="Auroran12"></a>
<a id="auroran12"></a>
### [mission] mïsn/crön **666** — Auroran 12 (666): Start Dechtakars Service

← prev (doc): [Auroran 11 (665)](auroran.md#auroran11) | next (doc): [Auroran 12a (667)](auroran.md#auroran12a) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Rimerta (335) in Pimen (312) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 35% |
| Legal Record | 0 |
| Combat Rating | 700 |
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
| `AvailBits` | `b214 & !b215` | — |

- **id**: `auroran#Auroran12`
- **html**: [`auroran.html#Auroran12`](../html/auroran.html#Auroran12)

---

<a id="Auroran12a"></a>
<a id="auroran12a"></a>
### [mission] mïsn/crön **667** — Auroran 12a (667): Destroy Pirate Menace

← prev (doc): [Auroran 12 (666)](auroran.md#auroran12) | next (doc): [Auroran 12b (668)](auroran.md#auroran12b) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | Kont (315) in Kontik (285) |
| Return to | Dani (325) in Dani (298) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 700 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10000 |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 5 |
| Notes | Refusing, Failing or Aborting this mission triggers the Dechtakar Service Re-Availability cron (220). |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b215 & !(b216 \| b217)` | — |
| `OnAccept` | `S793` | — |
| `OnRefuse` | `b217` | — |
| `OnFailure` | `b217 A793` | — |
| `OnAbort` | `b217 A793` | — |

**Inbound from**
- [mïsn 220](auroran.md#resid-220-dechtakar_service_re-availabil) — `Notes`

- **id**: `auroran#Auroran12a`
- **html**: [`auroran.html#Auroran12a`](../html/auroran.html#Auroran12a)

---

<a id="Auroran12b"></a>
<a id="auroran12b"></a>
### [mission] mïsn/crön **668** — Auroran 12b (668): Escort Moash Dignitary

← prev (doc): [Auroran 12a (667)](auroran.md#auroran12a) | next (doc): [Auroran Off-shoot 1 (734)](auroran.md#auroranos1) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | N/A |
| Return to | Auroran LP I (333) in SPC-1421 (308) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 700 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10000 |
| Comp Govt. | Rimerta (142) |
| Comp Legal Reward | 5 |
| Notes | Refusing, Failing or Aborting this mission triggers the Dechtakar Service Re-Availability cron (220). |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b216 & !(b218 \| b217)` | — |
| `OnRefuse` | `b217` | — |
| `OnFailure` | `b217` | — |
| `OnAbort` | `b217` | — |

**Inbound from**
- [mïsn 220](auroran.md#resid-220-dechtakar_service_re-availabil) — `Notes`

- **id**: `auroran#Auroran12b`
- **html**: [`auroran.html#Auroran12b`](../html/auroran.html#Auroran12b)

---

<a id="AuroranOS1"></a>
<a id="auroranos1"></a>
### [mission] mïsn/crön **734** — Auroran Off-shoot 1 (734): Rescue Heraan Spy

← prev (doc): [Auroran 12b (668)](auroran.md#auroran12b) | next (doc): [Auroran Off-shoot 1b (735)](auroran.md#auroranos1b) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Moash (380) in Moash (366) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 25% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any Non-cargo |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |
| Notes | This is the initial mission of a side thread and must be started before the successful completion of Auroran 13. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b213 & !(b220 \| b154)` | — |
| `OnRefuse` | `b154` | — |
| `OnFailure` | `b154` | — |
| `OnAbort` | `b154` | — |

**References**
- via Notes: [Auroran 13](auroran.md#auroran13)

- **id**: `auroran#AuroranOS1`
- **html**: [`auroran.html#AuroranOS1`](../html/auroran.html#AuroranOS1)

---

<a id="AuroranOS1b"></a>
<a id="auroranos1b"></a>
### [mission] mïsn/crön **735** — Auroran Off-shoot 1b (735): Rescue Heraan Spy

← prev (doc): [Auroran Off-shoot 1 (734)](auroran.md#auroranos1) | next (doc): [Auroran Off-shoot 2 (736)](auroran.md#auroranos2) →

| Field | Value |
|---|---|
| Available from | Moash (380) in Moash (366) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Initial Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any Non-cargo |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b155 & !b156` | — |
| `OnAccept` | `Q25049` | — |

- **id**: `auroran#AuroranOS1b`
- **html**: [`auroran.html#AuroranOS1b`](../html/auroran.html#AuroranOS1b)

---

<a id="AuroranOS2"></a>
<a id="auroranos2"></a>
### [mission] mïsn/crön **736** — Auroran Off-shoot 2 (736): Steal Jamming Technology

← prev (doc): [Auroran Off-shoot 1b (735)](auroran.md#auroranos1b) | next (doc): [Auroran Off-shoot 3 (737)](auroran.md#auroranos3) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | Menin (149) in Lesten (167) |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any Non-cargo |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b156 & !(b157 \| (b170 \| b223))` | — |

- **id**: `auroran#AuroranOS2`
- **html**: [`auroran.html#AuroranOS2`](../html/auroran.html#AuroranOS2)

---

<a id="AuroranOS3"></a>
<a id="auroranos3"></a>
### [mission] mïsn/crön **737** — Auroran Off-shoot 3 (737): Destroy Moash Fleet

← prev (doc): [Auroran Off-shoot 2 (736)](auroran.md#auroranos2) | next (doc): [Auroran Off-shoot 4 (739)](auroran.md#auroranos4) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Auroran LP I (333) in SPC-1421 (308) |
| Ship Location | Return Sÿst |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b157 & !(b158 \| b223)` | — |
| `OnAccept` | `G441 S738` | — |
| `OnAbort` | `A738` | — |

- **id**: `auroran#AuroranOS3`
- **html**: [`auroran.html#AuroranOS3`](../html/auroran.html#AuroranOS3)

---

<a id="AuroranOS4"></a>
<a id="auroranos4"></a>
### [mission] mïsn/crön **739** — Auroran Off-shoot 4 (739): Destroy Federation Fleet

← prev (doc): [Auroran Off-shoot 3 (737)](auroran.md#auroranos3) | next (doc): [Auroran 12c (669)](auroran.md#auroran12c) →

| Field | Value |
|---|---|
| Available from | Auroran LP I (333) in SPC-1421 (308) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Initial Sÿst |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 10 |
| Notes | This is the last mission of the first Auroran Off-shoot. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b158 & !(b159 \| b223)` | — |
| `OnAccept` | `S740` | — |
| `OnSuccess` | `b159` | — |
| `OnAbort` | `A740` | — |

- **id**: `auroran#AuroranOS4`
- **html**: [`auroran.html#AuroranOS4`](../html/auroran.html#AuroranOS4)

---

<a id="Auroran12c"></a>
<a id="auroran12c"></a>
### [mission] mïsn/crön **669** — Auroran 12c (669): Battle with Wild Geese

← prev (doc): [Auroran Off-shoot 4 (739)](auroran.md#auroranos4) | next (doc): [Auroran 12c (688)](auroran.md#auroran 012c - if done wild geese) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | N/A |
| Return to | Auroran LP II (336) in Freya (313) |
| Ship Location | Return Sÿst |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 700 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10000 |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 10 |
| Notes | Refusing, Failing or Aborting this mission triggers the Dechtakar Service Re-Availability cron (220). |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b218 & !b800) & !(b219 \| b217)` | — |
| `OnAccept` | `S793` | — |
| `OnRefuse` | `b217` | — |
| `OnFailure` | `b217 A793` | — |
| `OnAbort` | `b217 A793` | — |

**Inbound from**
- [mïsn 220](auroran.md#resid-220-dechtakar_service_re-availabil) — `Notes`

- **id**: `auroran#Auroran12c`
- **html**: [`auroran.html#Auroran12c`](../html/auroran.html#Auroran12c)

---

<a id="Auroran 012c - if done Wild Geese"></a>
<a id="auroran 012c - if done wild geese"></a>
### [mission] mïsn/crön **688** — Auroran 12c (688): Battle with Wild Geese

← prev (doc): [Auroran 12c (669)](auroran.md#auroran12c) | next (doc): [mïsn 788](auroran.md#auroranlink788) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | N/A |
| Return to | Auroran LP II (336) in Freya (313) |
| Ship Location | Player Location |
| Ship Goal | Escort |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 1500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10000 |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 5 |
| Notes | From Wild Geese storyline. Refusing, Failing or Aborting this mission triggers the Dechtakar Service Re-Availability cron (220). |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(b218 & b800) & !(b219 \| b217)` | — |
| `OnRefuse` | `b217` | — |
| `OnFailure` | `b217` | — |
| `OnAbort` | `b217` | — |

**References**
- via Notes: [wildgeese](wildgeese.md)

- **id**: `auroran#Auroran 012c - if done Wild Geese`
- **html**: [`auroran.html#Auroran 012c - if done Wild Geese`](../html/auroran.html#Auroran 012c - if done Wild Geese)

---

<a id="AuroranLink788"></a>
<a id="auroranlink788"></a>
### [link_mission] mïsn/crön **788** — Auroran Link (788): Head to Heraan

← prev (doc): [Auroran 12c (688)](auroran.md#auroran 012c - if done wild geese) | next (doc): [Auroran 13 (670)](auroran.md#auroran13) →

| Field | Value |
|---|---|
| Return to | Heraan (360) in Heraan (344) |

- **id**: `auroran#AuroranLink788@pos92321`
- **html**: [`auroran.html#AuroranLink788`](../html/auroran.html#AuroranLink788)

---

<a id="Auroran13"></a>
<a id="auroran13"></a>
### [mission] mïsn/crön **670** — Auroran 13 (670): Fight Duel for House Honor

← prev (doc): [mïsn 788](auroran.md#auroranlink788) | next (doc): [mïsn 220](auroran.md#resid-220-dechtakar_service_re-availabil) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Grip (275) |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 700 |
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
| `AvailBits` | `b219 & !b220` | — |
| `OnShipDone` | `b8892` | — |

**Inbound from**
- [Auroran ActionMan 1 & 2 (855,856): Defend Heraan Space](auroran.md#auroranam1) — `Notes`
- [Auroran Off-shoot 1 (734)](auroran.md#auroranos1) — `Notes`

- **id**: `auroran#Auroran13`
- **html**: [`auroran.html#Auroran13`](../html/auroran.html#Auroran13)

---

<a id="resid-220-Dechtakar_Service_Re-Availabil"></a>
<a id="resid-220-dechtakar_service_re-availabil"></a>
### [cron] mïsn/crön **220** — Dechtakar Service Re-Availability cron (220)

← prev (doc): [Auroran 13 (670)](auroran.md#auroran13) | next (doc): [mïsn 796](auroran.md#auroran dechtakar service re-start) →

| Field | Value |
|---|---|
| Pre-Holdoff | 120 days |
| OnEnd | b5999 |
| Notes | Refusing, Failing or Aborting any of the Dechtakar missions (Auroran 12a, 12b and 12c) starts this cron. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `b5999` | — |

**References**
- via Notes: [12a](auroran.md#auroran12a)
- via Notes: [12b](auroran.md#auroran12b)
- via Notes: [12c](auroran.md#auroran12c)

- **id**: `auroran#resid-220-Dechtakar_Service_Re-Availabil`

---

<a id="Auroran Dechtakar Service re-start"></a>
<a id="auroran dechtakar service re-start"></a>
### [node] mïsn/crön **796** — Dechtakar Service re-start (796): Redeem Yourself

← prev (doc): [mïsn 220](auroran.md#resid-220-dechtakar_service_re-availabil) | next (doc): [Auroran 14 (671)](auroran.md#auroran14) →

| Field | Value |
|---|---|
| Available from | Random Auroran Empire Gövt (129) Spöb |
| Travel to | N/A |
| Return to | Rimerta (335) in Pimen (312) |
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
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | Successful completion of this mission returns mission flow to whichever Dechtakar mission was Refused, Failed or Aborted. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b5999` | — |
| `OnRefuse` | `!b5999` | — |
| `OnSuccess` | `!b217 !b5999` | — |
| `OnFailure` | `!b5999` | — |
| `OnAbort` | `!b5999` | — |

- **id**: `auroran#Auroran Dechtakar Service re-start`
- **html**: [`auroran.html#Auroran Dechtakar Service re-start`](../html/auroran.html#Auroran Dechtakar Service re-start)

---

<a id="Auroran14"></a>
<a id="auroran14"></a>
### [mission] mïsn/crön **671** — Auroran 14 (671): Make a Name for 'The Pack'

← prev (doc): [mïsn 796](auroran.md#auroran dechtakar service re-start) | next (doc): [Auroran 15 (672)](auroran.md#auroran15) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Sol (130) |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 700 |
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
| `AvailBits` | `b220 & !b221` | — |
| `OnAccept` | `K140 S803` | — |
| `OnAbort` | `A803` | — |
| `OnShipDone` | `Q25056 b8890` | — |

- **id**: `auroran#Auroran14`
- **html**: [`auroran.html#Auroran14`](../html/auroran.html#Auroran14)

---

<a id="Auroran15"></a>
<a id="auroran15"></a>
### [mission] mïsn/crön **672** — Auroran 15 (672): Meet With Eiric

← prev (doc): [Auroran 14 (671)](auroran.md#auroran14) | next (doc): [Auroran 16 (673)](auroran.md#auroran16) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Viking (157) in Tichel (129) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 1300 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b221 & !b222` | — |

- **id**: `auroran#Auroran15`
- **html**: [`auroran.html#Auroran15`](../html/auroran.html#Auroran15)

---

<a id="Auroran16"></a>
<a id="auroran16"></a>
### [mission] mïsn/crön **673** — Auroran 16 (673): Return to Heraan

← prev (doc): [Auroran 15 (672)](auroran.md#auroran15) | next (doc): [Auroran 17 (674)](auroran.md#auroran17) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 2500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b222 & !b223` | — |

- **id**: `auroran#Auroran16`
- **html**: [`auroran.html#Auroran16`](../html/auroran.html#Auroran16)

---

<a id="Auroran17"></a>
<a id="auroran17"></a>
### [mission] mïsn/crön **674** — Auroran 17 (674): Fight to be Thurokiir

← prev (doc): [Auroran 16 (673)](auroran.md#auroran16) | next (doc): [Auroran ActionMan 3 (857)](auroran.md#auroranam3) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Initial Sÿst |
| Ship Goal | Disable |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 2500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 50 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b223 & !b224` | — |

- **id**: `auroran#Auroran17`
- **html**: [`auroran.html#Auroran17`](../html/auroran.html#Auroran17)

---

<a id="AuroranAM3"></a>
<a id="auroranam3"></a>
### [mission] mïsn/crön **857** — Auroran ActionMan 3 (857): Lead Raid on Moash

← prev (doc): [Auroran 17 (674)](auroran.md#auroran17) | next (doc): [Auroran 18 (675)](auroran.md#auroran18) →

| Field | Value |
|---|---|
| Available from | Random Family Heraan Gövt (135) Spöb |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Moash (366) |
| Ship Goal | Chase Off |
| Location | Mission Computer |
| Random | 40% |
| Legal Record | 0 |
| Combat Rating | 700 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 50000 |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |
| Notes | Optional Mission. Due to a bug (up through 1.0.7), this mission is not available. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b224 & !b220` | — |
| `OnAccept` | `S858` | — |
| `OnSuccess` | `A858` | — |
| `OnAbort` | `A858` | — |

- **id**: `auroran#AuroranAM3`
- **html**: [`auroran.html#AuroranAM3`](../html/auroran.html#AuroranAM3)

---

<a id="Auroran18"></a>
<a id="auroran18"></a>
### [mission] mïsn/crön **675** — Auroran 18 (675): Meet With Hune

← prev (doc): [Auroran ActionMan 3 (857)](auroran.md#auroranam3) | next (doc): [Auroran 19 (676)](auroran.md#auroran19) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Rimerta (335) in Pimen (312) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 2500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |
| Notes | This is the Main Auroran Thread and runs concurrently with the Off-shoot thread to the right. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b224 & !b225` | — |

- **id**: `auroran#Auroran18`
- **html**: [`auroran.html#Auroran18`](../html/auroran.html#Auroran18)

---

<a id="Auroran19"></a>
<a id="auroran19"></a>
### [mission] mïsn/crön **676** — Auroran 19 (676): Observe Auroran Border

← prev (doc): [Auroran 18 (675)](auroran.md#auroran18) | next (doc): [mïsn 788](auroran.md#auroranlink788) →

| Field | Value |
|---|---|
| Available from | Rimerta (335) in Pimen (312) |
| Travel to | N/A |
| Return to | Auroran LP V (347) in Unin (327) |
| Ship Location | SPC-1421 (765) |
| Ship Goal | Observe |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 2500 |
| Ship Type | Any |
| Cargo | 1 ton |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b225 & !b226` | — |
| `OnAccept` | `b995` | — |
| `OnAbort` | `!b995` | — |

- **id**: `auroran#Auroran19`
- **html**: [`auroran.html#Auroran19`](../html/auroran.html#Auroran19)

---

<a id="AuroranLink788"></a>
<a id="auroranlink788"></a>
### [link_mission] mïsn/crön **788** — Auroran Link (788): Head to Heraan

← prev (doc): [Auroran 19 (676)](auroran.md#auroran19) | next (doc): [Auroran 20 (677)](auroran.md#auroran20) →

| Field | Value |
|---|---|
| Return to | Heraan (360) in Heraan (344) |

- **id**: `auroran#AuroranLink788@pos122103`
- **html**: [`auroran.html#AuroranLink788`](../html/auroran.html#AuroranLink788)

---

<a id="Auroran20"></a>
<a id="auroran20"></a>
### [mission] mïsn/crön **677** — Auroran 20 (677): Defend Heraan Honor

← prev (doc): [mïsn 788](auroran.md#auroranlink788) | next (doc): [Auroran 21 (678)](auroran.md#auroran21) →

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
| Combat Rating | 2500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 10 |
| Notes | Unregistered cutoff. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(p0 & b226) & !b227` | — |

- **id**: `auroran#Auroran20`
- **html**: [`auroran.html#Auroran20`](../html/auroran.html#Auroran20)

---

<a id="Auroran21"></a>
<a id="auroran21"></a>
### [mission] mïsn/crön **678** — Auroran 21 (678): Defend Heraan Space

← prev (doc): [Auroran 20 (677)](auroran.md#auroran20) | next (doc): [Auroran 22 (679)](auroran.md#auroran22) →

| Field | Value |
|---|---|
| Available from | Aurora (338) in Aurora (315) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Vantra (347) |
| Ship Goal | Destroy |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 2500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 50 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b227) & !b228` | — |

**Inbound from**
- [Auroran Off-shoot 5 (741)](auroran.md#auroranos5) — `Notes`

- **id**: `auroran#Auroran21`
- **html**: [`auroran.html#Auroran21`](../html/auroran.html#Auroran21)

---

<a id="Auroran22"></a>
<a id="auroran22"></a>
### [mission] mïsn/crön **679** — Auroran 22 (679): Duel with Moash Thurokiir

← prev (doc): [Auroran 21 (678)](auroran.md#auroran21) | next (doc): [Auroran 23 (680)](auroran.md#auroran23) →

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
| Combat Rating | 10000 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Nil'kemorya (147) and Allies |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 50 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b228) & !b229` | — |

- **id**: `auroran#Auroran22`
- **html**: [`auroran.html#Auroran22`](../html/auroran.html#Auroran22)

---

<a id="Auroran23"></a>
<a id="auroran23"></a>
### [mission] mïsn/crön **680** — Auroran 23 (680): Speak With Polaris

← prev (doc): [Auroran 22 (679)](auroran.md#auroran22) | next (doc): [mïsn 804](auroran.md#auroranlink804) →

| Field | Value |
|---|---|
| Available from | Aurora (439) in Aurora (603) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 10000 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Auroran Empire (129) and Allies |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 30 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b229) & !b230` | — |

- **id**: `auroran#Auroran23`
- **html**: [`auroran.html#Auroran23`](../html/auroran.html#Auroran23)

---

<a id="AuroranLink804"></a>
<a id="auroranlink804"></a>
### [link_mission] mïsn/crön **804** — Auroran Link (804): Head to Goliath

← prev (doc): [Auroran 23 (680)](auroran.md#auroran23) | next (doc): [Auroran 24 (681)](auroran.md#auroran24) →

| Field | Value |
|---|---|
| Return to | Goliath (217) in South Manchester (198) |

- **id**: `auroran#AuroranLink804`
- **html**: [`auroran.html#AuroranLink804`](../html/auroran.html#AuroranLink804)

---

<a id="Auroran24"></a>
<a id="auroran24"></a>
### [mission] mïsn/crön **681** — Auroran 24 (681): Return to Aurora

← prev (doc): [mïsn 804](auroran.md#auroranlink804) | next (doc): [Auroran 25 (682)](auroran.md#auroran25) →

| Field | Value |
|---|---|
| Available from | Goliath (217) in South Manchester (198) |
| Travel to | N/A |
| Return to | Aurora (439) in Aurora (603) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 10000 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 20 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b230) & !b231` | — |

- **id**: `auroran#Auroran24`
- **html**: [`auroran.html#Auroran24`](../html/auroran.html#Auroran24)

---

<a id="Auroran25"></a>
<a id="auroran25"></a>
### [mission] mïsn/crön **682** — Auroran 25 (682): Meet with Mu'Randa

← prev (doc): [Auroran 24 (681)](auroran.md#auroran24) | next (doc): [Auroran 26 (683)](auroran.md#auroran26) →

| Field | Value |
|---|---|
| Available from | Aurora (439) in Aurora (603) |
| Travel to | N/A |
| Return to | Nil'ar Kemorya (232) in Nil'kemorya (218) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 12500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b231) & !b232` | — |

- **id**: `auroran#Auroran25`
- **html**: [`auroran.html#Auroran25`](../html/auroran.html#Auroran25)

---

<a id="Auroran26"></a>
<a id="auroran26"></a>
### [mission] mïsn/crön **683** — Auroran 26 (683): Meet with Frandall

← prev (doc): [Auroran 25 (682)](auroran.md#auroran25) | next (doc): [Auroran Off-shoot 5 (741)](auroran.md#auroranos5) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Goliath (217) in South Manchester (198) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 12500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b232) & !b233` | — |

- **id**: `auroran#Auroran26`
- **html**: [`auroran.html#Auroran26`](../html/auroran.html#Auroran26)

---

<a id="AuroranOS5"></a>
<a id="auroranos5"></a>
### [mission] mïsn/crön **741** — Auroran Off-shoot 5 (741): Rescue Heraan Operatives

← prev (doc): [Auroran 26 (683)](auroran.md#auroran26) | next (doc): [Auroran Off-shoot 7 (742)](auroran.md#auroranos7) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | Arcturus (138) |
| Ship Goal | Board |
| Location | Main Spaceport |
| Random | 45% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | 35 days |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |
| Notes | This mission must be started before the successful completion of Auroran 21. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b224 & !(b228 \| b160)` | — |
| `OnRefuse` | `b160` | — |
| `OnFailure` | `b160` | — |
| `OnAbort` | `b160` | — |

**References**
- via Notes: [Auroran 21](auroran.md#auroran21)

- **id**: `auroran#AuroranOS5`
- **html**: [`auroran.html#AuroranOS5`](../html/auroran.html#AuroranOS5)

---

<a id="AuroranOS7"></a>
<a id="auroranos7"></a>
### [mission] mïsn/crön **742** — Auroran Off-shoot 7 (742): Rescue Vell-os Slaves

← prev (doc): [Auroran Off-shoot 5 (741)](auroran.md#auroranos5) | next (doc): [Auroran Off-shoot 7b (743)](auroran.md#auroranos7b) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
| Travel to | N/A |
| Return to | Syracuse (177) in Galvan (151) |
| Ship Location | Travel Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | N/A |
| Comp Legal Reward | N/A |
| Notes | There is no Auroran Off-shoot 6. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b161 & !(b162 \| b677)` | — |

- **id**: `auroran#AuroranOS7`
- **html**: [`auroran.html#AuroranOS7`](../html/auroran.html#AuroranOS7)

---

<a id="AuroranOS7b"></a>
<a id="auroranos7b"></a>
### [mission] mïsn/crön **743** — Auroran Off-shoot 7b (743): Rescue Vell-os Slaves

← prev (doc): [Auroran Off-shoot 7 (742)](auroran.md#auroranos7) | next (doc): [Auroran Off-shoot 8 (744)](auroran.md#auroranos8) →

| Field | Value |
|---|---|
| Available from | Syracuse (177) in Galvan (151) |
| Travel to | N/A |
| Return to | Tranquility (354) in Heraan Malo (338) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b677 & !b162` | — |

- **id**: `auroran#AuroranOS7b`
- **html**: [`auroran.html#AuroranOS7b`](../html/auroran.html#AuroranOS7b)

---

<a id="AuroranOS8"></a>
<a id="auroranos8"></a>
### [mission] mïsn/crön **744** — Auroran Off-shoot 8 (744): Take Vell-os to Korell

← prev (doc): [Auroran Off-shoot 7b (743)](auroran.md#auroranos7b) | next (doc): [Auroran Off-shoot 9 (745)](auroran.md#auroranos9) →

| Field | Value |
|---|---|
| Available from | Tranquility (354) in Heraan Malo (338) |
| Travel to | N/A |
| Return to | Korell (407) in Korell (414) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | Clean Record |
| Pay Value | Nil'kemorya (147) and Allies |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 30 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b162 & !b163` | — |

- **id**: `auroran#AuroranOS8`
- **html**: [`auroran.html#AuroranOS8`](../html/auroran.html#AuroranOS8)

---

<a id="AuroranOS9"></a>
<a id="auroranos9"></a>
### [mission] mïsn/crön **745** — Auroran Off-shoot 9 (745): Take Vell-os to Polaris

← prev (doc): [Auroran Off-shoot 8 (744)](auroran.md#auroranos8) | next (doc): [Auroran Off-shoot 10 (746)](auroran.md#auroranos10) →

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Nil'a Mjolnir (220) in Mjolnir (206) |
| Ship Location | Return Sÿst |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Vell-os (136) |
| Comp Legal Reward | 50 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b163 & !b164` | — |

- **id**: `auroran#AuroranOS9`
- **html**: [`auroran.html#AuroranOS9`](../html/auroran.html#AuroranOS9)

---

<a id="AuroranOS10"></a>
<a id="auroranos10"></a>
### [mission] mïsn/crön **746** — Auroran Off-shoot 10 (746): Take Vell-os to Kel'ar Iy

← prev (doc): [Auroran Off-shoot 9 (745)](auroran.md#auroranos9) | next (doc): [mïsn 814](auroran.md#auroranlink814) →

| Field | Value |
|---|---|
| Available from | Nil'a Mjolnir (220) in Mjolnir (206) |
| Travel to | N/A |
| Return to | Kel'ar Iy (254) in Kel'ariy (237) |
| Ship Location | Player Location |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 0 |
| Ship Type | Any |
| Cargo | 4 tons |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Polaris (130) |
| Comp Legal Reward | 30 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b164 & !b165` | — |

- **id**: `auroran#AuroranOS10`
- **html**: [`auroran.html#AuroranOS10`](../html/auroran.html#AuroranOS10)

---

<a id="AuroranLink814"></a>
<a id="auroranlink814"></a>
### [link_mission] mïsn/crön **814** — Auroran Link (814): Take Datacubes Back to Heraan

← prev (doc): [Auroran Off-shoot 10 (746)](auroran.md#auroranos10) | next (doc): [Auroran Off-shoot 11 (747)](auroran.md#auroran off-shoot 011) →

| Field | Value |
|---|---|
| Return to | Heraan (360) in Heraan (344) |
| Cargo | 1 ton |

- **id**: `auroran#AuroranLink814`
- **html**: [`auroran.html#AuroranLink814`](../html/auroran.html#AuroranLink814)

---

<a id="Auroran Off-shoot 011"></a>
<a id="auroran off-shoot 011"></a>
### [mission] mïsn/crön **747** — Auroran Off-shoot 11 (747): Start mission for Thunderforge cron

← prev (doc): [mïsn 814](auroran.md#auroranlink814) | next (doc): [mïsn 383](auroran.md#resid-383-thunderforge_availability_cron) →

| Field | Value |
|---|---|
| Available from | Heraan (360) in Heraan (344) |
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
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 2 |
| Notes | This is an instantaneous silent mission. It starts the Thunderforge Availability cron (383) immediately upon landing. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b165 & !b166` | — |

- **id**: `auroran#Auroran Off-shoot 011`
- **html**: [`auroran.html#Auroran Off-shoot 011`](../html/auroran.html#Auroran Off-shoot 011)

---

<a id="resid-383-Thunderforge_Availability_cron"></a>
<a id="resid-383-thunderforge_availability_cron"></a>
### [cron] mïsn/crön **383** — Thunderforge Availability cron (383)

← prev (doc): [Auroran Off-shoot 11 (747)](auroran.md#auroran off-shoot 011) | next (doc): [Auroran Off-shoot 12 (748)](auroran.md#auroranos12) →

| Field | Value |
|---|---|
| OnEnd | b167 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `b167` | — |

- **id**: `auroran#resid-383-Thunderforge_Availability_cron`

---

<a id="AuroranOS12"></a>
<a id="auroranos12"></a>
### [mission] mïsn/crön **748** — Auroran Off-shoot 12 (748): Thunderforge Availability

← prev (doc): [mïsn 383](auroran.md#resid-383-thunderforge_availability_cron) | next (doc): [mïsn 384](auroran.md#resid-384-thunderforge_appearance_cron) →

| Field | Value |
|---|---|
| Available from | Random Family Heraan Gövt (135) Spöb |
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
| Comp Govt. | Family Heraan (135) |
| Comp Legal Reward | 0 |
| Notes | Accept/Refuse labels for this mission are "With pleasure" and "I am unworthy" respectively. Accepting this mission grants the Auroran Thunderforge. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b167 & !b168` | — |
| `OnAccept` | `b168 H380 T25044` | — |
| `OnRefuse` | `b168` | — |

- **id**: `auroran#AuroranOS12`
- **html**: [`auroran.html#AuroranOS12`](../html/auroran.html#AuroranOS12)

---

<a id="resid-384-Thunderforge_Appearance_cron"></a>
<a id="resid-384-thunderforge_appearance_cron"></a>
### [cron] mïsn/crön **384** — Thunderforge Appearance cron (384)

← prev (doc): [Auroran Off-shoot 12 (748)](auroran.md#auroranos12) | next (doc): [mïsn 816](auroran.md#auroranlink816) →

| Field | Value |
|---|---|
| OnEnd | b169 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `OnEnd` | `b169` | — |

- **id**: `auroran#resid-384-Thunderforge_Appearance_cron`

---

<a id="AuroranLink816"></a>
<a id="auroranlink816"></a>
### [link_mission] mïsn/crön **816** — Auroran link (816): Head to Aurora

← prev (doc): [mïsn 384](auroran.md#resid-384-thunderforge_appearance_cron) | next (doc): [Auroran 27 (684)](auroran.md#auroran27) →

| Field | Value |
|---|---|
| Return to | Aurora (439) in Aurora (603) |

- **id**: `auroran#AuroranLink816`
- **html**: [`auroran.html#AuroranLink816`](../html/auroran.html#AuroranLink816)

---

<a id="Auroran27"></a>
<a id="auroran27"></a>
### [mission] mïsn/crön **684** — Auroran 27 (684): Meet With Eamon Flannigan

← prev (doc): [mïsn 816](auroran.md#auroranlink816) | next (doc): [Auroran 27 (690,916-918): Meet With Eamon Flannigan](auroran.md#auroran27fromwildgeese) →

| Field | Value |
|---|---|
| Available from | Aurora (439) in Aurora (603) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | HJG-1034 (145) |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 12500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 1 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & (b233 & !b800)) & !b234` | — |

- **id**: `auroran#Auroran27`
- **html**: [`auroran.html#Auroran27`](../html/auroran.html#Auroran27)

---

<a id="Auroran27FromWildGeese"></a>
<a id="auroran27fromwildgeese"></a>
### [other] Auroran 27 (690,916-918): Meet With Eamon Flannigan

← prev (doc): [Auroran 27 (684)](auroran.md#auroran27) | next (doc): [mïsn 790](auroran.md#auroranlink790) →

| Field | Value |
|---|---|
| Available from | Aurora (439) in Aurora (603) |
| Travel to | N/A |
| Return to | New Ireland (507) in Tuatha (763) |
| Ship Location | HJG-1034 (145) |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 12500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 1 |
| Notes | From Wild Geese storyline. |

**References**
- via Notes: [wildgeese](wildgeese.md)

- **id**: `auroran#Auroran27FromWildGeese`
- **html**: [`auroran.html#Auroran27FromWildGeese`](../html/auroran.html#Auroran27FromWildGeese)

---

<a id="AuroranLink790"></a>
<a id="auroranlink790"></a>
### [link_mission] mïsn/crön **790** — Auroran Link (790): Head to New England

← prev (doc): [Auroran 27 (690,916-918): Meet With Eamon Flannigan](auroran.md#auroran27fromwildgeese) | next (doc): [Auroran 28 (685)](auroran.md#auroran28) →

| Field | Value |
|---|---|
| Return to | New England (138) in Wolf 359 (162) |

- **id**: `auroran#AuroranLink790`
- **html**: [`auroran.html#AuroranLink790`](../html/auroran.html#AuroranLink790)

---

<a id="Auroran28"></a>
<a id="auroran28"></a>
### [mission] mïsn/crön **685** — Auroran 28 (685): Assassinate Krane

← prev (doc): [mïsn 790](auroran.md#auroranlink790) | next (doc): [Auroran 29 (686)](auroran.md#auroran29) →

| Field | Value |
|---|---|
| Available from | New England (138) in Wolf 359 (162) |
| Travel to | N/A |
| Return to | N/A |
| Ship Location | Initial Sÿst |
| Ship Goal | Destroy |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 12500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 25 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b234) & !b235` | — |

- **id**: `auroran#Auroran28`
- **html**: [`auroran.html#Auroran28`](../html/auroran.html#Auroran28)

---

<a id="Auroran29"></a>
<a id="auroran29"></a>
### [mission] mïsn/crön **686** — Auroran 29 (686): Return to Heraan

← prev (doc): [Auroran 28 (685)](auroran.md#auroran28)

| Field | Value |
|---|---|
| Available from | Any Inhabited Spöb |
| Travel to | N/A |
| Return to | Heraan (431) in Heraan (604) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 12500 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | N/A |
| Pay Value | N/A |
| Comp Govt. | Auroran Empire (129) |
| Comp Legal Reward | 25 |
| Notes | Final Auroran mission. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `(P0 & b235) & !b236` | — |
| `OnAccept` | `A685` | — |
| `OnSuccess` | `b236 b332 b333 b334 b613 b9995 b9500 M472 Q25048` | — |
| `OnAbort` | `S685` | — |

- **id**: `auroran#Auroran29`
- **html**: [`auroran.html#Auroran29`](../html/auroran.html#Auroran29)

---
