# FUN_004bbdc0 — `004bbdc0`

| Field | Value |
|-------|-------|
| Entry | `004bbdc0` |
| Size | 451 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bbdc0(short *param_1,undefined4 *param_2);
```

## Note

Role: function at 004bbdc0. Size: 451 bytes. Signature: void FUN_004bbdc0(short *param_1,undefined4 *param_2); Callees: FUN_004b8d80, FUN_004b8a70, FUN_004b8530. Strings: none. Decomp: \nvoid FUN_004bbdc0(short *param_1,undefined4 *param_2)\n\n{\n uint uVar1;\n undefined4 uVar2;\n uint uVar3;\n int iVar4;\n undefined1 local_5c [8];\n uint local_54;\n undefined4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004b8d80, FUN_004b8a70, FUN_004b8530

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bbdc0(short *param_1,undefined4 *param_2)\n\n{\n  uint uVar1;\n  undefined4 uVar2;\n  uint uVar3;\n  int iVar4;\n  undefined1 local_5c [8];\n  uint local_54;\n  undefined4 local_50;\n  undefined4 local_4c;\n  undefined4 local_48;\n  undefined4 local_44;\n  undefined4 local_40;\n  undefined4 local_3c;\n  undefined4 local_38;\n  short local_2c;\n  short sStack_2a;\n  short sStack_28;\n  short sStack_26;\n  undefined2 uStack_24;\n  undefined2 uStack_22;\n  short local_20;\n  short local_1e;\n  uint local_1c;\n  uint local_18;\n  int local_14;\n  \n  if (DAT_00870064 == 0) {\n    return;\n  }\n  uVar3 = param_2[3];\n  local_1c = ((((int)param_1[3] - (int)param_1[1]) + uVar3) - 1) / uVar3;\n  uVar1 = param_2[4];\n  local_18 = ((((int)param_1[2] - (int)*param_1) + uVar1) - 1) / uVar1;\n  if ((local_1c != 0) && (local_18 != 0)) {\n    FUN_004b8d80(local_5c,0,0,uVar3,uVar1);\n    local_54 = param_2[6] + 7 & 0xfffffff8;\n    local_50 = *param_2;\n    local_4c = param_2[1];\n    local_48 = param_2[2];\n    local_44 = param_2[3];\n    local_40 = param_2[4];\n    local_3c = param_2[5];\n    local_38 = param_2[6];\n    local_14 = 0;\n    do {\n      iVar4 = 0;\n      uVar3 = local_1c;\n      do {\n        sStack_2a = param_1[1] +
```
