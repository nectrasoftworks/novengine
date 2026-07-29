# FUN_004dbd6a — `004dbd6a`

| Field | Value |
|-------|-------|
| Entry | `004dbd6a` |
| Size | 610 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dbd6a(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11);
```

## Note

Role: function at 004dbd6a. Size: 610 bytes. Signature: void FUN_004dbd6a(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,int param_9,int para Callees: none. Strings: none. Decomp: \nvoid FUN_004dbd6a(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dbd6a(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,uint *param_5,\n                 undefined4 param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11)\n\n{\n  byte bVar1;\n  byte bVar2;\n  int iVar3;\n  uint uVar4;\n  uint uVar5;\n  uint uVar6;\n  uint *local_2c;\n  uint local_28;\n  undefined1 *local_20;\n  uint local_1c;\n  uint local_18;\n  \n  bVar1 = *(byte *)(param_1 + 0x25);\n  bVar2 = *(byte *)(param_1 + 0x29);\n  for (local_18 = 0; local_18 < param_7; local_18 = local_18 + 1) {\n    local_2c = param_5;\n    local_20 = param_4;\n    for (local_1c = 0; local_1c < param_8; local_1c = local_1c + 1) {\n      iVar3 = *(int *)(param_2 + 0xc);\n      if (iVar3 == 1) {\n        local_28 = *(uint *)(param_11 + (uint)(byte)*local_2c * 4);\n      }\n      else if (iVar3 == 2) {\n        local_28 = (uint)(ushort)*local_2c;\n      }\n      else if (iVar3 == 3) {\n        local_28 = (uint)(uint3)*local_2c;\n      }\n      else if (iVar3 == 4) {\n        local_28 = *local_2c;\n      }\n      uVar5 = (int)((uint)*(ushort *)(param_2 + 0x30) *\n                   (local_28 >> (*(byte *)(param_2 + 0x26) & 0x1f) & (uint)*(byte *)(param_2 + 0x2a)\n                   )) >> 8;\n      uV
```
