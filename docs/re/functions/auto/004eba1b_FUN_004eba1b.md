# FUN_004eba1b — `004eba1b`

| Field | Value |
|-------|-------|
| Entry | `004eba1b` |
| Size | 123 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
char * FUN_004eba1b(char *param_1,byte *param_2,int param_3);
```

## Note

Role: function at 004eba1b. Size: 123 bytes. Signature: char * FUN_004eba1b(char *param_1,byte *param_2,int param_3); Callees: none. Strings: none. Decomp: \nchar * FUN_004eba1b(char *param_1,byte *param_2,int param_3)\n\n{\n char cVar1;\n bool bVar2;\n uint uVar3;\n uint uVar4;\n char *pcVar5;\n char *pcVar6;\n \n if (DAT_00866338… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nchar * FUN_004eba1b(char *param_1,byte *param_2,int param_3)\n\n{\n  char cVar1;\n  bool bVar2;\n  uint uVar3;\n  uint uVar4;\n  char *pcVar5;\n  char *pcVar6;\n  \n  if (DAT_00866338 == '\\0') {\n    for (uVar4 = 0; uVar4 < 0x100; uVar4 = uVar4 + 1) {\n      bVar2 = false;\n      if ((0x60 < uVar4) && (uVar4 < 0x7b)) {\n        bVar2 = true;\n      }\n      uVar3 = uVar4;\n      if (bVar2) {\n        uVar3 = uVar4 - 0x20;\n      }\n      (&DAT_0086643a)[uVar4] = (char)uVar3;\n    }\n    DAT_00866338 = '\\x01';\n  }\n  pcVar5 = param_1;\n  do {\n    param_3 = param_3 + -1;\n    pcVar6 = pcVar5;\n    if (param_3 == 0) break;\n    pcVar6 = pcVar5 + 1;\n    *pcVar5 = (&DAT_0086643a)[*param_2];\n    cVar1 = *pcVar5;\n    param_2 = param_2 + 1;\n    pcVar5 = pcVar6;\n  } while (cVar1 != '\\0');\n  if (param_3 == 0) {\n    *pcVar6 = '\\0';\n  }\n  return param_1;\n}\n\n
```
