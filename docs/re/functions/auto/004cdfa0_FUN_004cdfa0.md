# FUN_004cdfa0 — `004cdfa0`

| Field | Value |
|-------|-------|
| Entry | `004cdfa0` |
| Size | 128 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004cdfa0(int param_1,short param_2);
```

## Note

Role: function at 004cdfa0. Size: 128 bytes. Signature: int FUN_004cdfa0(int param_1,short param_2); Callees: none. Strings: none. Decomp: \nint FUN_004cdfa0(int param_1,short param_2)\n\n{\n undefined4 *puVar1;\n int iVar2;\n int iVar3;\n int *piVar4;\n \n if (DAT_00864f38 == (undefined4 *)0x0) {\n return 0;\n }\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004cdfa0(int param_1,short param_2)\n\n{\n  undefined4 *puVar1;\n  int iVar2;\n  int iVar3;\n  int *piVar4;\n  \n  if (DAT_00864f38 == (undefined4 *)0x0) {\n    return 0;\n  }\n  puVar1 = (undefined4 *)*DAT_00864f38;\n  do {\n    if (puVar1 == (undefined4 *)0x0) {\n      return 0;\n    }\n    iVar3 = *(int *)(puVar1[2] + 0x28);\n    piVar4 = *(int **)(puVar1[2] + 0x24);\n    while( true ) {\n      if (iVar3 == 0) goto LAB_004ce00c;\n      if (*piVar4 == param_1) break;\n      piVar4 = piVar4 + 3;\n      iVar3 = iVar3 + -1;\n    }\n    iVar2 = piVar4[1];\n    for (iVar3 = piVar4[2]; iVar3 != 0; iVar3 = iVar3 + -1) {\n      if (*(short *)(iVar2 + 0xc) == param_2) {\n        return iVar2;\n      }\n      iVar2 = iVar2 + 0x110;\n    }\nLAB_004ce00c:\n    puVar1 = (undefined4 *)*puVar1;\n  } while( true );\n}\n\n
```
