# FUN_004eeff0 — `004eeff0`

| Field | Value |
|-------|-------|
| Entry | `004eeff0` |
| Size | 1185 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
char * FUN_004eeff0(int param_1,int *param_2,uint *param_3);
```

## Note

Role: function at 004eeff0. Size: 1185 bytes. Signature: char * FUN_004eeff0(int param_1,int *param_2,uint *param_3); Callees: FUN_005072a0. Strings: none. Decomp: \nchar * FUN_004eeff0(int param_1,int *param_2,uint *param_3)\n\n{\n bool bVar1;\n undefined2 uVar2;\n undefined2 uVar3;\n uint uVar4;\n uint uVar5;\n int iVar6;\n ushort… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_005072a0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nchar * FUN_004eeff0(int param_1,int *param_2,uint *param_3)\n\n{\n  bool bVar1;\n  undefined2 uVar2;\n  undefined2 uVar3;\n  uint uVar4;\n  uint uVar5;\n  int iVar6;\n  ushort uVar7;\n  int iVar8;\n  char *pcVar9;\n  char *pcVar10;\n  undefined4 local_1c;\n  undefined4 local_18;\n  uint local_14;\n  uint local_10;\n  \n  uVar4 = local_18;\n  pcVar9 = (char *)(param_1 + 1);\n  local_1c = 1;\n  uVar2 = (undefined2)(local_18 >> 0x10);\n  local_18 = local_18 & 0xffffff00;\n  uVar5 = local_18;\n  local_14 = 0;\n  local_10 = 0;\n  iVar8 = (int)*pcVar9;\n  if (iVar8 == 0x25) {\n    local_18 = (uint)CONCAT21(uVar2,*pcVar9) << 8;\n    *param_3 = 1;\n    param_3[1] = local_18;\n    param_3[2] = 0;\n    param_3[3] = 0;\n    return (char *)(param_1 + 2);\n  }\n  while( true ) {\n    bVar1 = true;\n    uVar3 = local_1c._2_2_;\n    switch(iVar8) {\n    case 0x20:\n      if (local_1c._1_1_ != '\\x01') {\n        local_1c._0_2_ = CONCAT11(2,(char)local_1c);\n        local_1c = CONCAT22(uVar3,(ushort)local_1c);\n      }\n      break;\n    default:\n      bVar1 = false;\n      break;\n    case 0x23:\n      local_1c = CONCAT13(1,(undefined3)local_1c);\n      break;\n    case 0x2b:\n      local_1c._0_2_ = CONCAT11(1,(char)local_1c);\n      local_1c = CO
```
