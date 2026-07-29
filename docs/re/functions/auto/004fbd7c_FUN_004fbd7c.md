# FUN_004fbd7c — `004fbd7c`

| Field | Value |
|-------|-------|
| Entry | `004fbd7c` |
| Size | 257 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004fbd7c(int param_1,uint param_2,undefined4 *param_3,undefined4 *param_4,int *param_5,undefined4 *param_6);
```

## Note

Role: function at 004fbd7c. Size: 257 bytes. Signature: int FUN_004fbd7c(int param_1,uint param_2,undefined4 *param_3,undefined4 *param_4,int *param_5,undefined4 *param_6); Callees: FUN_004d35ea, FUN_004fb669. Strings: none. Decomp: \nint FUN_004fbd7c(int param_1,uint param_2,undefined4 *param_3,undefined4 *param_4,int *param_5,\n undefined4 *param_6)\n\n{\n int iVar1;\n uint uVar2;\n \n FUN_004d35ea();\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d35ea, FUN_004fb669

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004fbd7c(int param_1,uint param_2,undefined4 *param_3,undefined4 *param_4,int *param_5,\n                undefined4 *param_6)\n\n{\n  int iVar1;\n  uint uVar2;\n  \n  FUN_004d35ea();\n  FUN_004fb669(param_1);\n  iVar1 = *(int *)(param_1 + 0x1c);\n  if ((iVar1 == 0) || (uVar2 = *(uint *)(param_1 + 0x18), param_2 <= uVar2)) {\n    iVar1 = *(int *)(param_1 + 0x20);\n    uVar2 = 0;\n  }\n  for (; (uVar2 < param_2 && (iVar1 != 0)); iVar1 = *(int *)(iVar1 + 8)) {\n    uVar2 = uVar2 + 1;\n  }\n  if (iVar1 == 0) {\n    if (param_3 != (undefined4 *)0x0) {\n      *param_3 = 0;\n    }\n    if (param_4 != (undefined4 *)0x0) {\n      *param_4 = 0;\n    }\n    if (param_5 != (int *)0x0) {\n      *param_5 = 0;\n    }\n    if (param_6 != (undefined4 *)0x0) {\n      *param_6 = 0;\n    }\n    *(undefined4 *)(param_1 + 0x1c) = 0;\n    param_2 = 0;\n  }\n  else {\n    if (param_3 != (undefined4 *)0x0) {\n      *param_3 = *(undefined4 *)(iVar1 + 0xc);\n    }\n    if (param_4 != (undefined4 *)0x0) {\n      *param_4 = *(undefined4 *)(iVar1 + 0x10);\n    }\n    if (param_5 != (int *)0x0) {\n      *param_5 = iVar1 + 0x1c;\n    }\n    if (param_6 != (undefined4 *)0x0) {\n      *param_4 = *(undefined4 *)(iVar1 + 0x14);\n    }\n    *(int *)(para
```
