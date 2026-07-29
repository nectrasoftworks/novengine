# FUN_004dcafa — `004dcafa`

| Field | Value |
|-------|-------|
| Entry | `004dcafa` |
| Size | 275 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dcafa(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint param_12,int param_13,int param_14);
```

## Note

Role: function at 004dcafa. Size: 275 bytes. Signature: void FUN_004dcafa(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,u Callees: none. Strings: none. Decomp: \nvoid FUN_004dcafa(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5,\n undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,\n uint… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dcafa(int param_1,int param_2,undefined4 param_3,int param_4,uint *param_5,\n                 undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,\n                 uint param_11,uint param_12,int param_13,int param_14)\n\n{\n  byte bVar1;\n  byte bVar2;\n  uint uVar3;\n  uint uVar4;\n  uint uVar5;\n  uint *puVar6;\n  int iVar7;\n  uint local_20;\n  uint local_18;\n  uint local_14;\n  \n  bVar1 = *(byte *)(param_1 + 0x25);\n  bVar2 = *(byte *)(param_1 + 0x29);\n  local_18 = param_9;\n  for (local_20 = 0; local_20 < param_7; local_20 = local_20 + 1) {\n    local_14 = param_10;\n    puVar6 = param_5;\n    iVar7 = param_4;\n    for (uVar4 = 0; uVar4 < param_8; uVar4 = uVar4 + 1) {\n      uVar3 = *puVar6 | (uint)bVar2 << (bVar1 & 0x1f);\n      for (uVar5 = 0; uVar5 < *(uint *)(param_1 + 0xc); uVar5 = uVar5 + 1) {\n        *(char *)(iVar7 + uVar5) = (char)uVar3;\n        uVar3 = uVar3 >> 8;\n      }\n      iVar7 = iVar7 + 3;\n      for (local_14 = local_14 + param_14; param_12 <= local_14; local_14 = local_14 - param_8) {\n        puVar6 = (uint *)((int)puVar6 + 3);\n      }\n    }\n    param_4 = param_4 + *(int *)(param_1 + 0x48);\n    for (local_18 = local_18 + param_13; param_11 <= loc
```
