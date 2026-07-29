# FUN_004f5cec — `004f5cec`

| Field | Value |
|-------|-------|
| Entry | `004f5cec` |
| Size | 145 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004f5cec(undefined4 param_1,int param_2,undefined4 param_3);
```

## Note

Role: function at 004f5cec. Size: 145 bytes. Signature: undefined4 FUN_004f5cec(undefined4 param_1,int param_2,undefined4 param_3); Callees: FUN_004eb866, FUN_004f8245, FUN_004fbd31. Strings: RESULT. Decomp: \nundefined4 FUN_004f5cec(undefined4 param_1,int param_2,undefined4 param_3)\n\n{\n char *pcVar1;\n int iVar2;\n \n if ((param_2 != 0) && (*(int *)(param_2 + 0x11c) != 0)) {\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004eb866, FUN_004f8245, FUN_004fbd31

## Strings

```
RESULT
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004f5cec(undefined4 param_1,int param_2,undefined4 param_3)\n\n{\n  char *pcVar1;\n  int iVar2;\n  \n  if ((param_2 != 0) && (*(int *)(param_2 + 0x11c) != 0)) {\n    pcVar1 = (char *)FUN_004fbd31(param_3,&DAT_00577e6c,0);\n    if ((pcVar1 != (char *)0x0) && (*pcVar1 != '\\0')) {\n      iVar2 = FUN_004eb866(pcVar1,param_2 + 0x14);\n      if (iVar2 == 0) {\n        pcVar1 = (char *)FUN_004fbd31(param_3,s_RESULT_00577e74,0);\n        if ((pcVar1 == (char *)0x0) || (*pcVar1 == '\\0')) {\n          if ((param_2 != 0) && (*(int *)(param_2 + 0x11c) != 0)) {\n            FUN_004f8245(param_1,param_2,0);\n          }\n        }\n        else {\n          FUN_004f8245(param_1,param_2,0);\n        }\n      }\n    }\n  }\n  return 0;\n}\n\n
```
