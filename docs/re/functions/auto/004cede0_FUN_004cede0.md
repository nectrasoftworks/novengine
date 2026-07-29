# FUN_004cede0 — `004cede0`

| Field | Value |
|-------|-------|
| Entry | `004cede0` |
| Size | 215 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int * FUN_004cede0(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5,undefined4 param_6,int param_7,int param_8);
```

## Note

Role: function at 004cede0. Size: 215 bytes. Signature: int * FUN_004cede0(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5,undefined4 param_6,int param_7,int param_8); Callees: FUN_004cecf0, FUN_004d86d0, FUN_004bbb80, FUN_004b9050, FUN_004eef30. Strings: none. Decomp: \nint * FUN_004cede0(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5,\n undefined4 param_6,int param_7,int param_8)\n\n{\n int iVar1;\n int *piVar2;\n \n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004cecf0, FUN_004d86d0, FUN_004bbb80, FUN_004b9050, FUN_004eef30

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint * FUN_004cede0(int param_1,int param_2,int param_3,int param_4,undefined2 *param_5,\n                  undefined4 param_6,int param_7,int param_8)\n\n{\n  int iVar1;\n  int *piVar2;\n  \n  iVar1 = *(int *)(param_8 + 0x1c);\n  *(int *)(param_8 + 0x1c) = *(int *)(param_8 + 0x1c) + 1;\n  piVar2 = (int *)(iVar1 * 0x28 + *(int *)(param_8 + 0x2c));\n  *piVar2 = param_1;\n  piVar2[1] = iVar1 + 1;\n  piVar2[2] = param_2;\n  piVar2[3] = param_3;\n  piVar2[4] = param_4;\n  *(undefined2 *)(piVar2 + 5) = *param_5;\n  *(undefined2 *)((int)piVar2 + 0x16) = param_5[1];\n  *(undefined2 *)(piVar2 + 6) = param_5[2];\n  *(undefined2 *)((int)piVar2 + 0x1a) = param_5[3];\n  piVar2[7] = 0;\n  piVar2[8] = param_8;\n  *(undefined1 *)(piVar2 + 9) = 1;\n  if (param_1 == 7) {\n    FUN_004cecf0(piVar2,param_2);\n  }\n  else if (param_1 == 0x20) {\n    iVar1 = FUN_004bbb80((int)(short)param_2);\n    piVar2[7] = iVar1;\n  }\n  else if (param_1 == 0x40) {\n    iVar1 = FUN_004b9050(param_2);\n    piVar2[7] = iVar1;\n  }\n  else if (0 < param_7) {\n    iVar1 = FUN_004d86d0(param_7);\n    piVar2[7] = iVar1;\n    FUN_004eef30(piVar2[7],param_6,param_7);\n  }\n  return piVar2;\n}\n\n
```
