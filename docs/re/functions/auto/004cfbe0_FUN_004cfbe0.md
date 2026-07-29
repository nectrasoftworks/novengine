# FUN_004cfbe0 — `004cfbe0`

| Field | Value |
|-------|-------|
| Entry | `004cfbe0` |
| Size | 30 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004cfbe0(int param_1,undefined1 *param_2);
```

## Note

Role: function at 004cfbe0. Size: 30 bytes. Signature: void FUN_004cfbe0(int param_1,undefined1 *param_2); Callees: FUN_004d6010. Strings: none. Decomp: \nvoid FUN_004cfbe0(int param_1,undefined1 *param_2)\n\n{\n if (*(int *)(param_1 + 0x1c) == 0) {\n *param_2 = 0;\n }\n else {\n FUN_004d6010(param_2,*(int *)(param_1 + 0x1c));\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d6010

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004cfbe0(int param_1,undefined1 *param_2)\n\n{\n  if (*(int *)(param_1 + 0x1c) == 0) {\n    *param_2 = 0;\n  }\n  else {\n    FUN_004d6010(param_2,*(int *)(param_1 + 0x1c));\n  }\n  return;\n}\n\n
```
