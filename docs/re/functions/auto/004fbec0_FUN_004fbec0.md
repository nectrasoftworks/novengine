# FUN_004fbec0 — `004fbec0`

| Field | Value |
|-------|-------|
| Entry | `004fbec0` |
| Size | 83 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004fbec0(char *param_1);
```

## Note

Role: function at 004fbec0. Size: 83 bytes. Signature: void FUN_004fbec0(char *param_1); Callees: none. Strings: none. Decomp: \nvoid FUN_004fbec0(char *param_1)\n\n{\n char cVar1;\n char *pcVar2;\n char *pcVar3;\n \n cVar1 = *param_1;\n pcVar2 = param_1;\n while ((pcVar2 = pcVar2 + 1, cVar1 == ' ' ||… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004fbec0(char *param_1)\n\n{\n  char cVar1;\n  char *pcVar2;\n  char *pcVar3;\n  \n  cVar1 = *param_1;\n  pcVar2 = param_1;\n  while ((pcVar2 = pcVar2 + 1, cVar1 == ' ' || (pcVar3 = param_1, cVar1 == '\\t'))) {\n    cVar1 = *pcVar2;\n  }\n  while (cVar1 != '\\0') {\n    *param_1 = cVar1;\n    param_1 = param_1 + 1;\n    if ((cVar1 != ' ') && (cVar1 != '\\t')) {\n      pcVar3 = param_1;\n    }\n    cVar1 = *pcVar2;\n    pcVar2 = pcVar2 + 1;\n  }\n  *pcVar3 = '\\0';\n  return;\n}\n\n
```
