# FUN_004ceac0 — `004ceac0`

| Field | Value |
|-------|-------|
| Entry | `004ceac0` |
| Size | 550 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004ceac0(undefined4 *param_1,short param_2,undefined4 param_3,int param_4);
```

## Note

Role: function at 004ceac0. Size: 550 bytes. Signature: void FUN_004ceac0(undefined4 *param_1,short param_2,undefined4 param_3,int param_4); Callees: FUN_004d86d0, FUN_004ce470, FUN_004fc1c0, FUN_004eef30, FUN_004d8b80, FUN_004ce480, FUN_004ce2a0, FUN_004ce370, FUN_004ce250. Strings: none. Decomp: \nvoid FUN_004ceac0(undefined4 *param_1,short param_2,undefined4 param_3,int param_4)\n\n{\n int iVar1;\n byte bVar2;\n undefined4 uVar3;\n int iVar4;\n int iVar5;\n int iVar6;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d86d0, FUN_004ce470, FUN_004fc1c0, FUN_004eef30, FUN_004d8b80, FUN_004ce480, FUN_004ce2a0, FUN_004ce370, FUN_004ce250

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004ceac0(undefined4 *param_1,short param_2,undefined4 param_3,int param_4)\n\n{\n  int iVar1;\n  byte bVar2;\n  undefined4 uVar3;\n  int iVar4;\n  int iVar5;\n  int iVar6;\n  byte *pbVar7;\n  byte *pbVar8;\n  undefined1 local_320 [6];\n  undefined1 local_31a [2];\n  undefined1 local_318;\n  char local_317;\n  byte local_218;\n  undefined1 local_217 [255];\n  byte local_118;\n  undefined1 local_117 [255];\n  int *local_18;\n  undefined1 *local_14;\n  \n  local_18 = (int *)FUN_004ce250(0x4d454e55,(int)param_2);\n  if (local_18 == (int *)0x0) {\n    return;\n  }\n  FUN_004d8b80(local_18);\n  iVar6 = *local_18;\n  *param_1 = 0x80;\n  uVar3 = FUN_004d86d0(0x10204);\n  param_1[7] = uVar3;\n  param_1[2] = 1;\n  iVar1 = param_1[7];\n  local_218 = *(byte *)(iVar6 + 0xe);\n  iVar6 = iVar6 + 0xf;\n  FUN_004eef30(local_217,iVar6,local_218);\n  pbVar7 = (byte *)(iVar6 + (uint)local_218);\n  FUN_004fc1c0(iVar1,&local_218);\n  local_14 = local_117;\n  *(undefined4 *)(iVar1 + 0x100) = 0;\n  while ((*pbVar7 != 0 && (*(int *)(iVar1 + 0x100) < 0x100))) {\n    iVar6 = *(int *)(iVar1 + 0x100);\n    *(int *)(iVar1 + 0x100) = *(int *)(iVar1 + 0x100) + 1;\n    local_118 = *pbVar7;\n    pbVar8 = pbVar7 + 1;\n    iVar6 = iVar6 * 0x101 + iVar
```
