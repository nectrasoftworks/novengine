# FUN_004e6acb — `004e6acb`

| Field | Value |
|-------|-------|
| Entry | `004e6acb` |
| Size | 768 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004e6acb(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,int param_12,int param_13,int param_14,int param_15,ushort param_16);
```

## Note

Role: function at 004e6acb. Size: 768 bytes. Signature: void FUN_004e6acb(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int par Callees: none. Strings: none. Decomp: \nvoid FUN_004e6acb(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,\n byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,\n int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004e6acb(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,\n                 byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,\n                 int param_12,int param_13,int param_14,int param_15,ushort param_16)\n\n{\n  int iVar1;\n  uint *puVar2;\n  byte *pbVar3;\n  uint uVar4;\n  uint uVar5;\n  uint uVar6;\n  uint *local_30;\n  byte *local_2c;\n  undefined1 *local_28;\n  uint local_24;\n  uint local_20;\n  int local_1c;\n  int local_18;\n  uint local_14;\n  \n  local_30 = param_5;\n  local_2c = param_6;\n  if (param_3 == 0) {\n    param_3 = param_2;\n  }\n  local_1c = param_9;\n  for (local_20 = 0; pbVar3 = local_2c, puVar2 = local_30, local_20 < param_7;\n      local_20 = local_20 + 1) {\n    local_18 = param_10;\n    local_28 = param_4;\n    for (local_24 = 0; local_24 < param_8; local_24 = local_24 + 1) {\n      iVar1 = *(int *)(param_2 + 0xc);\n      if (iVar1 == 1) {\n        local_14 = *(uint *)(param_15 + (uint)(byte)*local_30 * 4);\n      }\n      else if (iVar1 == 2) {\n        local_14 = (uint)(ushort)*local_30;\n      }\n      else if (iVar1 == 3) {\n        local_14 = (uint)(uint3)*local_30;\n      }\n      else if (iVar1 == 4) {\n        local_14
```
