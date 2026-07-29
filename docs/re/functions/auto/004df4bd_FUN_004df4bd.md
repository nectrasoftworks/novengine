# FUN_004df4bd — `004df4bd`

| Field | Value |
|-------|-------|
| Entry | `004df4bd` |
| Size | 1176 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004df4bd(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint param_12,int param_13,int param_14,int param_15,int param_16,int param_17);
```

## Note

Role: function at 004df4bd. Size: 1176 bytes. Signature: void FUN_004df4bd(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,uint param_7,uint param_8,uint param_9,uint param_10,uint param_ Callees: none. Strings: none. Decomp: \nvoid FUN_004df4bd(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,\n uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004df4bd(int param_1,int param_2,int param_3,uint *param_4,uint *param_5,byte *param_6,\n                 uint param_7,uint param_8,uint param_9,uint param_10,uint param_11,uint param_12,\n                 int param_13,int param_14,int param_15,int param_16,int param_17)\n\n{\n  byte bVar1;\n  int iVar2;\n  int iVar3;\n  uint uVar4;\n  int iVar5;\n  int iVar6;\n  uint uVar7;\n  uint uVar8;\n  uint *local_58;\n  short local_50;\n  short local_4c;\n  short local_48;\n  uint *local_44;\n  byte *local_40;\n  uint local_3c;\n  uint local_38;\n  uint local_34;\n  uint local_30;\n  uint local_28;\n  uint local_24;\n  \n  if (param_3 == 0) {\n    param_3 = param_2;\n  }\n  local_34 = param_9;\n  for (local_38 = 0; local_38 < param_7; local_38 = local_38 + 1) {\n    local_30 = param_10;\n    local_58 = param_4;\n    local_44 = param_5;\n    local_40 = param_6;\n    for (local_3c = 0; local_3c < param_8; local_3c = local_3c + 1) {\n      iVar2 = *(int *)(param_2 + 0xc);\n      if (iVar2 == 1) {\n        local_28 = *(uint *)(param_17 + (uint)(byte)*local_44 * 4);\n      }\n      else if (iVar2 == 2) {\n        local_28 = (uint)(ushort)*local_44;\n      }\n      else if (iVar2 == 3) {\n        local_28 = (uint)(uint3)*local_44
```
