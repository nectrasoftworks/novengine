# FUN_004dcd0d — `004dcd0d`

| Field | Value |
|-------|-------|
| Entry | `004dcd0d` |
| Size | 668 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dcd0d(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint param_12,int param_13,int param_14,int param_15,int param_16,int param_17);
```

## Note

Role: function at 004dcd0d. Size: 668 bytes. Signature: void FUN_004dcd0d(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,uint param_9,uint pa Callees: none. Strings: none. Decomp: \nvoid FUN_004dcd0d(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dcd0d(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n                 undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,\n                 uint param_11,uint param_12,int param_13,int param_14,int param_15,int param_16,\n                 int param_17)\n\n{\n  int iVar1;\n  uint uVar2;\n  uint uVar3;\n  uint uVar4;\n  uint *puVar5;\n  undefined1 *local_28;\n  uint local_24;\n  uint local_20;\n  uint local_1c;\n  uint local_18;\n  uint local_14;\n  \n  local_1c = param_9;\n  for (local_20 = 0; local_20 < param_7; local_20 = local_20 + 1) {\n    local_18 = param_10;\n    puVar5 = param_5;\n    local_28 = param_4;\n    for (local_24 = 0; local_24 < param_8; local_24 = local_24 + 1) {\n      iVar1 = *(int *)(param_2 + 0xc);\n      if (iVar1 == 1) {\n        local_14 = *(uint *)(param_17 + (uint)(byte)*puVar5 * 4);\n      }\n      else if (iVar1 == 2) {\n        local_14 = (uint)(ushort)*puVar5;\n      }\n      else if (iVar1 == 3) {\n        local_14 = (uint)(uint3)*puVar5;\n      }\n      else if (iVar1 == 4) {\n        local_14 = *puVar5;\n      }\n      uVar2 = (int)((uint)*(ushort *)(param_2 + 0x30) *\n                   (local_14 >> (*(byte *)(param_2 +
```
