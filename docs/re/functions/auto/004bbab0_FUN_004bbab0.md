# FUN_004bbab0 — `004bbab0`

| Field | Value |
|-------|-------|
| Entry | `004bbab0` |
| Size | 18 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bbab0(undefined4 param_1);
```

## Note

Role: function at 004bbab0. Size: 18 bytes. Signature: void FUN_004bbab0(undefined4 param_1); Callees: FUN_004b8a90, FUN_004bbaa0. Strings: none. Decomp: \nvoid FUN_004bbab0(undefined4 param_1)\n\n{\n undefined4 uVar1;\n \n uVar1 = FUN_004bbaa0(param_1);\n FUN_004b8a90(uVar1);\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004b8a90, FUN_004bbaa0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bbab0(undefined4 param_1)\n\n{\n  undefined4 uVar1;\n  \n  uVar1 = FUN_004bbaa0(param_1);\n  FUN_004b8a90(uVar1);\n  return;\n}\n\n
```
