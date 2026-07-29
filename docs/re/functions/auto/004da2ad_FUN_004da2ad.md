# FUN_004da2ad — `004da2ad`

| Field | Value |
|-------|-------|
| Entry | `004da2ad` |
| Size | 195 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004da2ad(void);
```

## Note

Role: function at 004da2ad. Size: 195 bytes. Signature: void FUN_004da2ad(void); Callees: FUN_004fe25f, FUN_004dabe9, FUN_00509323, FUN_004fe546. Strings: none. Decomp: \nvoid FUN_004da2ad(void)\n\n{\n if (DAT_008700f8 != 0) {\n FUN_00509323(DAT_008700f8);\n DAT_008700f8 = 0;\n }\n if (DAT_00870930 != 0) {\n FUN_004fe546(DAT_00870930);\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fe25f, FUN_004dabe9, FUN_00509323, FUN_004fe546

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004da2ad(void)\n\n{\n  if (DAT_008700f8 != 0) {\n    FUN_00509323(DAT_008700f8);\n    DAT_008700f8 = 0;\n  }\n  if (DAT_00870930 != 0) {\n    FUN_004fe546(DAT_00870930);\n    DAT_00870930 = 0;\n  }\n  while (DAT_008701b4 != 0) {\n    FUN_00509323(DAT_008701b4);\n  }\n  while (DAT_00870138 != 0) {\n    FUN_004dabe9(DAT_00870138);\n  }\n  if ((DAT_00576ce8 != (undefined1 *)0x0) &&\n     (DAT_00576ce8 != (undefined1 *)((int)&DAT_00865afd + 3))) {\n    DAT_00865afd._3_1_ = *DAT_00576ce8;\n    DAT_00576ce8 = DAT_00576ce8 + -3;\n    FUN_004fe25f(DAT_00576ce8);\n    DAT_00576ce8 = (undefined1 *)((int)&DAT_00865afd + 3);\n  }\n  if (DAT_008707f8 == &LAB_00509fa2) {\n    DAT_008707f8 = (undefined1 *)0x0;\n  }\n  DAT_00870e08 = 0;\n  return;\n}\n\n
```
