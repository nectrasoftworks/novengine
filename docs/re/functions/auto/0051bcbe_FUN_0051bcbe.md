# FUN_0051bcbe — `0051bcbe`

| Field | Value |
|-------|-------|
| Entry | `0051bcbe` |
| Size | 441 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0051bcbe(int param_1,int param_2);
```

## Note

Role: function at 0051bcbe. Size: 441 bytes. Signature: int FUN_0051bcbe(int param_1,int param_2); Callees: FUN_0051dd63, FUN_0051bf7a, FUN_0050f6a4, FUN_0051db65, FUN_0050f8e4, FUN_0050f9c4, FUN_0051b7fc, FUN_0051ba8d, FUN_0050fa5d, FUN_0051c06e, FUN_0051a0a1. Strings: none. Decomp: \nint FUN_0051bcbe(int param_1,int param_2)\n\n{\n int iVar1;\n int iVar2;\n int iVar3;\n undefined4 local_20;\n undefined4 uStack_1c;\n undefined4 uStack_18;\n undefined4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0051dd63, FUN_0051bf7a, FUN_0050f6a4, FUN_0051db65, FUN_0050f8e4, FUN_0050f9c4, FUN_0051b7fc, FUN_0051ba8d, FUN_0050fa5d, FUN_0051c06e, FUN_0051a0a1

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0051bcbe(int param_1,int param_2)\n\n{\n  int iVar1;\n  int iVar2;\n  int iVar3;\n  undefined4 local_20;\n  undefined4 uStack_1c;\n  undefined4 uStack_18;\n  undefined4 uStack_14;\n  \n  local_20 = DAT_0086bb00;\n  uStack_1c = DAT_0086bb04;\n  uStack_18 = DAT_0086bb08;\n  uStack_14 = DAT_0086bb0c;\n  iVar1 = FUN_0050f6a4(*(undefined4 *)(param_1 + 0x38));\n  if (iVar1 == 0) {\nLAB_0051bdc3:\n    iVar2 = -0x1b5c;\n  }\n  else {\n    iVar2 = FUN_0050f9c4(*(undefined4 *)(param_1 + 0x38),&local_20);\n    if (iVar2 != 0) goto LAB_0051be57;\n    if ((*(int *)(param_1 + 0x16c) != 0) && (*(int *)(param_1 + 0x16c) != param_2)) {\n      iVar2 = FUN_0050fa5d(*(undefined4 *)(param_1 + 0x38),param_1 + 0x10);\n      if (iVar2 != 0) goto LAB_0051be57;\n      if (*(int *)(param_1 + 0x168) != 0) {\n        FUN_0051dd63(param_1,*(int *)(param_1 + 0x168));\n      }\n      *(undefined4 *)(param_1 + 0x168) = 0;\n      *(undefined4 *)(param_1 + 0x16c) = 0;\n    }\n    if (((param_2 != 0) && (*(int *)(param_2 + 0xc) != 0)) && (*(int *)(param_1 + 0x16c) != param_2)\n       ) {\n      *(int *)(param_1 + 0x16c) = param_2;\n      iVar2 = FUN_0051bf7a(param_1,param_2,0,2);\n      if ((iVar2 != 0) ||\n         (iVar2 = FUN_0050fa5d(*(unde
```
