# FUN_004bcfa0 — `004bcfa0`

| Field | Value |
|-------|-------|
| Entry | `004bcfa0` |
| Size | 39 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bcfa0(void);
```

## Note

Role: function at 004bcfa0. Size: 39 bytes. Signature: void FUN_004bcfa0(void); Callees: FUN_004ffc50. Strings: 9:EVNova.ini. Decomp: \nvoid FUN_004bcfa0(void)\n\n{\n if (DAT_0085fb28 == 0) {\n DAT_0085fb28 = FUN_004ffc50("9:EVNova.ini");\n DAT_0085fb2c = 0;\n }\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004ffc50

## Strings

```
9:EVNova.ini
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bcfa0(void)\n\n{\n  if (DAT_0085fb28 == 0) {\n    DAT_0085fb28 = FUN_004ffc50("9:EVNova.ini");\n    DAT_0085fb2c = 0;\n  }\n  return;\n}\n\n
```
