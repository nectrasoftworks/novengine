# FUN_004bcfd0 — `004bcfd0`

| Field | Value |
|-------|-------|
| Entry | `004bcfd0` |
| Size | 36 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bcfd0(void);
```

## Note

Role: function at 004bcfd0. Size: 36 bytes. Signature: void FUN_004bcfd0(void); Callees: FUN_004ffcc0, FUN_004bd090. Strings: none. Decomp: \nvoid FUN_004bcfd0(void)\n\n{\n FUN_004bd090();\n if (DAT_0085fb28 != 0) {\n FUN_004ffcc0(DAT_0085fb28);\n DAT_0085fb28 = 0;\n }\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004ffcc0, FUN_004bd090

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bcfd0(void)\n\n{\n  FUN_004bd090();\n  if (DAT_0085fb28 != 0) {\n    FUN_004ffcc0(DAT_0085fb28);\n    DAT_0085fb28 = 0;\n  }\n  return;\n}\n\n
```
