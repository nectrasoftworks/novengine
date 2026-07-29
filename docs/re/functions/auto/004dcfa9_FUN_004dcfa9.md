# FUN_004dcfa9 — `004dcfa9`

| Field | Value |
|-------|-------|
| Entry | `004dcfa9` |
| Size | 719 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dcfa9(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,int param_12,int param_13,int param_14,int param_15);
```

## Note

Role: function at 004dcfa9. Size: 719 bytes. Signature: void FUN_004dcfa9(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,int param_9,int para Callees: none. Strings: none. Decomp: \nvoid FUN_004dcfa9(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dcfa9(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n                 undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,\n                 int param_12,int param_13,int param_14,int param_15)\n\n{\n  byte bVar1;\n  byte bVar2;\n  int iVar3;\n  uint *puVar4;\n  uint uVar5;\n  uint uVar6;\n  uint uVar7;\n  uint *local_34;\n  undefined1 *local_2c;\n  uint local_28;\n  uint local_24;\n  int local_1c;\n  int local_18;\n  uint local_14;\n  \n  local_34 = param_5;\n  bVar1 = *(byte *)(param_1 + 0x25);\n  bVar2 = *(byte *)(param_1 + 0x29);\n  local_1c = param_9;\n  for (local_24 = 0; puVar4 = local_34, local_24 < param_7; local_24 = local_24 + 1) {\n    local_18 = param_10;\n    local_2c = param_4;\n    for (local_28 = 0; local_28 < param_8; local_28 = local_28 + 1) {\n      iVar3 = *(int *)(param_2 + 0xc);\n      if (iVar3 == 1) {\n        local_14 = *(uint *)(param_15 + (uint)(byte)*local_34 * 4);\n      }\n      else if (iVar3 == 2) {\n        local_14 = (uint)(ushort)*local_34;\n      }\n      else if (iVar3 == 3) {\n        local_14 = (uint)(uint3)*local_34;\n      }\n      else if (iVar3 == 4) {\n        local_14 = *local_34;\n      }\n      uVar6
```
