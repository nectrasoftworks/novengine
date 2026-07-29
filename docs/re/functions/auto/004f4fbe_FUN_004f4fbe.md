# FUN_004f4fbe — `004f4fbe`

| Field | Value |
|-------|-------|
| Entry | `004f4fbe` |
| Size | 603 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004f4fbe(int param_1,undefined4 *param_2,undefined4 param_3);
```

## Note

Role: function at 004f4fbe. Size: 603 bytes. Signature: undefined4 FUN_004f4fbe(int param_1,undefined4 *param_2,undefined4 param_3); Callees: FUN_004fb52d, FUN_004fbe7d, FUN_004eb7e6, FUN_004fbd31, FUN_004fb5e6, FUN_004f3e0a, FUN_004eb866, FUN_004fbc47, FUN_004fa149. Strings: RESULT | $PRODUCT | $VERSION. Decomp: \nundefined4 FUN_004f4fbe(int param_1,undefined4 *param_2,undefined4 param_3)\n\n{\n bool bVar1;\n char *pcVar2;\n int iVar3;\n int iVar4;\n undefined4 uVar5;\n undefined4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fb52d, FUN_004fbe7d, FUN_004eb7e6, FUN_004fbd31, FUN_004fb5e6, FUN_004f3e0a, FUN_004eb866, FUN_004fbc47, FUN_004fa149

## Strings

```
RESULT | $PRODUCT | $VERSION
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004f4fbe(int param_1,undefined4 *param_2,undefined4 param_3)\n\n{\n  bool bVar1;\n  char *pcVar2;\n  int iVar3;\n  int iVar4;\n  undefined4 uVar5;\n  undefined4 *puVar6;\n  undefined4 local_31c;\n  undefined1 local_318 [256];\n  undefined1 local_218 [256];\n  undefined1 local_118 [256];\n  undefined1 local_18 [4];\n  char *local_14;\n  \n  local_31c = 0;\n  FUN_004eb7e6(local_118,param_2 + 0x51,0x100);\n  FUN_004f3e0a(local_218,local_118);\n  for (puVar6 = *(undefined4 **)(param_1 + 0x9a0); puVar6 != (undefined4 *)0x0;\n      puVar6 = (undefined4 *)*puVar6) {\n    if (puVar6[1] == 4) {\n      FUN_004f3e0a(local_318,puVar6 + 0x51);\n      iVar3 = FUN_004eb866(local_218,local_318);\n      if (iVar3 == 0) goto LAB_004f505e;\n    }\n  }\n  puVar6 = (undefined4 *)0x0;\nLAB_004f505e:\n  if ((((puVar6 == param_2) && (param_2[0x46] != 0)) &&\n      (pcVar2 = (char *)FUN_004fbd31(param_3,&DAT_00577e6c,0), pcVar2 != (char *)0x0)) &&\n     ((*pcVar2 != '\\0' && (iVar3 = FUN_004eb866(pcVar2,param_2 + 5), iVar3 == 0)))) {\n    pcVar2 = (char *)FUN_004fbd31(param_3,s_RESULT_00577e74,0);\n    if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\\0')) {\n      pcVar2 = (char *)FUN_004fbd31(param_3,s__PRODUCT_00577d44,0);\n
```
