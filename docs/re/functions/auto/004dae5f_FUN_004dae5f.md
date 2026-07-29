# FUN_004dae5f — `004dae5f`

| Field | Value |
|-------|-------|
| Entry | `004dae5f` |
| Size | 769 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004dae5f(undefined4 param_1,char *param_2,char param_3,char param_4,int param_5,int param_6,undefined4 *param_7);
```

## Note

Role: function at 004dae5f. Size: 769 bytes. Signature: int FUN_004dae5f(undefined4 param_1,char *param_2,char param_3,char param_4,int param_5,int param_6,undefined4 *param_7); Callees: FUN_004dad42, FUN_004dad00, FUN_00509ded, FUN_004fe64b, FUN_004da738, FUN_004daaf0, FUN_004dabe9, FUN_00509bfb, FUN_004da480, FUN_004dad25, FUN_004dad5f, FUN_004dac8a, …. Strings: none. Decomp: \nint FUN_004dae5f(undefined4 param_1,char *param_2,char param_3,char param_4,int param_5,int param_6,\n undefined4 *param_7)\n\n{\n bool bVar1;\n bool bVar2;\n char *pcVar3;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004dad42, FUN_004dad00, FUN_00509ded, FUN_004fe64b, FUN_004da738, FUN_004daaf0, FUN_004dabe9, FUN_00509bfb, FUN_004da480, FUN_004dad25, FUN_004dad5f, FUN_004dac8a, FUN_004da8c8, FUN_004fe5b8

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004dae5f(undefined4 param_1,char *param_2,char param_3,char param_4,int param_5,int param_6,\n                undefined4 *param_7)\n\n{\n  bool bVar1;\n  bool bVar2;\n  char *pcVar3;\n  char cVar4;\n  undefined1 uVar5;\n  int iVar6;\n  undefined4 uVar7;\n  char *pcVar8;\n  char *pcVar9;\n  int local_144;\n  int local_140;\n  int local_13c;\n  int local_138;\n  char local_12c [256];\n  undefined1 local_2c;\n  undefined1 local_2b;\n  char local_2a;\n  undefined1 local_29;\n  undefined1 local_28;\n  int local_18;\n  int local_14;\n  \n  bVar2 = false;\n  bVar1 = false;\n  pcVar8 = (char *)0x0;\n  local_144 = 0;\n  local_140 = 0;\n  iVar6 = FUN_004da8c8(param_1,param_2,0,0);\n  if ((iVar6 != 0) && (iVar6 != -0x1c23)) goto LAB_004db107;\n  if (iVar6 == 0) {\n    if ((param_3 == '\\0') && (param_4 == '\\0')) {\n      iVar6 = -0x1c24;\n      goto LAB_004db107;\n    }\n    iVar6 = FUN_004da8c8(param_1,param_2,local_12c,0);\n    if (iVar6 != 0) goto LAB_004db107;\n    if (local_2a != '\\0') {\n      iVar6 = FUN_004da738(param_1,param_2);\n      if (iVar6 != 0) goto LAB_004db107;\n      goto LAB_004daf28;\n    }\n  }\n  else {\nLAB_004daf28:\n    bVar1 = true;\n  }\n  if (bVar1) {\n    pcVar8 = local_12c;\n    for (iVar6 = 0x47; iVar6 !
```
