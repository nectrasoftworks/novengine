# FUN_004dad8b — `004dad8b`

| Field | Value |
|-------|-------|
| Entry | `004dad8b` |
| Size | 212 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004dad8b(undefined4 param_1,undefined4 param_2,uint param_3,char param_4,int *param_5);
```

## Note

Role: function at 004dad8b. Size: 212 bytes. Signature: int FUN_004dad8b(undefined4 param_1,undefined4 param_2,uint param_3,char param_4,int *param_5); Callees: FUN_004dabe9, FUN_004fe64b, FUN_004dad25, FUN_004fe3de, FUN_004daccc, FUN_004fe493, FUN_004fe546, FUN_004daaf0. Strings: none. Decomp: \nint FUN_004dad8b(undefined4 param_1,undefined4 param_2,uint param_3,char param_4,int *param_5)\n\n{\n int iVar1;\n code *pcVar2;\n int local_14;\n uint local_10;\n \n local_14… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004dabe9, FUN_004fe64b, FUN_004dad25, FUN_004fe3de, FUN_004daccc, FUN_004fe493, FUN_004fe546, FUN_004daaf0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004dad8b(undefined4 param_1,undefined4 param_2,uint param_3,char param_4,int *param_5)\n\n{\n  int iVar1;\n  code *pcVar2;\n  int local_14;\n  uint local_10;\n  \n  local_14 = 0;\n  *param_5 = 0;\n  iVar1 = FUN_004daaf0(param_1,param_2,0,&local_14);\n  if ((iVar1 == 0) && (iVar1 = FUN_004dad25(local_14,&local_10), iVar1 == 0)) {\n    if (local_10 <= param_3) {\n      if (param_4 == '\\0') {\n        pcVar2 = FUN_004fe3de;\n      }\n      else {\n        pcVar2 = FUN_004fe493;\n      }\n      iVar1 = (*pcVar2)(local_10);\n      *param_5 = iVar1;\n      if (*param_5 != 0) {\n        FUN_004fe64b(*param_5,1);\n        iVar1 = FUN_004daccc(local_14,local_10,*(undefined4 *)*param_5);\n        if (iVar1 == 0) {\n          FUN_004fe64b(*param_5,0);\n          iVar1 = 0;\n        }\n        goto LAB_004dae32;\n      }\n    }\n    iVar1 = -0x1b5c;\n  }\nLAB_004dae32:\n  if (local_14 != 0) {\n    FUN_004dabe9(local_14);\n  }\n  if ((iVar1 != 0) && (*param_5 != 0)) {\n    FUN_004fe546(*param_5);\n    *param_5 = 0;\n  }\n  return iVar1;\n}\n\n
```
