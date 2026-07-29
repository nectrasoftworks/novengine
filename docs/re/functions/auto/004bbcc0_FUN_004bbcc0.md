# FUN_004bbcc0 — `004bbcc0`

| Field | Value |
|-------|-------|
| Entry | `004bbcc0` |
| Size | 27 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bbcc0(int param_1,undefined4 param_2);
```

## Note

Role: function at 004bbcc0. Size: 27 bytes. Signature: void FUN_004bbcc0(int param_1,undefined4 param_2); Callees: FUN_004b8d80. Strings: none. Decomp: \nvoid FUN_004bbcc0(int param_1,undefined4 param_2)\n\n{\n FUN_004b8d80(param_2,0,0,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));\n return;\n}\n\n Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004b8d80

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bbcc0(int param_1,undefined4 param_2)\n\n{\n  FUN_004b8d80(param_2,0,0,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x10));\n  return;\n}\n\n
```
