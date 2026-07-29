# FUN_004dcc0d — `004dcc0d`

| Field | Value |
|-------|-------|
| Entry | `004dcc0d` |
| Size | 256 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dcc0d(int param_1,int param_2,undefined4 param_3,uint *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint param_12,int param_13,int param_14);
```

## Note

Role: function at 004dcc0d. Size: 256 bytes. Signature: void FUN_004dcc0d(int param_1,int param_2,undefined4 param_3,uint *param_4,uint *param_5,undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10 Callees: none. Strings: none. Decomp: \nvoid FUN_004dcc0d(int param_1,int param_2,undefined4 param_3,uint *param_4,uint *param_5,\n undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,\n uint… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dcc0d(int param_1,int param_2,undefined4 param_3,uint *param_4,uint *param_5,\n                 undefined4 param_6,uint param_7,uint param_8,uint param_9,uint param_10,\n                 uint param_11,uint param_12,int param_13,int param_14)\n\n{\n  byte bVar1;\n  byte bVar2;\n  uint uVar3;\n  uint uVar4;\n  uint *puVar5;\n  uint *puVar6;\n  uint local_24;\n  uint local_1c;\n  \n  bVar1 = *(byte *)(param_1 + 0x25);\n  bVar2 = *(byte *)(param_1 + 0x29);\n  local_1c = param_9;\n  for (uVar4 = 0; uVar4 < param_7; uVar4 = uVar4 + 1) {\n    local_24 = param_10;\n    puVar5 = param_5;\n    puVar6 = param_4;\n    for (uVar3 = 0; uVar3 < param_8; uVar3 = uVar3 + 1) {\n      *puVar6 = *puVar5 | (uint)bVar2 << (bVar1 & 0x1f);\n      puVar6 = puVar6 + 1;\n      for (local_24 = local_24 + param_14; param_12 <= local_24; local_24 = local_24 - param_8) {\n        puVar5 = puVar5 + 1;\n      }\n    }\n    param_4 = (uint *)((int)param_4 + *(int *)(param_1 + 0x48));\n    for (local_1c = local_1c + param_13; param_11 <= local_1c; local_1c = local_1c - param_7) {\n      param_5 = (uint *)((int)param_5 + *(int *)(param_2 + 0x48));\n    }\n  }\n  return;\n}\n\n
```
