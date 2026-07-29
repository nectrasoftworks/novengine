# FUN_004fdcb0 — `004fdcb0`

| Field | Value |
|-------|-------|
| Entry | `004fdcb0` |
| Size | 279 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004fdcb0(int param_1,uint *param_2);
```

## Note

Role: function at 004fdcb0. Size: 279 bytes. Signature: void FUN_004fdcb0(int param_1,uint *param_2); Callees: FUN_004fdc70. Strings: none. Decomp: \nvoid FUN_004fdcb0(int param_1,uint *param_2)\n\n{\n short sVar1;\n longlong lVar2;\n uint uVar3;\n int iVar4;\n uint uVar5;\n uint uVar6;\n uint uVar7;\n \n if (param_2 !=… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fdc70

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004fdcb0(int param_1,uint *param_2)\n\n{\n  short sVar1;\n  longlong lVar2;\n  uint uVar3;\n  int iVar4;\n  uint uVar5;\n  uint uVar6;\n  uint uVar7;\n  \n  if (param_2 != (uint *)0x0) {\n    uVar3 = (param_1 + 0x83aa7e80U) / 0x15180;\n    uVar5 = (param_1 + 0x83aa7e80U) % 0x15180;\n    lVar2 = (ulonglong)(uVar3 + 1) * 0x49249249;\n    param_2[6] = uVar3 + 1 +\n                 ((int)((ulonglong)lVar2 >> 0x20) + (uint)(0xb6db6db6 < (uint)lVar2) >> 1) * -7;\n    uVar7 = 0;\n    while( true ) {\n      iVar4 = FUN_004fdc70(uVar7);\n      if (iVar4 == 0) {\n        uVar6 = 0x16d;\n      }\n      else {\n        uVar6 = 0x16e;\n      }\n      if (uVar3 < uVar6) break;\n      uVar3 = uVar3 - uVar6;\n      uVar7 = uVar7 + 1;\n    }\n    param_2[5] = uVar7;\n    param_2[7] = uVar3;\n    uVar6 = 0;\n    iVar4 = FUN_004fdc70(uVar7);\n    while ((uint)(int)*(short *)(&DAT_00578686 + uVar6 * 2 + iVar4 * 0x1a) <= uVar3) {\n      uVar6 = uVar6 + 1;\n    }\n    sVar1 = *(short *)(&DAT_00578684 + (iVar4 * 0xd + uVar6) * 2);\n    param_2[4] = uVar6;\n    param_2[3] = (uVar3 - (int)sVar1) + 1;\n    param_2[2] = uVar5 / 0xe10;\n    uVar5 = uVar5 % 0xe10;\n    param_2[1] = uVar5 / 0x3c;\n    *param_2 = uVar5 % 0x3c;\n    return;\n  }\n
```
