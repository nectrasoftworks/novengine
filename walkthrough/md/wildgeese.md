# Wild Geese Walkthrough

**Kind**: minor  
**Source HTML**: [`html/wildgeese.html`](../html/wildgeese.html)  
**Nodes**: 16  
**Upstream**: [escape-velocity.games](https://escape-velocity.games/EVN_Walkthroughs/html/index.html)

[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)

## Linked list (document order)

1. [mission] `634` [Wild Geese 1 (634): Take Michaleen to New Ireland](#wildgeese1) → [Wild Geese 2 (635)](wildgeese.md#wildgeese2)
2. [mission] `635` [Wild Geese 2 (635): Take Michaleen to Sol](#wildgeese2)
3. [mission] `636` [Wild Geese 3a (636): Return Michaleen's body to New Ireland](#wildgeese3a) → [Wild Geese 4a (637)](wildgeese.md#wildgeese4a)
4. [mission] `637` [Wild Geese 4a (637): Destroy McGowan's Drug Factory](#wildgeese4a) → [Wild Geese 5a (638)](wildgeese.md#wildgeese5a)
5. [mission] `638` [Wild Geese 5a (638): Deliver Explosives to Ryll](#wildgeese5a) → [Wild Geese 6a (639)](wildgeese.md#wildgeese6a)
6. [mission] `639` [Wild Geese 6a (639): Free Eiric](#wildgeese6a) → [mïsn 640](wildgeese.md#wildgeese7ai)
7. [link_mission] `811` [Wild Geese Link (811): Head to Misfire](#wildgeeselink811)
8. [node] `640` [Wild Geese 7aI (640): Talk with Rebels](#wildgeese7ai) → [mïsn 817](pirate.md#piratelinkfromwildgeese)
9. [node] `641` [Wild Geese 7aII (641): Talk with Aurorans](#wildgeese7aii) → [mïsn 812](auroran.md#auroranlinkfromwildgeese)
10. [mission] `642` [Wild Geese 3b (642): Return to New Ireland with Michaleen](#wildgeese3b) → [Wild Geese 3b (642)](wildgeese.md#wildgeese3b)
11. [mission] `643` [Wild Geese 4b (643): Destroy McGowan's Drug Factory](#wildgeese4b) → [Wild Geese 5b (644)](wildgeese.md#wildgeese5b)
12. [mission] `644` [Wild Geese 5b (644): Deliver Explosives to Ryll](#wildgeese5b) → [Wild Geese 6b (645)](wildgeese.md#wildgeese6b)
13. [mission] `645` [Wild Geese 6b (645): Take Peace-Proposal to McGowan](#wildgeese6b)
14. [node] `646` [Wild Geese 7bI (646): Return With McGowan's Acceptance](#wildgeese7bi)
15. [node] `647` [Wild Geese 7bII (647): Return With McGowan's Rejection](#wildgeese7bii) → [mïsn 648](wildgeese.md#wildgeese8bii)
16. [node] `648` [Wild Geese 8bII (648): Talk with Rebels](#wildgeese8bii) → [mïsn 817](pirate.md#piratelinkfromwildgeese)

## Nodes

<a id="WildGeese1"></a>
<a id="wildgeese1"></a>
### [mission] mïsn/crön **634** — Wild Geese 1 (634): Take Michaleen to New Ireland

next (doc): [Wild Geese 2 (635)](wildgeese.md#wildgeese2) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 50% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `!(b800 \| b801) & !((b511 \| b515) \| b6666)` | — |
| `OnAccept` | `b511` | — |
| `OnRefuse` | `b801 b6666` | — |
| `OnSuccess` | `b800 b515 b518` | [Wild Geese 2 (635)](wildgeese.md#wildgeese2) |
| `OnFailure` | `b801 !b511` | — |
| `OnAbort` | `b801 !b511` | — |

- **id**: `wildgeese#WildGeese1`
- **html**: [`wildgeese.html#WildGeese1`](../html/wildgeese.html#WildGeese1)

---

<a id="WildGeese2"></a>
<a id="wildgeese2"></a>
### [mission] mïsn/crön **635** — Wild Geese 2 (635): Take Michaleen to Sol

← prev (doc): [Wild Geese 1 (634)](wildgeese.md#wildgeese1) | next (doc): [Wild Geese 3a (636)](wildgeese.md#wildgeese3a) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | Earth (128) in Sol (130) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 2 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b800 & !(b802 \| b803)` | — |
| `OnRefuse` | `b803 !b511` | — |
| `OnSuccess` | `b802 R(` | — |
| `OnAbort` | `b803` | — |

**Inbound from**
- [Wild Geese 1 (634)](wildgeese.md#wildgeese1) — `OnSuccess`

- **id**: `wildgeese#WildGeese2`
- **html**: [`wildgeese.html#WildGeese2`](../html/wildgeese.html#WildGeese2)

---

<a id="WildGeese3a"></a>
<a id="wildgeese3a"></a>
### [mission] mïsn/crön **636** — Wild Geese 3a (636): Return Michaleen's body to New Ireland

← prev (doc): [Wild Geese 2 (635)](wildgeese.md#wildgeese2) | next (doc): [Wild Geese 4a (637)](wildgeese.md#wildgeese4a) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | Return sÿst |
| Ship Goal | Escort |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 6 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b804 & !(b806 \| b803)` | — |
| `OnSuccess` | `b806` | [Wild Geese 4a (637)](wildgeese.md#wildgeese4a) |
| `OnAbort` | `b803` | — |

- **id**: `wildgeese#WildGeese3a`
- **html**: [`wildgeese.html#WildGeese3a`](../html/wildgeese.html#WildGeese3a)

---

<a id="WildGeese4a"></a>
<a id="wildgeese4a"></a>
### [mission] mïsn/crön **637** — Wild Geese 4a (637): Destroy McGowan's Drug Factory

← prev (doc): [Wild Geese 3a (636)](wildgeese.md#wildgeese3a) | next (doc): [Wild Geese 5a (638)](wildgeese.md#wildgeese5a) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | Mairim (200) in Hannaford (177) |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b806 & !(b807 \| b803)` | — |
| `OnSuccess` | `b807` | [Wild Geese 5a (638)](wildgeese.md#wildgeese5a) |
| `OnAbort` | `b803` | — |

**Inbound from**
- [Wild Geese 3a (636)](wildgeese.md#wildgeese3a) — `OnSuccess`

- **id**: `wildgeese#WildGeese4a`
- **html**: [`wildgeese.html#WildGeese4a`](../html/wildgeese.html#WildGeese4a)

---

<a id="WildGeese5a"></a>
<a id="wildgeese5a"></a>
### [mission] mïsn/crön **638** — Wild Geese 5a (638): Deliver Explosives to Ryll

← prev (doc): [Wild Geese 4a (637)](wildgeese.md#wildgeese4a) | next (doc): [Wild Geese 6a (639)](wildgeese.md#wildgeese6a) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | Ryll (195) in Porto Rillia (170) |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 30,000 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b807 & !(b808 \| b803)` | — |
| `OnAccept` | `S733` | — |
| `OnSuccess` | `b808` | [Wild Geese 6a (639)](wildgeese.md#wildgeese6a) |
| `OnAbort` | `b803 A733` | — |

**Inbound from**
- [Wild Geese 4a (637)](wildgeese.md#wildgeese4a) — `OnSuccess`

- **id**: `wildgeese#WildGeese5a`
- **html**: [`wildgeese.html#WildGeese5a`](../html/wildgeese.html#WildGeese5a)

---

<a id="WildGeese6a"></a>
<a id="wildgeese6a"></a>
### [mission] mïsn/crön **639** — Wild Geese 6a (639): Free Eiric

← prev (doc): [Wild Geese 5a (638)](wildgeese.md#wildgeese5a) | next (doc): [mïsn 811](wildgeese.md#wildgeeselink811) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | New Ireland (506) in Tuatha (762) |
| Ship Location | NGC-1894 (487) |
| Ship Goal | Board |
| Location | Bar |
| Random | 60% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b808 & !(b809 \| b803)` | — |
| `OnRefuse` | `b803` | — |
| `OnSuccess` | `b809 S811` | [mïsn 640](wildgeese.md#wildgeese7ai) |
| `OnAbort` | `b803` | — |
| `OnShipDone` | `b850` | — |

**Inbound from**
- [Wild Geese 5a (638)](wildgeese.md#wildgeese5a) — `OnSuccess`

- **id**: `wildgeese#WildGeese6a`
- **html**: [`wildgeese.html#WildGeese6a`](../html/wildgeese.html#WildGeese6a)

---

<a id="WildGeeseLink811"></a>
<a id="wildgeeselink811"></a>
### [link_mission] mïsn/crön **811** — Wild Geese Link (811): Head to Misfire

← prev (doc): [Wild Geese 6a (639)](wildgeese.md#wildgeese6a) | next (doc): [mïsn 640](wildgeese.md#wildgeese7ai) →

| Field | Value |
|---|---|
| Return to | Misfire (211) in Trishka (189) |
| Cargo | 10 tons |

- **id**: `wildgeese#WildGeeseLink811`
- **html**: [`wildgeese.html#WildGeeseLink811`](../html/wildgeese.html#WildGeeseLink811)

---

<a id="WildGeese7aI"></a>
<a id="wildgeese7ai"></a>
### [node] mïsn/crön **640** — Wild Geese 7aI (640): Talk with Rebels

← prev (doc): [mïsn 811](wildgeese.md#wildgeeselink811) | next (doc): [mïsn 641](wildgeese.md#wildgeese7aii) →

| Field | Value |
|---|---|
| Available from | Misfire (211) in Trishka (189) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (484) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |
| Notes | Accept/Refuse labels for this mission are "Rebels" and "Aurorans" respectively. Successful completion of this mission leads to the Pirate storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b809 & !(b810 \| b811)` | — |
| `OnRefuse` | `b811 b6666` | [mïsn 641](wildgeese.md#wildgeese7aii) |
| `OnSuccess` | `b810 S817` | [mïsn 817](pirate.md#piratelinkfromwildgeese) |

**References**
- via Notes: [pirate](pirate.md)

**Inbound from**
- [Wild Geese 6a (639)](wildgeese.md#wildgeese6a) — `OnSuccess`

- **id**: `wildgeese#WildGeese7aI`
- **html**: [`wildgeese.html#WildGeese7aI`](../html/wildgeese.html#WildGeese7aI)

---

<a id="WildGeese7aII"></a>
<a id="wildgeese7aii"></a>
### [node] mïsn/crön **641** — Wild Geese 7aII (641): Talk with Aurorans

← prev (doc): [mïsn 640](wildgeese.md#wildgeese7ai) | next (doc): [Wild Geese 3b (642)](wildgeese.md#wildgeese3b) →

| Field | Value |
|---|---|
| Available from | Misfire (211) in Trishka (189) |
| Travel to | N/A |
| Return to | Heraan (360) in Heraan (344) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 75% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |
| Notes | Successful completion of this mission leads to the Auroran storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b811 & !(b812 \| b6666)` | — |
| `OnSuccess` | `b812 S812 !b518` | [mïsn 812](auroran.md#auroranlinkfromwildgeese) |

**References**
- via Notes: [auroran](auroran.md)

**Inbound from**
- [mïsn 640](wildgeese.md#wildgeese7ai) — `OnRefuse`

- **id**: `wildgeese#WildGeese7aII`
- **html**: [`wildgeese.html#WildGeese7aII`](../html/wildgeese.html#WildGeese7aII)

---

<a id="WildGeese3b"></a>
<a id="wildgeese3b"></a>
### [mission] mïsn/crön **642** — Wild Geese 3b (642): Return to New Ireland with Michaleen

← prev (doc): [mïsn 641](wildgeese.md#wildgeese7aii) | next (doc): [Wild Geese 4b (643)](wildgeese.md#wildgeese4b) →

| Field | Value |
|---|---|
| Available from | Earth (128) in Sol (130) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Main Spaceport |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 6 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b805 & !(b813 \| b803)` | — |
| `OnSuccess` | `b813` | [Wild Geese 3b (642)](wildgeese.md#wildgeese3b) |
| `OnAbort` | `b803` | — |

**Inbound from**
- [Wild Geese 3b (642)](wildgeese.md#wildgeese3b) — `OnSuccess`

- **id**: `wildgeese#WildGeese3b`
- **html**: [`wildgeese.html#WildGeese3b`](../html/wildgeese.html#WildGeese3b)

---

<a id="WildGeese4b"></a>
<a id="wildgeese4b"></a>
### [mission] mïsn/crön **643** — Wild Geese 4b (643): Destroy McGowan's Drug Factory

← prev (doc): [Wild Geese 3b (642)](wildgeese.md#wildgeese3b) | next (doc): [Wild Geese 5b (644)](wildgeese.md#wildgeese5b) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | Mairim (200) in Hannaford (177) |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b813 & !(b814 \| b803)` | — |
| `OnSuccess` | `b814` | [Wild Geese 5b (644)](wildgeese.md#wildgeese5b) |
| `OnAbort` | `b803` | — |

- **id**: `wildgeese#WildGeese4b`
- **html**: [`wildgeese.html#WildGeese4b`](../html/wildgeese.html#WildGeese4b)

---

<a id="WildGeese5b"></a>
<a id="wildgeese5b"></a>
### [mission] mïsn/crön **644** — Wild Geese 5b (644): Deliver Explosives to Ryll

← prev (doc): [Wild Geese 4b (643)](wildgeese.md#wildgeese4b) | next (doc): [Wild Geese 6b (645)](wildgeese.md#wildgeese6b) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | Ryll (195) in Porto Rillia (170) |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | 10 tons |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 10,000 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 5 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b814 & !(b815 \| b803)` | — |
| `OnAccept` | `S733` | — |
| `OnSuccess` | `b815` | [Wild Geese 6b (645)](wildgeese.md#wildgeese6b) |
| `OnAbort` | `b803 A733` | — |

**Inbound from**
- [Wild Geese 4b (643)](wildgeese.md#wildgeese4b) — `OnSuccess`

- **id**: `wildgeese#WildGeese5b`
- **html**: [`wildgeese.html#WildGeese5b`](../html/wildgeese.html#WildGeese5b)

---

<a id="WildGeese6b"></a>
<a id="wildgeese6b"></a>
### [mission] mïsn/crön **645** — Wild Geese 6b (645): Take Peace-Proposal to McGowan

← prev (doc): [Wild Geese 5b (644)](wildgeese.md#wildgeese5b) | next (doc): [mïsn 646](wildgeese.md#wildgeese7bi) →

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | Harbor (422) in Scheall (491) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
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
| `AvailBits` | `b815 & !((b816 \| b817) \| b803)` | — |
| `OnSuccess` | `R(` | — |
| `OnAbort` | `b803` | — |

**Inbound from**
- [Wild Geese 5b (644)](wildgeese.md#wildgeese5b) — `OnSuccess`

- **id**: `wildgeese#WildGeese6b`
- **html**: [`wildgeese.html#WildGeese6b`](../html/wildgeese.html#WildGeese6b)

---

<a id="WildGeese7bI"></a>
<a id="wildgeese7bi"></a>
### [node] mïsn/crön **646** — Wild Geese 7bI (646): Return With McGowan's Acceptance

← prev (doc): [Wild Geese 6b (645)](wildgeese.md#wildgeese6b) | next (doc): [mïsn 647](wildgeese.md#wildgeese7bii) →

| Field | Value |
|---|---|
| Available from | Harbor (422) in Scheall (491) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 10 |
| Notes | Successful completion of this mission grants Knight of the Red Branch rank and completes the Wild Geese storyline. |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b816 & !(b803 \| b818)` | — |
| `OnSuccess` | `b818 !b511 !b515 !b518 K138` | — |
| `OnAbort` | `b803` | — |

- **id**: `wildgeese#WildGeese7bI`
- **html**: [`wildgeese.html#WildGeese7bI`](../html/wildgeese.html#WildGeese7bI)

---

<a id="WildGeese7bII"></a>
<a id="wildgeese7bii"></a>
### [node] mïsn/crön **647** — Wild Geese 7bII (647): Return With McGowan's Rejection

← prev (doc): [mïsn 646](wildgeese.md#wildgeese7bi) | next (doc): [mïsn 648](wildgeese.md#wildgeese8bii) →

| Field | Value |
|---|---|
| Available from | Harbor (422) in Scheall (491) |
| Travel to | N/A |
| Return to | New Ireland (139) in Tuatha (185) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 10 |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b817 & !(b803 \| b819)` | — |
| `OnSuccess` | `b819` | [mïsn 648](wildgeese.md#wildgeese8bii) |
| `OnAbort` | `b803` | — |

- **id**: `wildgeese#WildGeese7bII`
- **html**: [`wildgeese.html#WildGeese7bII`](../html/wildgeese.html#WildGeese7bII)

---

<a id="WildGeese8bII"></a>
<a id="wildgeese8bii"></a>
### [node] mïsn/crön **648** — Wild Geese 8bII (648): Talk with Rebels

← prev (doc): [mïsn 647](wildgeese.md#wildgeese7bii)

| Field | Value |
|---|---|
| Available from | New Ireland (139) in Tuatha (185) |
| Travel to | N/A |
| Return to | Rebel II (421) in Koria (484) |
| Ship Location | N/A |
| Ship Goal | N/A |
| Location | Bar |
| Random | 100% |
| Legal Record | 0 |
| Combat Rating | 5 |
| Ship Type | Any |
| Cargo | None |
| Time Limit | N/A |
| Pay Type | Credits |
| Pay Value | 0 |
| Comp Govt. | Wild Geese (144) |
| Comp Legal Reward | 10 |
| Notes | Successful completion of this mission leads to the Pirate storyline. ="https://web.archive.org/web/20070426012536/http://www.ev-nova.net/ |

**Control bits / lifecycle**

| Hook | Expression | Flow |
|---|---|---|
| `AvailBits` | `b819 & !(b803 \| b810)` | — |
| `OnRefuse` | `b803` | — |
| `OnSuccess` | `b810 S817` | [mïsn 817](pirate.md#piratelinkfromwildgeese) |
| `OnAbort` | `b803` | — |

**References**
- via Notes: [pirate](pirate.md)

**Inbound from**
- [mïsn 647](wildgeese.md#wildgeese7bii) — `OnSuccess`

- **id**: `wildgeese#WildGeese8bII`
- **html**: [`wildgeese.html#WildGeese8bII`](../html/wildgeese.html#WildGeese8bII)

---
