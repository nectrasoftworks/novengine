# FUN_0054debc — `0054debc`

| Field | Value |
|-------|-------|
| Entry | `0054debc` |
| Size | 228 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0054debc(int *param_1,int param_2);
```

## Note

Role: function at 0054debc. Size: 228 bytes. Signature: void FUN_0054debc(int *param_1,int param_2); Callees: FUN_005614b6, FUN_005614cc. Strings: none. Decomp: \nvoid FUN_0054debc(int *param_1,int param_2)\n\n{\n int iVar1;\n undefined4 *puVar2;\n undefined4 *puVar3;\n int iVar4;\n \n iVar1 = param_1[1];\n if ((param_2 < 0) || (1 <… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_005614b6, FUN_005614cc

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0054debc(int *param_1,int param_2)\n\n{\n  int iVar1;\n  undefined4 *puVar2;\n  undefined4 *puVar3;\n  int iVar4;\n  \n  iVar1 = param_1[1];\n  if ((param_2 < 0) || (1 < param_2)) {\n    *(undefined4 *)(*param_1 + 0x14) = 0xe;\n    *(int *)(*param_1 + 0x18) = param_2;\n    (**(code **)*param_1)(param_1);\n  }\n  if (param_2 == 1) {\n    for (iVar4 = *(int *)(iVar1 + 0x44); iVar4 != 0; iVar4 = *(int *)(iVar4 + 0x24)) {\n      if (*(char *)(iVar4 + 0x22) != '\\0') {\n        *(undefined1 *)(iVar4 + 0x22) = 0;\n        (**(code **)(iVar4 + 0x30))(param_1,iVar4 + 0x28);\n      }\n    }\n    *(undefined4 *)(iVar1 + 0x44) = 0;\n    for (iVar4 = *(int *)(iVar1 + 0x48); iVar4 != 0; iVar4 = *(int *)(iVar4 + 0x24)) {\n      if (*(char *)(iVar4 + 0x22) != '\\0') {\n        *(undefined1 *)(iVar4 + 0x22) = 0;\n        (**(code **)(iVar4 + 0x30))(param_1,iVar4 + 0x28);\n      }\n    }\n    *(undefined4 *)(iVar1 + 0x48) = 0;\n  }\n  puVar3 = *(undefined4 **)(iVar1 + 0x3c + param_2 * 4);\n  *(undefined4 *)(iVar1 + 0x3c + param_2 * 4) = 0;\n  while (puVar3 != (undefined4 *)0x0) {\n    puVar2 = (undefined4 *)*puVar3;\n    iVar4 = puVar3[1] + puVar3[2] + 0x10;\n    FUN_005614b6(param_1,puVar3,iVar4);\n    *(int *)(iVar1 + 0x4c)
```
