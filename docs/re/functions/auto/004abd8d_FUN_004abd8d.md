# FUN_004abd8d — `004abd8d`

| Field | Value |
|-------|-------|
| Entry | `004abd8d` |
| Size | 1442 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void __fastcall FUN_004abd8d(undefined4 param_1,int param_2);
```

## Note

Role: function at 004abd8d. Size: 1442 bytes. Signature: void __fastcall FUN_004abd8d(undefined4 param_1,int param_2); Callees: FUN_004bba90, FUN_00470120, FUN_004b6620, FUN_004b8d50, FUN_004bbd20, FUN_00477d00, FUN_004794d0, FUN_00477d60, FUN_004bbd30, FUN_00476400, FUN_00477ba0, FUN_00477c70, …. Strings: Setup.c | error loading color table, ID. Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004bba90, FUN_00470120, FUN_004b6620, FUN_004b8d50, FUN_004bbd20, FUN_00477d00, FUN_004794d0, FUN_00477d60, FUN_004bbd30, FUN_00476400, FUN_00477ba0, FUN_00477c70, FUN_00477c10, FUN_0047b7e0, FUN_00477cf0, FUN_004740d0, FUN_00477ce0, FUN_00476e10, FUN_004b6990, FUN_004b6b90, FUN_004701f0, FUN_0087557c

## Strings

```
Setup.c | error loading color table, ID 
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid __fastcall FUN_004abd8d(undefined4 param_1,int param_2)\n\n{\n  short sVar1;\n  short sVar2;\n  int in_EAX;\n  undefined4 uVar3;\n  short sStack00000108;\n  short sStack0000010a;\n  undefined2 uStack0000010c;\n  undefined2 uStack0000010e;\n  undefined2 in_stack_00000110;\n  undefined2 uStack00000112;\n  undefined2 in_stack_00000114;\n  \n  FUN_004b8d50(&DAT_00733bb4,in_EAX - param_2);\n  FUN_0087557c(&stack0x00000108,0,0,0xa0);\n  uVar3 = FUN_004bbd20(&DAT_00596d18,&stack0x00000108,(int)*(short *)(DAT_00596d10 + 0xc4));\n  FUN_00476400(uVar3);\n  FUN_00476e10();\n  DAT_00733bbc = *(undefined2 *)(DAT_00596d18 + 0x22);\n  DAT_00733bbe = *(short *)(DAT_00596d18 + 0x24);\n  _DAT_00733bc0 = *(undefined2 *)(DAT_00596d18 + 0x26);\n  DAT_00733bc2 = *(undefined2 *)(DAT_00596d18 + 0x28);\n  FUN_004b8d50(&DAT_00733bbc,-(int)DAT_00733bbe);\n  FUN_004b8d50(&DAT_00733bbc,0xf);\n  in_stack_00000114 = 0;\n  uStack00000112 = 0;\n  in_stack_00000110 = 0;\n  FUN_00477d60(DAT_00596d10);\n  FUN_00477ce0(DAT_00596d10);\n  FUN_00477cf0(DAT_00596d10);\n  FUN_00477d00(DAT_00596d10);\n  FUN_00477ba0();\n  FUN_00477c70();\n  FUN_004b6990();\n  FUN_004bb
```
