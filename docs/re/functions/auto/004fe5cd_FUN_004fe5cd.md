# FUN_004fe5cd — `004fe5cd`

| Field | Value |
|-------|-------|
| Entry | `004fe5cd` |
| Size | 105 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004fe5cd(int *param_1,int param_2);
```

## Note

Role: function at 004fe5cd. Size: 105 bytes. Signature: undefined4 FUN_004fe5cd(int *param_1,int param_2); Callees: FUN_005060f4, FUN_004fe636, FUN_00504616, FUN_00506f00, FUN_004d35ea. Strings: none. Decomp: \nundefined4 FUN_004fe5cd(int *param_1,int param_2)\n\n{\n char cVar1;\n int iVar2;\n undefined4 uVar3;\n \n uVar3 = 0;\n FUN_004d35ea();\n FUN_005060f4();\n FUN_00504616();\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_005060f4, FUN_004fe636, FUN_00504616, FUN_00506f00, FUN_004d35ea

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004fe5cd(int *param_1,int param_2)\n\n{\n  char cVar1;\n  int iVar2;\n  undefined4 uVar3;\n  \n  uVar3 = 0;\n  FUN_004d35ea();\n  FUN_005060f4();\n  FUN_00504616();\n  cVar1 = FUN_004fe636(param_1);\n  if (cVar1 == '\\0') {\n    iVar2 = param_2;\n    if (param_2 == 0) {\n      iVar2 = 1;\n    }\n    iVar2 = FUN_00506f00(*param_1,iVar2);\n    if (iVar2 == 0) {\n      uVar3 = 0xffffe4a4;\n    }\n    else {\n      *param_1 = iVar2;\n      param_1[2] = param_2;\n      *(undefined1 *)(param_1 + 3) = 0;\n      *(undefined1 *)((int)param_1 + 0xd) = 1;\n    }\n  }\n  else {\n    uVar3 = 0xffffe4a6;\n  }\n  return uVar3;\n}\n\n
```
