# FUN_004dec1b — `004dec1b`

| Field | Value |
|-------|-------|
| Entry | `004dec1b` |
| Size | 1147 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dec1b(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11,int param_12,int param_13,int param_14,int param_15);
```

## Note

Role: function at 004dec1b. Size: 1147 bytes. Signature: void FUN_004dec1b(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,int param_9,int param_10,int param_11, Callees: none. Strings: none. Decomp: \nvoid FUN_004dec1b(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,\n uint param_7,uint param_8,int param_9,int param_10,int param_11,int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dec1b(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,\n                 uint param_7,uint param_8,int param_9,int param_10,int param_11,int param_12,\n                 int param_13,int param_14,int param_15)\n\n{\n  byte bVar1;\n  byte bVar2;\n  byte bVar3;\n  uint *puVar4;\n  byte *pbVar5;\n  int iVar6;\n  int iVar7;\n  uint uVar8;\n  int iVar9;\n  int iVar10;\n  uint uVar11;\n  uint uVar12;\n  short local_58;\n  short local_50;\n  short local_4c;\n  uint *local_48;\n  byte *local_44;\n  uint *local_40;\n  uint local_3c;\n  uint local_38;\n  int local_30;\n  int local_2c;\n  uint local_24;\n  uint local_20;\n  \n  local_48 = param_5;\n  local_44 = param_6;\n  bVar1 = *(byte *)(param_1 + 0x25);\n  bVar2 = *(byte *)(param_1 + 0x29);\n  if (param_3 == 0) {\n    param_3 = param_2;\n  }\n  local_30 = param_9;\n  for (local_38 = 0; pbVar5 = local_44, puVar4 = local_48, local_38 < param_7;\n      local_38 = local_38 + 1) {\n    local_2c = param_10;\n    local_40 = param_4;\n    for (local_3c = 0; local_3c < param_8; local_3c = local_3c + 1) {\n      iVar6 = *(int *)(param_2 + 0xc);\n      if (iVar6 == 1) {\n        local_24 = *(uint *)(param_15 + (uint)(byte)*local_48 * 4);\n      }\n
```
