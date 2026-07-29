# FUN_004cecf0 — `004cecf0`

| Field | Value |
|-------|-------|
| Entry | `004cecf0` |
| Size | 234 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004cecf0(undefined4 param_1,short param_2);
```

## Note

Role: function at 004cecf0. Size: 234 bytes. Signature: void FUN_004cecf0(undefined4 param_1,short param_2); Callees: FUN_004ceac0, FUN_004eef30, FUN_004d8b80, FUN_004ce370, FUN_004ce250. Strings: none. Decomp: \nvoid FUN_004cecf0(undefined4 param_1,short param_2)\n\n{\n ushort uVar1;\n ushort uVar2;\n int iVar3;\n int *piVar4;\n uint uVar5;\n undefined1 local_110;\n undefined1… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004ceac0, FUN_004eef30, FUN_004d8b80, FUN_004ce370, FUN_004ce250

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004cecf0(undefined4 param_1,short param_2)\n\n{\n  ushort uVar1;\n  ushort uVar2;\n  int iVar3;\n  int *piVar4;\n  uint uVar5;\n  undefined1 local_110;\n  undefined1 local_10f [255];\n  \n  piVar4 = (int *)FUN_004ce250(0x434e544c,(int)param_2);\n  if (piVar4 == (int *)0x0) {\n    return;\n  }\n  FUN_004d8b80(piVar4);\n  iVar3 = *piVar4;\n  uVar1 = *(ushort *)(iVar3 + 0xe);\n  uVar2 = *(ushort *)(iVar3 + 0x10);\n  uVar5 = *(uint *)(iVar3 + 0x12);\n  uVar5 = uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 | uVar5 << 0x18;\n  local_110 = *(undefined1 *)(iVar3 + 0x16);\n  FUN_004eef30(local_10f,iVar3 + 0x17,local_110);\n  FUN_004ce370(piVar4);\n  switch(uVar2 >> 8 | uVar2 << 8) {\n  case 0x3f0:\n    uVar5 = 0;\n    break;\n  default:\n    goto switchD_004ceda9_caseD_3f1;\n  case 0x3f4:\n  }\n  FUN_004ceac0(param_1,(int)(short)(uVar1 >> 8 | uVar1 << 8),&local_110,uVar5);\nswitchD_004ceda9_caseD_3f1:\n  return;\n}\n\n
```
