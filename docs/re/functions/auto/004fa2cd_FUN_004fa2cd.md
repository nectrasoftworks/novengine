# FUN_004fa2cd — `004fa2cd`

| Field | Value |
|-------|-------|
| Entry | `004fa2cd` |
| Size | 132 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004fa2cd(uint param_1,undefined4 param_2);
```

## Note

Role: function at 004fa2cd. Size: 132 bytes. Signature: undefined4 FUN_004fa2cd(uint param_1,undefined4 param_2); Callees: FUN_00505975, FUN_004fe546, FUN_004d35ea, FUN_004fb669, FUN_004fe501, FUN_004fa351. Strings: none. Decomp: \nundefined4 FUN_004fa2cd(uint param_1,undefined4 param_2)\n\n{\n undefined4 uVar1;\n int iVar2;\n undefined4 uVar3;\n \n iVar2 = 0;\n uVar3 = 0;\n FUN_004d35ea();\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_00505975, FUN_004fe546, FUN_004d35ea, FUN_004fb669, FUN_004fe501, FUN_004fa351

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004fa2cd(uint param_1,undefined4 param_2)\n\n{\n  undefined4 uVar1;\n  int iVar2;\n  undefined4 uVar3;\n  \n  iVar2 = 0;\n  uVar3 = 0;\n  FUN_004d35ea();\n  FUN_004fb669(param_2);\n  if ((param_1 & 0x2000000) == 0) {\n    if ((param_1 & 8) != 0) {\n      param_1 = param_1 | 1;\n    }\n    uVar1 = FUN_00505975(param_2);\n    iVar2 = FUN_004fe501(param_2,uVar1);\n    if (iVar2 != 0) {\n      uVar3 = FUN_004fa351(param_1 | 0x1000000,iVar2);\n    }\n  }\n  if (iVar2 != 0) {\n    FUN_004fe546(iVar2);\n  }\n  return uVar3;\n}\n\n
```
