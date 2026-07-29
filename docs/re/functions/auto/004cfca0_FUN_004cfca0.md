# FUN_004cfca0 — `004cfca0`

| Field | Value |
|-------|-------|
| Entry | `004cfca0` |
| Size | 120 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004cfca0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
```

## Note

Role: function at 004cfca0. Size: 120 bytes. Signature: void FUN_004cfca0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4); Callees: FUN_004cea90, FUN_004eedb0. Strings: none. Decomp: \nvoid FUN_004cfca0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)\n\n{\n int iVar1;\n int iVar2;\n \n iVar1 = FUN_004cea90(param_1,param_2);\n if (iVar1… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004cea90, FUN_004eedb0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004cfca0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)\n\n{\n  int iVar1;\n  int iVar2;\n  \n  iVar1 = FUN_004cea90(param_1,param_2);\n  if (iVar1 != 0) {\n    *(undefined4 *)(iVar1 + 0xc) = param_3;\n    *(undefined4 *)(iVar1 + 0x10) = param_4;\n    if (*(int *)(iVar1 + 0x1c) == 0) {\n      *(undefined4 *)(iVar1 + 0xc) = 0;\n      *(undefined4 *)(iVar1 + 0x10) = 0;\n    }\n    else {\n      iVar2 = FUN_004eedb0(*(int *)(iVar1 + 0x1c));\n      if (*(int *)(iVar1 + 0xc) < 0) {\n        *(undefined4 *)(iVar1 + 0xc) = 0;\n      }\n      if (iVar2 < *(int *)(iVar1 + 0x10)) {\n        *(int *)(iVar1 + 0x10) = iVar2;\n      }\n      if (*(int *)(iVar1 + 0x10) < *(int *)(iVar1 + 0xc)) {\n        *(int *)(iVar1 + 0xc) = *(int *)(iVar1 + 0x10);\n      }\n    }\n    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(iVar1 + 4);\n    *(undefined4 *)(param_1 + 0x38) = 1;\n  }\n  return;\n}\n\n
```
