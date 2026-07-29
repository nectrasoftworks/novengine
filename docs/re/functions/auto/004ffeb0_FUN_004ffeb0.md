# FUN_004ffeb0 — `004ffeb0`

| Field | Value |
|-------|-------|
| Entry | `004ffeb0` |
| Size | 83 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int * FUN_004ffeb0(int *param_1,undefined4 param_2);
```

## Note

Role: function at 004ffeb0. Size: 83 bytes. Signature: int * FUN_004ffeb0(int *param_1,undefined4 param_2); Callees: FUN_004ff950. Strings: none. Decomp: \nint * FUN_004ffeb0(int *param_1,undefined4 param_2)\n\n{\n int *piVar1;\n int iVar2;\n \n piVar1 = (int *)param_1[1];\n while( true ) {\n if (piVar1 == param_1) {\n return (int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004ff950

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint * FUN_004ffeb0(int *param_1,undefined4 param_2)\n\n{\n  int *piVar1;\n  int iVar2;\n  \n  piVar1 = (int *)param_1[1];\n  while( true ) {\n    if (piVar1 == param_1) {\n      return (int *)0x0;\n    }\n    if ((*piVar1 == 1) && (iVar2 = FUN_004ff950(piVar1 + 3,param_2), iVar2 == 0)) break;\n    piVar1 = (int *)piVar1[1];\n  }\n  return piVar1;\n}\n\n
```
