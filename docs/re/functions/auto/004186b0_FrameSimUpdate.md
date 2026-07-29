# FrameSimUpdate — `004186b0`

| Field | Value |
|-------|-------|
| Entry | `004186b0` |
| Size | 2897 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004186b0(char param_1);
```

## Note

Role: FrameSimUpdate(full_ai) — per-frame sim orchestration. Order: player (UpdatePlayer), collisions, DrawStatus, AI prep, AI_Routines, CalcAIOdds, HandleShot, HandleShip+display, misc handlers. Ship stride 0xc948, 64 slots; shot pool 0x80×0x48. Confidence A.

## Callees

FUN_0042f1b0, FUN_0042e590, FUN_0043b170, FUN_0045d320, FUN_00435830, FUN_00422210, FUN_0042cc30, FUN_00401000, FUN_0043adb0, FUN_0042e160, FUN_0043a020, FUN_00469c90, FUN_00428340, FUN_0042cbb0, FUN_0043aed0, FUN_0042c660, FUN_0042f270, FUN_0046fe80, FUN_00433050, FUN_0046fe20, FUN_004772d0, FUN_00437e20, FUN_0042cd10, FUN_00410f00

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_004186b0(char param_1)\n\n{\n  float fVar1;\n  char cVar2;\n  undefined2 uVar3;\n  short sVar4;\n  int iVar5;\n  short sVar6;\n  int iVar7;\n  \n  FUN_0046fe20(10);\n  FUN_00469c90();\n  DAT_0073548c = 0;\n  FUN_0044aa70(DAT_005912a0);\n  FUN_00428340(DAT_005912a0);\n  FUN_0046fe80(10);\n  FUN_0046fe20(9);\n  if (DAT_0073548b != '\\0') {\n    FUN_004772d0(DAT_00596d10,DAT_00596cd8,DAT_00596d00);\n  }\n  FUN_004772d0(DAT_00596d10,DAT_00596cd8,DAT_00596ce4);\n  FUN_004772d0(DAT_00596d10,DAT_00596d0c,DAT_00596ce4);\n  FUN_004772d0(DAT_00596d10,DAT_00596cfc,DAT_00596ce4);\n  FUN_004772d0(DAT_00596d10,DAT_00596cf4,DAT_00596ce4);\n  FUN_004772d0(DAT_00596d10,DAT_00596cd8,DAT_00596ce8);\n  FUN_004772d0(DAT_00596d10,DAT_00596d0c,DAT_00596ce8);\n  FUN_004772d0(DAT_00596d10,DAT_00596cfc,DAT_00596ce8);\n  FUN_004772d0(DAT_00596d10,DAT_00596cf4,DAT_00596ce8);\n  FUN_004772d0(DAT_00596d10,DAT_00596cd8,DAT_00596d08);\n  FUN_004772d0(DAT_00596d10,DAT_00596d0c,DAT_00596d08);\n  FUN_004772d0(DAT_00596d10,DAT_00596cfc,DAT_00596d08);\n  FUN_004772d0(DAT_00596d10,DAT_00596cf4,DAT_00596d08);\n  FUN_004772d0(DAT_00596d10,DAT_00596cf4,DAT_0059
```
