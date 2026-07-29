# FUN_004eefc0 — `004eefc0`

| Field | Value |
|-------|-------|
| Entry | `004eefc0` |
| Size | 45 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
char * FUN_004eefc0(int param_1,char param_2,int param_3);
```

## Note

Role: function at 004eefc0. Size: 45 bytes. Signature: char * FUN_004eefc0(int param_1,char param_2,int param_3); Callees: none. Strings: none. Decomp: \nchar * FUN_004eefc0(int param_1,char param_2,int param_3)\n\n{\n char *pcVar1;\n char *pcVar2;\n bool bVar4;\n char *pcVar3;\n \n pcVar1 = (char *)0x0;\n if (param_1 == 0) {\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nchar * FUN_004eefc0(int param_1,char param_2,int param_3)\n\n{\n  char *pcVar1;\n  char *pcVar2;\n  bool bVar4;\n  char *pcVar3;\n  \n  pcVar1 = (char *)0x0;\n  if (param_1 == 0) {\n    return (char *)0x0;\n  }\n  bVar4 = false;\n  pcVar3 = (char *)(param_1 + -1 + param_3);\n  do {\n    pcVar2 = pcVar3;\n    if (param_3 == 0) break;\n    param_3 = param_3 + -1;\n    pcVar2 = pcVar3 + -1;\n    bVar4 = param_2 == *pcVar3;\n    pcVar3 = pcVar2;\n  } while (!bVar4);\n  if (bVar4) {\n    pcVar1 = pcVar2 + 1;\n  }\n  return pcVar1;\n}\n\n
```
