# FUN_004dfe0d — `004dfe0d`

| Field | Value |
|-------|-------|
| Entry | `004dfe0d` |
| Size | 606 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dfe0d(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11);
```

## Note

Role: function at 004dfe0d. Size: 606 bytes. Signature: void FUN_004dfe0d(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int par Callees: none. Strings: none. Decomp: \nvoid FUN_004dfe0d(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,\n byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11)\n\n{\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dfe0d(int param_1,int param_2,int param_3,undefined1 *param_4,uint *param_5,\n                 byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11)\n\n{\n  int iVar1;\n  uint uVar2;\n  uint uVar3;\n  uint uVar4;\n  uint *puVar5;\n  uint local_24;\n  byte *local_20;\n  undefined1 *local_1c;\n  uint local_18;\n  uint local_14;\n  \n  if (param_3 == 0) {\n    param_3 = param_2;\n  }\n  for (local_14 = 0; local_14 < param_7; local_14 = local_14 + 1) {\n    puVar5 = param_5;\n    local_20 = param_6;\n    local_1c = param_4;\n    for (local_18 = 0; local_18 < param_8; local_18 = local_18 + 1) {\n      iVar1 = *(int *)(param_2 + 0xc);\n      if (iVar1 == 1) {\n        local_24 = *(uint *)(param_11 + (uint)(byte)*puVar5 * 4);\n      }\n      else if (iVar1 == 2) {\n        local_24 = (uint)(ushort)*puVar5;\n      }\n      else if (iVar1 == 3) {\n        local_24 = (uint)(uint3)*puVar5;\n      }\n      else if (iVar1 == 4) {\n        local_24 = *puVar5;\n      }\n      uVar2 = (int)((uint)*(ushort *)(param_2 + 0x30) *\n                   (local_24 >> (*(byte *)(param_2 + 0x26) & 0x1f) & (uint)*(byte *)(param_2 + 0x2a)\n                   )) >> 8;\n      uVar4 = (int)((uint)*(ushort *)(param
```
