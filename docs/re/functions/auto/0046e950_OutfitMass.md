# OutfitMass — `0046e950`

| Field | Value |
|-------|-------|
| Entry | `0046e950` |
| Size | 134 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0046e950(int param_1,int param_2);
```

## Note

Role: OutfitMass — outfit mass helper with proportional flag. Confidence A.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nint FUN_0046e950(int param_1,int param_2)\n\n{\n  float fVar1;\n  float fVar2;\n  int iVar3;\n  uint uVar4;\n  int iVar5;\n  \n  iVar5 = (int)*(short *)(param_1 + 2);\n  if (0 < iVar5) {\n    iVar3 = iVar5;\n    if ((*(ushort *)(param_1 + 0x16) & 0x400) != 0) {\n      fVar1 = (float)(iVar5 * *(short *)(param_2 + 0x9ee)) * (float)_DAT_00575738;\n      fVar2 = fVar1 - (float)(int)ROUND(fVar1);\n      if ((int)fVar1 < 0) {\n        uVar4 = (uint)(0 < (int)fVar2);\n      }\n      else {\n        uVar4 = -(uint)(0x80000000 < (uint)fVar2);\n      }\n      iVar3 = (int)ROUND(fVar1) + uVar4;\n      if (iVar3 < *(short *)(param_1 + 2)) {\n        iVar3 = iVar5;\n      }\n    }\n    return iVar3;\n  }\n  return iVar5;\n}\n\n
```
