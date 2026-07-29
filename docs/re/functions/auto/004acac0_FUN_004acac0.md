# FUN_004acac0 — `004acac0`

| Field | Value |
|-------|-------|
| Entry | `004acac0` |
| Size | 3282 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004acac0(void);
```

## Note

Role: function at 004acac0. Signature (decomp): void FUN_004acac0(void). Callees (sample): FUN_0046ba10, FUN_0046f920, FUN_00470100, FUN_00470390, FUN_00474300, FUN_00475470, FUN_00476bd0, FUN_00476c70, FUN_00477120, FUN_00477af0, FUN_0047b7d0, FUN_0047b870. Strings: 'doing cleanup', 'disposing sounds', 'disposing buttons', 'disposing sprites', 'disposing particles', 'disposing patterns & picts'. Source: prior decomp export 004acac0_FUN_004acac0.c.

## Callees

FUN_00476c70, FUN_004b9130, FUN_00470390, FUN_00477af0, FUN_004d45c0, FUN_004bbd40, FUN_00476bd0, FUN_00475470, FUN_004d9e50, FUN_004bbd30, FUN_004bbab0, FUN_004eadb7, FUN_00470100, FUN_00474300, FUN_004bbcb0, FUN_004b6810, FUN_004da2ad, FUN_004d6440, FUN_00477120, FUN_004d87d0, FUN_004a3300, FUN_004b8ac0, FUN_0049eec0, FUN_004db4df

## Strings

```
doing cleanup | disposing sounds | disposing buttons | disposing sprites | disposing particles | disposing patterns & picts | disposing sprite layers | disposing sprite world | disposing offscreen buffers | disposing array pointers | disposing dialog buffer | disposing window
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004acac0(void)\n\n{\n  short sVar1;\n  int iVar2;\n  undefined4 *puVar3;\n  int iVar4;\n  short sVar5;\n  undefined4 *local_24;\n  undefined4 *local_20;\n  undefined4 *local_1c;\n  undefined4 *local_18;\n  undefined4 *local_14;\n  \n  FUN_00470390("doing cleanup");\n  FUN_004ab3a0();\n  FUN_004b68d0(0xff7f,0);\n  FUN_00470390("disposing sounds");\n  FUN_004d67d0(0);\n  if (DAT_00591550 != 0) {\n    FUN_004d64d0(DAT_00591550);\n  }\n  if (DAT_00591554 != 0) {\n    FUN_004d64d0(DAT_00591554);\n  }\n  if (DAT_00591558 != 0) {\n    FUN_004d64d0(DAT_00591558);\n  }\n  sVar1 = 0;\n  do {\n    if ((&DAT_00591560)[sVar1] != 0) {\n      FUN_004d64d0((&DAT_00591560)[sVar1]);\n    }\n    sVar1 = sVar1 + 1;\n  } while (sVar1 < 5);\n  sVar1 = 0;\n  do {\n    if ((&DAT_00591574)[sVar1] != 0) {\n      FUN_004d64d0((&DAT_00591574)[sVar1]);\n    }\n    sVar1 = sVar1 + 1;\n  } while (sVar1 < 0x100);\n  sVar1 = 0;\n  do {\n    if ((&DAT_00591974)[sVar1] != 0) {\n      FUN_004d64d0((&DAT_00591974)[sVar1]);\n    }\n    sVar1 = sVar1 + 1;\n  } while (sVar1 < 0x40);\n  if (DAT_0059155c != 0) {\n    FUN_004d64d0(DAT_0059155c);\n  }\n  if (DAT_00591a7c != 0) {\n    FUN_004d64d0(DAT_00591a7c);\n  }\n  if (DAT_00591a80 != 0) {\n    FUN_004d64d0(DAT_0059
```
