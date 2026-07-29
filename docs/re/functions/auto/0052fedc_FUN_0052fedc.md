# FUN_0052fedc — `0052fedc`

| Field | Value |
|-------|-------|
| Entry | `0052fedc` |
| Size | 221 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_0052fedc(int param_1,int param_2);
```

## Note

Role: function at 0052fedc. Size: 221 bytes. Signature: undefined4 FUN_0052fedc(int param_1,int param_2); Callees: FUN_00543220. Strings: none. Decomp: \nundefined4 FUN_0052fedc(int param_1,int param_2)\n\n{\n int iVar1;\n undefined4 uVar2;\n uint uVar3;\n int iVar4;\n uint uVar5;\n \n iVar1 = *(int *)(param_1 + 0x1c);\n if… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_00543220

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_0052fedc(int param_1,int param_2)\n\n{\n  int iVar1;\n  undefined4 uVar2;\n  uint uVar3;\n  int iVar4;\n  uint uVar5;\n  \n  iVar1 = *(int *)(param_1 + 0x1c);\n  if (*(int *)(iVar1 + 0x2c) == 0) {\n    uVar2 = (**(code **)(param_1 + 0x20))\n                      (*(undefined4 *)(param_1 + 0x28),\n                       1 << ((byte)*(undefined4 *)(iVar1 + 0x1c) & 0x1f),1);\n    *(undefined4 *)(iVar1 + 0x2c) = uVar2;\n    if (*(int *)(iVar1 + 0x2c) == 0) {\n      return 1;\n    }\n  }\n  if (*(int *)(iVar1 + 0x20) == 0) {\n    *(int *)(iVar1 + 0x20) = 1 << ((byte)*(undefined4 *)(iVar1 + 0x1c) & 0x1f);\n    *(undefined4 *)(iVar1 + 0x28) = 0;\n    *(undefined4 *)(iVar1 + 0x24) = 0;\n  }\n  uVar3 = param_2 - *(int *)(param_1 + 0x10);\n  uVar5 = *(uint *)(iVar1 + 0x20);\n  if (uVar3 < uVar5) {\n    uVar5 = uVar5 - *(int *)(iVar1 + 0x28);\n    if (uVar3 < uVar5) {\n      uVar5 = uVar3;\n    }\n    FUN_00543220(*(int *)(iVar1 + 0x2c) + *(int *)(iVar1 + 0x28),*(int *)(param_1 + 0xc) - uVar3,\n                 uVar5);\n    iVar4 = uVar3 - uVar5;\n    if (iVar4 == 0) {\n      *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + uVar5;\n      if (*(int *)(iVar1 + 0x28) == *(int *)(iVar1 + 0x20)) {\n        *(undefine
```
