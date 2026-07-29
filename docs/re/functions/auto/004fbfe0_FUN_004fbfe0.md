# FUN_004fbfe0 — `004fbfe0`

| Field | Value |
|-------|-------|
| Entry | `004fbfe0` |
| Size | 142 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
char * FUN_004fbfe0(char *param_1,uint param_2,uint param_3);
```

## Note

Role: function at 004fbfe0. Size: 142 bytes. Signature: char * FUN_004fbfe0(char *param_1,uint param_2,uint param_3); Callees: none. Strings: none. Decomp: \nchar * FUN_004fbfe0(char *param_1,uint param_2,uint param_3)\n\n{\n uint uVar1;\n char cVar2;\n uint uVar3;\n \n uVar3 = param_3 & 0xff;\n if ((uVar3 == 0) || (9 < uVar3)) {\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nchar * FUN_004fbfe0(char *param_1,uint param_2,uint param_3)\n\n{\n  uint uVar1;\n  char cVar2;\n  uint uVar3;\n  \n  uVar3 = param_3 & 0xff;\n  if ((uVar3 == 0) || (9 < uVar3)) {\n    uVar3 = 10;\n  }\n  else {\n    param_2 = param_2 % *(uint *)(&DAT_005702c4 + uVar3 * 4);\n  }\n  while (uVar3 = uVar3 - 1, uVar3 != 0) {\n    uVar1 = *(uint *)(&DAT_005702c4 + uVar3 * 4);\n    cVar2 = '0';\n    if (uVar1 <= param_2) {\n      param_3 = param_3 | 0x8000;\n      cVar2 = '0';\n      do {\n        param_2 = param_2 - uVar1;\n        cVar2 = cVar2 + '\\x01';\n      } while (uVar1 <= param_2);\n    }\n    if ((param_3 & 0x8000) != 0) {\n      *param_1 = cVar2;\n      param_1 = param_1 + 1;\n    }\n  }\n  *param_1 = (char)param_2 + '0';\n  if ((param_3 & 0x4000) == 0) {\n    param_1[1] = '\\0';\n  }\n  return param_1 + 1;\n}\n\n
```
