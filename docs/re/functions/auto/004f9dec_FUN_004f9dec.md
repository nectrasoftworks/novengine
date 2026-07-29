# FUN_004f9dec — `004f9dec`

| Field | Value |
|-------|-------|
| Entry | `004f9dec` |
| Size | 139 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004f9dec(int param_1,undefined4 param_2,int param_3);
```

## Note

Role: function at 004f9dec. Size: 139 bytes. Signature: undefined4 FUN_004f9dec(int param_1,undefined4 param_2,int param_3); Callees: FUN_0052c6bd. Strings: none. Decomp: \nundefined4 FUN_004f9dec(int param_1,undefined4 param_2,int param_3)\n\n{\n uint uVar1;\n uint uVar2;\n int iVar3;\n int iVar4;\n int iVar5;\n int iVar6;\n \n uVar2 = 1;\n iVar4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0052c6bd

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004f9dec(int param_1,undefined4 param_2,int param_3)\n\n{\n  uint uVar1;\n  uint uVar2;\n  int iVar3;\n  int iVar4;\n  int iVar5;\n  int iVar6;\n  \n  uVar2 = 1;\n  iVar4 = 0;\n  iVar6 = 0;\n  do {\n    if (uVar2 == 0) {\n      return 1;\n    }\n    uVar2 = (uint)*(ushort *)(param_1 + iVar4 * 2);\n    iVar3 = iVar4 + 1;\n    if ((uVar2 & 0xfffffc00) == 0xd800) {\n      uVar2 = uVar2 * 0x400 + (uint)*(ushort *)(param_1 + iVar3 * 2) + 0xfca02400;\n      iVar3 = iVar4 + 2;\n    }\n    uVar1 = (uint)*(ushort *)(param_3 + iVar6 * 2);\n    iVar5 = iVar6 + 1;\n    if ((uVar1 & 0xfffffc00) == 0xd800) {\n      uVar1 = uVar1 * 0x400 + (uint)*(ushort *)(param_3 + iVar5 * 2) + 0xfca02400;\n      iVar5 = iVar6 + 2;\n    }\n    uVar1 = FUN_0052c6bd(uVar1);\n    iVar4 = iVar3;\n    iVar6 = iVar5;\n  } while (uVar2 == uVar1);\n  return 0;\n}\n\n
```
