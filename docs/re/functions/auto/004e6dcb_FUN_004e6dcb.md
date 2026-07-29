# FUN_004e6dcb — `004e6dcb`

| Field | Value |
|-------|-------|
| Entry | `004e6dcb` |
| Size | 703 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004e6dcb(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,uint param_12);
```

## Note

Role: function at 004e6dcb. Size: 703 bytes. Signature: void FUN_004e6dcb(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,int param_9,int para Callees: none. Strings: none. Decomp: \nvoid FUN_004e6dcb(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004e6dcb(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n                 undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,\n                 uint param_12)\n\n{\n  byte bVar1;\n  byte bVar2;\n  byte bVar3;\n  byte bVar4;\n  byte bVar5;\n  byte bVar6;\n  byte bVar7;\n  byte bVar8;\n  int iVar9;\n  uint uVar10;\n  uint uVar11;\n  uint uVar12;\n  uint *local_30;\n  undefined1 *local_28;\n  uint local_24;\n  uint local_20;\n  uint local_14;\n  \n  bVar1 = *(byte *)(param_1 + 0x25);\n  bVar2 = *(byte *)(param_1 + 0x29);\n  bVar3 = *(byte *)(param_2 + 0x27);\n  bVar4 = *(byte *)(param_2 + 0x2b);\n  bVar5 = *(byte *)(param_2 + 0x26);\n  bVar6 = *(byte *)(param_2 + 0x2a);\n  bVar7 = *(byte *)(param_2 + 0x28);\n  bVar8 = *(byte *)(param_2 + 0x2c);\n  for (local_20 = 0; local_20 < param_7; local_20 = local_20 + 1) {\n    local_30 = param_5;\n    local_28 = param_4;\n    for (local_24 = 0; local_24 < param_8; local_24 = local_24 + 1) {\n      iVar9 = *(int *)(param_2 + 0xc);\n      if (iVar9 == 1) {\n        local_14 = *(uint *)(param_11 + (uint)(byte)*local_30 * 4);\n      }\n      else if (iVar9 == 2) {\n        local_14 = (uint)(ushort)*local_30;\n      }
```
