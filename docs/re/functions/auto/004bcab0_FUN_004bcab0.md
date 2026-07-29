# FUN_004bcab0 — `004bcab0`

| Field | Value |
|-------|-------|
| Entry | `004bcab0` |
| Size | 30 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bcab0(undefined4 param_1);
```

## Note

Role: function at 004bcab0. Size: 30 bytes. Signature: void FUN_004bcab0(undefined4 param_1); Callees: FUN_004eedb0, FUN_004bc760. Strings: none. Decomp: \nvoid FUN_004bcab0(undefined4 param_1)\n\n{\n undefined4 uVar1;\n \n uVar1 = FUN_004eedb0(param_1,0,0,0);\n FUN_004bc760(param_1,uVar1);\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004eedb0, FUN_004bc760

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bcab0(undefined4 param_1)\n\n{\n  undefined4 uVar1;\n  \n  uVar1 = FUN_004eedb0(param_1,0,0,0);\n  FUN_004bc760(param_1,uVar1);\n  return;\n}\n\n
```
