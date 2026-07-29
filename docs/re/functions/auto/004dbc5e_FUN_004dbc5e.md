# FUN_004dbc5e — `004dbc5e`

| Field | Value |
|-------|-------|
| Entry | `004dbc5e` |
| Size | 133 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004dbc5e(undefined4 param_1,undefined4 param_2,int param_3,undefined1 *param_4);
```

## Note

Role: function at 004dbc5e. Size: 133 bytes. Signature: int FUN_004dbc5e(undefined4 param_1,undefined4 param_2,int param_3,undefined1 *param_4); Callees: FUN_004db826, FUN_004dbb37, FUN_004db81b, FUN_00511546, FUN_0051231a. Strings: none. Decomp: \nint FUN_004dbc5e(undefined4 param_1,undefined4 param_2,int param_3,undefined1 *param_4)\n\n{\n int iVar1;\n int iVar2;\n \n iVar1 = FUN_004db81b(param_1);\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004db826, FUN_004dbb37, FUN_004db81b, FUN_00511546, FUN_0051231a

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004dbc5e(undefined4 param_1,undefined4 param_2,int param_3,undefined1 *param_4)\n\n{\n  int iVar1;\n  int iVar2;\n  \n  iVar1 = FUN_004db81b(param_1);\n  FUN_004db826(param_2);\n  if (param_4 != (undefined1 *)0x0) {\n    *param_4 = 0;\n  }\n  iVar2 = FUN_0051231a(param_1,param_2,param_4);\n  if (iVar2 == 0) {\n    if ((*(uint *)(iVar1 + 0x14) & 0x10) != 0) {\n      iVar2 = FUN_00511546(*(undefined4 *)(iVar1 + 0x50),0,1);\n      if (iVar2 != 0) {\n        return iVar2;\n      }\n      *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) & 0xffffffef;\n    }\n    *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x20;\n    iVar2 = 0;\n    if (param_3 != 0) {\n      FUN_004dbb37(param_1,param_2,param_3);\n    }\n  }\n  return iVar2;\n}\n\n
```
