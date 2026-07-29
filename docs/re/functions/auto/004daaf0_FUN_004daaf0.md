# FUN_004daaf0 — `004daaf0`

| Field | Value |
|-------|-------|
| Entry | `004daaf0` |
| Size | 249 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004daaf0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined4 *param_4);
```

## Note

Role: function at 004daaf0. Size: 249 bytes. Signature: int FUN_004daaf0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined4 *param_4); Callees: FUN_00508fbd, FUN_005097f3, FUN_00509323, FUN_0050beeb. Strings: none. Decomp: \nint FUN_004daaf0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined4 *param_4)\n\n{\n int iVar1;\n int iVar2;\n int *local_10;\n \n local_10 = (int *)0x0;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_00508fbd, FUN_005097f3, FUN_00509323, FUN_0050beeb

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004daaf0(undefined4 param_1,undefined4 param_2,undefined1 param_3,undefined4 *param_4)\n\n{\n  int iVar1;\n  int iVar2;\n  int *local_10;\n  \n  local_10 = (int *)0x0;\n  *param_4 = 0;\n  iVar1 = FUN_00508fbd(DAT_008700f8,param_1,&local_10,0);\n  if ((iVar1 == 0) && (iVar1 = FUN_00508fbd(local_10,param_2,0,0), iVar1 == 0)) {\n    if ((*(int *)(*local_10 + 8) != 0) && (*(char *)(*local_10 + 0x114) == '\\0')) {\n      iVar2 = -0x1c2e;\n      goto LAB_004dabcf;\n    }\n    iVar2 = 0;\n    if (*(char *)(*local_10 + 0x114) == '\\0') {\n      iVar1 = FUN_005097f3(local_10,param_3,param_4);\n      if (iVar1 != 0) {\n        iVar2 = iVar1;\n      }\n      goto LAB_004dabcf;\n    }\n    iVar1 = FUN_0050beeb(local_10,param_3,0,0,param_4,0);\n    if (iVar1 == 0) goto LAB_004dabcf;\n  }\n  iVar2 = iVar1;\nLAB_004dabcf:\n  if (local_10 != (int *)0x0) {\n    FUN_00509323(local_10);\n  }\n  return iVar2;\n}\n\n
```
