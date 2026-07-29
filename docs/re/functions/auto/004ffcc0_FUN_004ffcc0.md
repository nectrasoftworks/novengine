# FUN_004ffcc0 — `004ffcc0`

| Field | Value |
|-------|-------|
| Entry | `004ffcc0` |
| Size | 86 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004ffcc0(int *param_1);
```

## Note

Role: function at 004ffcc0. Size: 86 bytes. Signature: void FUN_004ffcc0(int *param_1); Callees: FUN_004d87d0. Strings: none. Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d87d0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Switch with 1 destination removed at 0x004ffcdb */\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_004ffcc0(int *param_1)\n\n{\n  int *piVar1;\n  int *piVar2;\n  \n  if (param_1 != (int *)0x0) {\n    piVar2 = (int *)param_1[1];\n    while (piVar2 != param_1) {\n      if (*piVar2 == 2) {\n        FUN_004d87d0(piVar2[3]);\n      }\n      piVar1 = (int *)piVar2[1];\n      FUN_004d87d0(piVar2);\n      piVar2 = piVar1;\n    }\n    FUN_004d87d0(param_1);\n  }\n  return;\n}\n\n
```
