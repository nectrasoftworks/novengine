# FUN_0051bbec — `0051bbec`

| Field | Value |
|-------|-------|
| Entry | `0051bbec` |
| Size | 101 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0051bbec(int param_1,char *param_2);
```

## Note

Role: function at 0051bbec. Size: 101 bytes. Signature: int FUN_0051bbec(int param_1,char *param_2); Callees: FUN_0051b60a, FUN_0051bf7a. Strings: none. Decomp: \nint FUN_0051bbec(int param_1,char *param_2)\n\n{\n int iVar1;\n \n iVar1 = 0;\n *param_2 = '\\x01';\n if (*(int *)(param_1 + 0x16c) != 0) {\n if (*param_2 != '\\0') {\n iVar1 =… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0051b60a, FUN_0051bf7a

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0051bbec(int param_1,char *param_2)\n\n{\n  int iVar1;\n  \n  iVar1 = 0;\n  *param_2 = '\\x01';\n  if (*(int *)(param_1 + 0x16c) != 0) {\n    if (*param_2 != '\\0') {\n      iVar1 = FUN_0051bf7a(param_1,*(int *)(param_1 + 0x16c),0,6);\n      if (iVar1 == -0x20d4) {\n        iVar1 = 0;\n        *param_2 = '\\0';\n      }\n      if (iVar1 != 0) {\n        return iVar1;\n      }\n    }\n    iVar1 = 0;\n    if ((*param_2 != '\\0') && (iVar1 = FUN_0051b60a(param_1,0,0,0), iVar1 == -0x20d4)) {\n      iVar1 = 0;\n      *param_2 = '\\0';\n    }\n  }\n  return iVar1;\n}\n\n
```
