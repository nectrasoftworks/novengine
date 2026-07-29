# GetMaxSpeed — `004642e0`

| Field | Value |
|-------|-------|
| Entry | `004642e0` |
| Size | 436 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
float10 FUN_004642e0(int param_1);
```

## Note

Role: GetMaxSpeed(ship) — effective max speed from class +0x40 (Speed/100), player outfit mod type 8, NPC scales, clamps ≥0. Confidence A.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nfloat10 FUN_004642e0(int param_1)\n\n{\n  short sVar1;\n  int iVar2;\n  short sVar3;\n  float10 fVar4;\n  \n  iVar2 = *(short *)(param_1 + 0x76) * 0xabc;\n  fVar4 = (float10)*(float *)(iVar2 + 0x40 + DAT_005912a4);\n  if (*(short *)(param_1 + 0x86) == 0) {\n    if (_DAT_00575744 <= _DAT_007356a4) {\n      fVar4 = (float10)_DAT_007356a4;\n    }\n    else {\n      sVar3 = 0;\n      iVar2 = 0;\n      do {\n        if (0 < (short)(&DAT_005993b4)[sVar3]) {\n          sVar1 = 0;\n          do {\n            if (*(short *)(DAT_005912c8 + iVar2 * 2 + 4 + sVar1 * 2) == 8) {\n              fVar4 = (float10)(int)(short)(&DAT_005993b4)[sVar3] *\n                      (float10)((float)(int)*(short *)(DAT_005912c8 + iVar2 * 2 + 0xc + sVar1 * 2) /\n                               (float)_DAT_005757b0) + fVar4;\n            }\n            sVar1 = sVar1 + 1;\n          } while (sVar1 < 4);\n        }\n        sVar3 = sVar3 + 1;\n        iVar2 = iVar2 + 0x1be;\n      } while (sVar3 < 0x200);\n      if ((byte)(fVar4 < (float10)_DAT_00575744 |\n                (byte)((ushort)((ushort)(NAN(fVar4) || NAN((float10)_DAT_00575744)) << 10) >> 8)) ==\n
```
