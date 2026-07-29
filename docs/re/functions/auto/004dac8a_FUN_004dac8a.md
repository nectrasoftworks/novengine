# FUN_004dac8a — `004dac8a`

| Field | Value |
|-------|-------|
| Entry | `004dac8a` |
| Size | 66 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004dac8a(int param_1);
```

## Note

Role: function at 004dac8a. Size: 66 bytes. Signature: int FUN_004dac8a(int param_1); Callees: FUN_0050e683, FUN_0050b75d, FUN_004dac8a. Strings: none. Decomp: \nint FUN_004dac8a(int param_1)\n\n{\n int iVar1;\n int iVar2;\n \n if (*(int *)(param_1 + 0x138) == 0) {\n if (*(int *)(param_1 + 0x134) == 0) {\n iVar1 =… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0050e683, FUN_0050b75d, FUN_004dac8a

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004dac8a(int param_1)\n\n{\n  int iVar1;\n  int iVar2;\n  \n  if (*(int *)(param_1 + 0x138) == 0) {\n    if (*(int *)(param_1 + 0x134) == 0) {\n      iVar1 = FUN_0050b75d(param_1);\n      if (iVar1 == 0) {\n        return 0;\n      }\n      return iVar1;\n    }\n    iVar1 = FUN_0050e683(param_1);\n  }\n  else {\n    iVar1 = FUN_004dac8a(*(int *)(param_1 + 0x138));\n  }\n  iVar2 = 0;\n  if (iVar1 != 0) {\n    iVar2 = iVar1;\n  }\n  return iVar2;\n}\n\n
```
