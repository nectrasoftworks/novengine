# AI_Routines — `00401000`

| Field | Value |
|-------|-------|
| Entry | `00401000` |
| Size | 1978 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_00401000(int param_1,char param_2);
```

## Note

Role: AI_Routines(ship,flag) — NPC AI. Special type 0x2ff decay; mission AI state at +0x88; approach +0x4c; disabled paths; branches to state helpers e.g. 00411d00. Confidence B. Export 00401000.

## Callees

FUN_004038b0, FUN_004048a0, FUN_00413990, FUN_004152e0, FUN_00411c20, FUN_00402860, FUN_00405590, FUN_004053c0, FUN_004642e0, FUN_00408150, FUN_00411b40, FUN_004683b0, FUN_004d5e10, FUN_004159c0, FUN_00402980, FUN_00402bd0, FUN_004640a0, FUN_00402e50, FUN_00411d00, FUN_004687b0, FUN_00410670, FUN_00403de0, FUN_00405120

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_00401000(int param_1,char param_2)\n\n{\n  float fVar1;\n  short sVar2;\n  ushort uVar3;\n  float fVar4;\n  bool bVar5;\n  bool bVar6;\n  char cVar7;\n  short sVar8;\n  uint uVar9;\n  int iVar10;\n  float10 fVar11;\n  \n  if (*(short *)(param_1 + 0x76) == 0x2ff) {\n    fVar11 = (float10)FUN_004640a0(param_1);\n    *(float *)(param_1 + 0x30) = (float)fVar11;\n    fVar11 = (float10)FUN_004642e0(param_1);\n    *(float *)(param_1 + 0x34) = (float)fVar11;\n    fVar1 = *(float *)(param_1 + 0x44);\n    fVar4 = fVar1 - (float)(int)ROUND(fVar1);\n    if ((int)fVar1 < 0) {\n      uVar3 = (ushort)(0 < (int)fVar4);\n    }\n    else {\n      uVar3 = -(ushort)(0x80000000 < (uint)fVar4);\n    }\n    *(ushort *)(param_1 + 0x68) = (short)(int)ROUND(fVar1) + uVar3;\n    *(float *)(param_1 + 0x4c) = *(float *)(param_1 + 0x4c) - (float)_DAT_00735448;\n    if ((byte)(*(float *)(param_1 + 0x4c) < _DAT_00575000 |\n              (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x4c)) || NAN(_DAT_00575000)) << 10)\n                    >> 8)) == 1) {\n      *(undefined1 *)(param_1 + 0xb8) = 0;\n    }\n    return;\n  }\n  if (DAT_00596d3b != '\\0') {
```
