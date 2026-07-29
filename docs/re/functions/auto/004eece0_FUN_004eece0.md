# FUN_004eece0 — `004eece0`

| Field | Value |
|-------|-------|
| Entry | `004eece0` |
| Size | 47 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
float10 FUN_004eece0(double param_1);
```

## Note

Role: function at 004eece0. Size: 47 bytes. Signature: float10 FUN_004eece0(double param_1); Callees: FUN_005072a0. Strings: none. Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_005072a0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nfloat10 FUN_004eece0(double param_1)\n\n{\n  int iVar1;\n  float10 fVar2;\n  \n  fVar2 = (float10)param_1;\n  if ((byte)(fVar2 < (float10)_DAT_00577540 |\n            (byte)((ushort)((ushort)(NAN(fVar2) || NAN((float10)_DAT_00577540)) << 10) >> 8)) == 1)\n  {\n    iVar1 = FUN_005072a0(1);\n    *(undefined4 *)(iVar1 + 4) = 0x21;\n    return (float10)_DAT_0057cab4;\n  }\n  return SQRT(fVar2);\n}\n\n
```
