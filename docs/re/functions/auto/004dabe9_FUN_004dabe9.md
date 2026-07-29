# FUN_004dabe9 — `004dabe9`

| Field | Value |
|-------|-------|
| Entry | `004dabe9` |
| Size | 161 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004dabe9(undefined4 *param_1);
```

## Note

Role: function at 004dabe9. Size: 161 bytes. Signature: int FUN_004dabe9(undefined4 *param_1); Callees: FUN_004fe25f, FUN_0050b722, FUN_004dabe9, FUN_0050c433, FUN_00509d74, FUN_0050e670. Strings: none. Decomp: \nint FUN_004dabe9(undefined4 *param_1)\n\n{\n undefined4 *puVar1;\n int iVar2;\n int iVar3;\n undefined4 *puVar4;\n \n iVar2 = FUN_00509d74(param_1,0xffffffff);\n if (iVar2 !=… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fe25f, FUN_0050b722, FUN_004dabe9, FUN_0050c433, FUN_00509d74, FUN_0050e670

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004dabe9(undefined4 *param_1)\n\n{\n  undefined4 *puVar1;\n  int iVar2;\n  int iVar3;\n  undefined4 *puVar4;\n  \n  iVar2 = FUN_00509d74(param_1,0xffffffff);\n  if (iVar2 != 0) {\n    return 0;\n  }\n  puVar1 = &DAT_00870138;\n  do {\n    puVar4 = puVar1;\n    puVar1 = (undefined4 *)*puVar4;\n    if (puVar1 == (undefined4 *)0x0) break;\n  } while (puVar1 != param_1);\n  *puVar4 = *param_1;\n  *param_1 = 0;\n  iVar2 = 0;\n  if ((param_1[0x50] != 0) && (iVar3 = FUN_0050c433(param_1), iVar3 != 0)) {\n    iVar2 = iVar3;\n  }\n  if (param_1[0x4e] == 0) {\n    if (param_1[0x4d] == 0) {\n      iVar3 = FUN_0050b722(param_1);\n      if (iVar3 != 0) {\n        iVar2 = iVar3;\n      }\n      goto LAB_004dac6b;\n    }\n    iVar3 = FUN_0050e670(param_1);\n  }\n  else {\n    iVar3 = FUN_004dabe9(param_1[0x4e]);\n  }\n  if (iVar3 != 0) {\n    iVar2 = iVar3;\n  }\nLAB_004dac6b:\n  if (iVar2 == 0) {\n    FUN_004fe25f(param_1);\n  }\n  else {\n    *param_1 = DAT_00870138;\n    DAT_00870138 = param_1;\n  }\n  return iVar2;\n}\n\n
```
