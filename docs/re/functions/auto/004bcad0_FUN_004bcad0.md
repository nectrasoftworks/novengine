# FUN_004bcad0 — `004bcad0`

| Field | Value |
|-------|-------|
| Entry | `004bcad0` |
| Size | 42 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bcad0(undefined4 param_1);
```

## Note

Role: function at 004bcad0. Size: 42 bytes. Signature: void FUN_004bcad0(undefined4 param_1); Callees: FUN_004fc1c0, FUN_004bcb00. Strings: none. Decomp: \nvoid FUN_004bcad0(undefined4 param_1)\n\n{\n undefined1 local_100 [256];\n \n FUN_004fc1c0(local_100,param_1);\n FUN_004bcb00(local_100);\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fc1c0, FUN_004bcb00

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bcad0(undefined4 param_1)\n\n{\n  undefined1 local_100 [256];\n  \n  FUN_004fc1c0(local_100,param_1);\n  FUN_004bcb00(local_100);\n  return;\n}\n\n
```
