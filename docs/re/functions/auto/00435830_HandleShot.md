# HandleShot — `00435830`

| Field | Value |
|-------|-------|
| Entry | `00435830` |
| Size | 4207 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_00435830(int *param_1);
```

## Note

Role: HandleShot(shot*) — projectile step/hit. Table DAT_005914b0 stride 0x48 count 0x80; weap DAT_005912b4 stride 200; system match; ABS hit tests; damage helpers. Confidence A/B.

## Callees

FUN_00420d30, FUN_004192d0, FUN_00431530, FUN_0043b4a0, FUN_004274d0, FUN_00475af0, FUN_00462390, FUN_00438db0, FUN_00421500, FUN_00475b80, FUN_004683b0, FUN_00475830, FUN_004211d0, FUN_004215d0, FUN_0046f3f0, FUN_0046d190

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_00435830(int *param_1)\n\n{\n  float fVar1;\n  ushort uVar2;\n  float fVar3;\n  bool bVar4;\n  ushort uVar5;\n  char cVar6;\n  byte bVar7;\n  int iVar8;\n  short sVar9;\n  short sVar10;\n  int iVar11;\n  float local_2c;\n  float local_28;\n  int local_20;\n  float local_1c;\n  float local_18;\n  float local_14;\n  \n  if ((*(short *)((int)param_1 + 0x2e) != *(short *)(DAT_005912a0 + 0x74)) ||\n     ((float)param_1[5] <= _DAT_00575310)) {\n    if ((*(short *)((int)param_1 + 0x2e) == *(short *)(DAT_005912a0 + 0x74)) &&\n       ((_DAT_005754b8 < (float)param_1[5] && (*(char *)(*param_1 + 0x14) != '\\0')))) {\n      iVar11 = (short)param_1[10] * 200;\n      if ((0 < *(short *)(iVar11 + 0x7a + DAT_005912b4)) &&\n         ((*(ushort *)(iVar11 + 0x22 + DAT_005912b4) & 0x20) == 0)) {\n        FUN_00420d30(param_1,(int)*(short *)((int)param_1 + 0x2a));\n      }\n      iVar11 = (short)param_1[10] * 200;\n      if ((*(ushort *)(iVar11 + 0x20 + DAT_005912b4) & 0x8000) == 0) {\n        if (0 < *(short *)(iVar11 + 0x14 + DAT_005912b4)) {\n          FUN_00421500(param_1[1],param_1[2],0,0,0);\n        }\n      }\n      else {\n        FUN_0
```
