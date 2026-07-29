# FUN_004f3ccc — `004f3ccc`

| Field | Value |
|-------|-------|
| Entry | `004f3ccc` |
| Size | 318 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004f3ccc(undefined4 param_1,char param_2,int param_3);
```

## Note

Role: function at 004f3ccc. Size: 318 bytes. Signature: int FUN_004f3ccc(undefined4 param_1,char param_2,int param_3); Callees: FUN_004fbe7d, FUN_004eb76d, FUN_004eb994, FUN_004eb866, FUN_004fbc47, FUN_004eb89c, FUN_004eb9f2, FUN_004fb6a9. Strings: $TIME | $TIME$. Decomp: \nint FUN_004f3ccc(undefined4 param_1,char param_2,int param_3)\n\n{\n char cVar1;\n int iVar2;\n int iVar3;\n undefined4 uVar4;\n int iVar5;\n bool bVar6;\n undefined4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fbe7d, FUN_004eb76d, FUN_004eb994, FUN_004eb866, FUN_004fbc47, FUN_004eb89c, FUN_004eb9f2, FUN_004fb6a9

## Strings

```
$TIME | $TIME$
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004f3ccc(undefined4 param_1,char param_2,int param_3)\n\n{\n  char cVar1;\n  int iVar2;\n  int iVar3;\n  undefined4 uVar4;\n  int iVar5;\n  bool bVar6;\n  undefined4 local_118;\n  int local_114;\n  undefined1 local_110 [256];\n  \n  iVar5 = 0;\n  while (iVar2 = FUN_004fbe7d(param_1,iVar5,0,0), iVar2 != 0) {\n    iVar5 = iVar5 + 1;\n  }\n  while( true ) {\n    bVar6 = iVar5 == 0;\n    iVar5 = iVar5 + -1;\n    if (bVar6) {\n      return 0;\n    }\n    FUN_004fbe7d(param_1,0,&local_118,&local_114);\n    cVar1 = *(char *)(local_114 + -1);\n    iVar2 = FUN_004eb866(local_118,s__TIME_00577cf8);\n    if (((iVar2 == 0) || (iVar2 = FUN_004eb89c(local_118,s__TIME__00577d00,6), iVar2 == 0)) &&\n       (iVar2 = FUN_004eb9f2(local_114), iVar2 != 0)) {\n      if (param_2 == '\\0') {\n        iVar2 = -1;\n      }\n      else {\n        iVar2 = 1;\n      }\n      iVar3 = FUN_004eb9f2(local_114);\n      iVar3 = iVar3 + param_3 * iVar2;\n      if ((cVar1 == '\\0') || (cVar1 == '=')) {\n        iVar3 = ((iVar3 + 0x1eU) / 0x3c) * 0x3c;\n      }\n      local_114 = FUN_004eb994(local_110,iVar3);\n    }\n    uVar4 = FUN_004eb76d(local_114,CONCAT31((int3)((uint)&local_114 >> 8),cVar1),0,0);\n    uVar4 = FUN_004eb76d(local_118,local_114,uVa
```
