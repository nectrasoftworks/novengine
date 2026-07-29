# FUN_0052bbbf — `0052bbbf`

| Field | Value |
|-------|-------|
| Entry | `0052bbbf` |
| Size | 37 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0052bbbf(undefined4 param_1);
```

## Note

Role: function at 0052bbbf. Size: 37 bytes. Signature: void FUN_0052bbbf(undefined4 param_1); Callees: FUN_004d35ea, FUN_0052ba71, FUN_004fe25f. Strings: none. Decomp: \nvoid FUN_0052bbbf(undefined4 param_1)\n\n{\n int iVar1;\n \n FUN_004d35ea();\n while( true ) {\n iVar1 = FUN_0052ba71(param_1);\n if (iVar1 == 0) break;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d35ea, FUN_0052ba71, FUN_004fe25f

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0052bbbf(undefined4 param_1)\n\n{\n  int iVar1;\n  \n  FUN_004d35ea();\n  while( true ) {\n    iVar1 = FUN_0052ba71(param_1);\n    if (iVar1 == 0) break;\n    FUN_004fe25f(iVar1);\n  }\n  return;\n}\n\n
```
