# HandleShipDisplay — `00428340`

| Field | Value |
|-------|-------|
| Entry | `00428340` |
| Size | 15644 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_00428340(int *param_1);
```

## Note

Role: HandleShipDisplay(ship) — ship presentation/display update (profile slot 5). Called for player and each active ship. Confidence B from FrameSimUpdate call graph.

## Callees

FUN_004683b0, FUN_00462390, FUN_00475830, FUN_004192d0, FUN_004d6770, FUN_00464670, FUN_00440bf0, FUN_004211d0, FUN_00438db0, FUN_00475af0, FUN_00475b80, FUN_004d5e10, FUN_00462340, FUN_004d67d0, FUN_004652a0, FUN_004159a0, FUN_004687b0, FUN_004688e0, FUN_0046c160, FUN_004159c0, FUN_0046cc60, FUN_0046e470, FUN_004b8d50, FUN_00462ec0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_00428340(int *param_1)\n\n{\n  short *psVar1;\n  float fVar2;\n  float fVar3;\n  ushort uVar4;\n  char cVar5;\n  byte bVar9;\n  short sVar6;\n  ushort uVar7;\n  uint uVar8;\n  short sVar10;\n  undefined4 uVar11;\n  int iVar12;\n  short sVar13;\n  int iVar14;\n  short sVar15;\n  float10 fVar16;\n  undefined1 local_158 [256];\n  undefined2 local_58;\n  undefined2 local_56;\n  undefined2 local_54;\n  undefined2 local_52;\n  undefined2 local_50;\n  undefined2 local_4e;\n  float local_4c;\n  float local_48;\n  char local_43;\n  undefined4 local_42;\n  ushort local_3e;\n  ushort uStack_3c;\n  char local_39;\n  int local_38;\n  int local_34;\n  int local_30;\n  char local_2a;\n  char local_29;\n  char local_28;\n  char local_25;\n  float local_24;\n  float local_20;\n  float local_1c;\n  char local_16;\n  char local_15;\n  float local_14;\n  \n  local_42 = (uint)(uint3)local_42;\n  local_15 = '\\0';\n  if ((char)param_1[0x2e] == '\\0') {\n    if (*(short *)(DAT_005912a0 + 0x70) == *(short *)((int)param_1 + 0x86)) {\n      *(undefined2 *)(DAT_005912a0 + 0x70) = 0xffff;\n      DAT_00596d26 = 1;\n    }\n    iVar12 = *param_1;\n    if ((iVar12 != 0) && (
```
