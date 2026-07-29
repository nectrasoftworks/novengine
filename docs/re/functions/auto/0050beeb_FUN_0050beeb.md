# FUN_0050beeb — `0050beeb`

| Field | Value |
|-------|-------|
| Entry | `0050beeb` |
| Size | 827 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0050beeb(int *param_1,char param_2,char param_3,char param_4,int *param_5,undefined1 *param_6);
```

## Note

Role: function at 0050beeb. Size: 827 bytes. Signature: int FUN_0050beeb(int *param_1,char param_2,char param_3,char param_4,int *param_5,undefined1 *param_6); Callees: FUN_004fe1f9, FUN_00509598, FUN_0050c472, FUN_00509d74, FUN_0050c729, FUN_00509a06, FUN_004fe5b8, FUN_0050c226, FUN_0050be8a, FUN_004fe64b, FUN_00509749, FUN_004dabe9, …. Strings: none. Decomp: \nint FUN_0050beeb(int *param_1,char param_2,char param_3,char param_4,int *param_5,\n undefined1 *param_6)\n\n{\n uint uVar1;\n undefined1 uVar2;\n char cVar3;\n int iVar4;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fe1f9, FUN_00509598, FUN_0050c472, FUN_00509d74, FUN_0050c729, FUN_00509a06, FUN_004fe5b8, FUN_0050c226, FUN_0050be8a, FUN_004fe64b, FUN_00509749, FUN_004dabe9, FUN_005097f3, FUN_004fe25f

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0050beeb(int *param_1,char param_2,char param_3,char param_4,int *param_5,\n                undefined1 *param_6)\n\n{\n  uint uVar1;\n  undefined1 uVar2;\n  char cVar3;\n  int iVar4;\n  int iVar5;\n  byte *pbVar6;\n  byte *pbVar7;\n  int iVar8;\n  byte *pbVar9;\n  undefined4 *puVar10;\n  bool bVar11;\n  uint uStack_144;\n  int local_140;\n  int iStack_134;\n  int local_12c;\n  int local_128;\n  byte abStack_124 [256];\n  int iStack_24;\n  uint uStack_20;\n  undefined4 uStack_1c;\n  \n  local_140 = 0;\n  local_12c = -1;\n  iVar8 = 0;\n  local_128 = 0;\n  *param_5 = 0;\n  if (param_6 != (undefined1 *)0x0) {\n    *param_6 = 0;\n  }\n  uVar2 = FUN_004fe64b(param_1,1);\n  iVar4 = FUN_005097f3(param_1,param_2,&local_128);\n  if (iVar4 != 0) goto LAB_0050c1bd;\n  if (*(int *)(local_128 + 0x140) == 0) {\n    if ((param_4 != '\\0') && (cVar3 = FUN_00509a06(param_1,0), cVar3 == '\\0')) {\n      local_140 = -0x1c26;\n      iVar4 = local_140;\n      goto LAB_0050c1bd;\n    }\n    iVar4 = FUN_0050c472(local_128);\n    if (iVar4 != 0) goto LAB_0050c1bd;\n  }\n  if ((param_2 == '\\0') || (*(char *)(local_128 + 0x10) != '\\0')) {\n    iVar4 = (**(code **)(local_128 + 0x24))(local_128,&local_12c);\n    if (iVar4 == 0) {\n      iVar5 = FUN_0
```
