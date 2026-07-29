# FUN_004fdef0 — `004fdef0`

| Field | Value |
|-------|-------|
| Entry | `004fdef0` |
| Size | 27 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004fdef0(undefined4 param_1);
```

## Note

Role: function at 004fdef0. Size: 27 bytes. Signature: void FUN_004fdef0(undefined4 param_1); Callees: FUN_0052ce50, FUN_004fdf10. Strings: none. Decomp: \nvoid FUN_004fdef0(undefined4 param_1)\n\n{\n if (DAT_00870954 == 0) {\n FUN_0052ce50();\n }\n FUN_004fdf10(param_1);\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0052ce50, FUN_004fdf10

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004fdef0(undefined4 param_1)\n\n{\n  if (DAT_00870954 == 0) {\n    FUN_0052ce50();\n  }\n  FUN_004fdf10(param_1);\n  return;\n}\n\n
```
