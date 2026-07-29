# FUN_004fbc5c — `004fbc5c`

| Field | Value |
|-------|-------|
| Entry | `004fbc5c` |
| Size | 213 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 * FUN_004fbc5c(int param_1,undefined4 param_2,int param_3,int param_4,uint param_5);
```

## Note

Role: function at 004fbc5c. Size: 213 bytes. Signature: undefined4 * FUN_004fbc5c(int param_1,undefined4 param_2,int param_3,int param_4,uint param_5); Callees: FUN_004eb76d, FUN_00505975, FUN_004d35ea, FUN_004fb669. Strings: none. Decomp: \nundefined4 * FUN_004fbc5c(int param_1,undefined4 param_2,int param_3,int param_4,uint param_5)\n\n{\n char cVar1;\n uint uVar2;\n undefined4 *puVar3;\n \n FUN_004d35ea();\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004eb76d, FUN_00505975, FUN_004d35ea, FUN_004fb669

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 * FUN_004fbc5c(int param_1,undefined4 param_2,int param_3,int param_4,uint param_5)\n\n{\n  char cVar1;\n  uint uVar2;\n  undefined4 *puVar3;\n  \n  FUN_004d35ea();\n  FUN_004fb669(param_1);\n  if (((*(uint *)(param_1 + 8) & 0xff000000) == 0x2000000) &&\n     (param_5 = param_5 & 0xff000000, param_5 != 0x2000000)) {\n    if (param_5 == 0) {\n      if (param_3 == -1) {\n        param_3 = FUN_004eb76d(param_2);\n      }\n    }\n    else if ((param_5 == 0x1000000) && (param_3 == -1)) {\n      param_3 = FUN_00505975(param_2);\n    }\n  }\n  if (param_4 != 0) {\n    puVar3 = (undefined4 *)(param_4 + -0x1c);\n    (**(code **)(param_1 + 0x10))\n              (*(undefined4 *)(param_4 + -0x10),*(undefined4 *)(param_4 + -0xc),param_2,param_3);\n    while( true ) {\n      puVar3 = (undefined4 *)*puVar3;\nLAB_004fbd26:\n      if (puVar3 == (undefined4 *)0x0) break;\n      cVar1 = (**(code **)(param_1 + 0x10))(puVar3[3],puVar3[4],param_2,param_3);\n      if (cVar1 != '\\0') {\n        return puVar3;\n      }\n    }\n    return (undefined4 *)0x0;\n  }\n  uVar2 = (**(code **)(param_1 + 0xc))(param_2,param_3);\n  puVar3 = *(undefined4 **)(param_1 + 0x28 + (uVar2 % *(uint *)(param_1 + 4)) * 4);\n  goto LAB_004fbd26;\n}\n\n
```
