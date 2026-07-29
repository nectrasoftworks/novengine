# CalcAIOdds — `004133f0`

| Field | Value |
|-------|-------|
| Entry | `004133f0` |
| Size | 529 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
float FUN_004133f0(int param_1);
```

## Note

Role: CalcAIOdds(ship) — combat odds score from class strength +0xc, visibility 0040faa0, hostile govt walk, writes odds field used at ship+0xc914. Confidence B.

## Callees

FUN_0046bdf0, FUN_004687b0, FUN_0046bc90, FUN_0040faa0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nfloat FUN_004133f0(int param_1)\n\n{\n  short sVar1;\n  ushort uVar2;\n  float fVar3;\n  char cVar4;\n  float fVar5;\n  int iVar6;\n  uint uVar7;\n  short sVar8;\n  bool bVar9;\n  \n  uVar7 = 0;\n  sVar1 = *(short *)((int)DAT_005912a4 + 0xc + *(short *)(param_1 + 0x76) * 0xabc);\n  fVar5 = (float)FUN_0040faa0(param_1,DAT_005912a0);\n  if (SUB41(fVar5,0) != '\\0') {\n    fVar5 = (float)(DAT_00735444 / (*(short *)((int)DAT_005912a4 + 0xc) * 0x1900));\n    if ((byte)(fVar5 < (float)_DAT_005750d8 |\n              (byte)((ushort)((ushort)(NAN(fVar5) || NAN((float)_DAT_005750d8)) << 10) >> 8)) == 1)\n    {\n      fVar5 = 1.0;\n    }\n    if ((float)_DAT_005751a0 < fVar5) {\n      fVar5 = _DAT_00575040;\n    }\n    fVar3 = (float)(int)*(short *)((int)DAT_005912a4 + 0xc +\n                                  *(short *)((int)DAT_005912a0 + 0x76) * 0xabc) * fVar5 + 0.0;\n    iVar6 = (int)ROUND(fVar3);\n    fVar5 = fVar3 - (float)iVar6;\n    if ((int)fVar3 < 0) {\n      uVar7 = iVar6 + (uint)(0 < (int)fVar5);\n    }\n    else {\n      bVar9 = 0x80000000 < (uint)fVar5;\n      fVar5 = (float)((int)fVar5 + 0x7fffffff);\n      uVar7 = iVar6 - (uint)
```
