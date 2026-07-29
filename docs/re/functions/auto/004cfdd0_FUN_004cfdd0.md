# FUN_004cfdd0 — `004cfdd0`

| Field | Value |
|-------|-------|
| Entry | `004cfdd0` |
| Size | 2030 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004cfdd0(undefined4 param_1,short *param_2);
```

## Note

Role: function at 004cfdd0. Size: 2030 bytes. Signature: void FUN_004cfdd0(undefined4 param_1,short *param_2); Callees: FUN_004d3af5, FUN_004bcbc0, FUN_004b6850, FUN_004eedb0, FUN_004d3ae6, FUN_004f1900, FUN_004b68a0, FUN_004d7b10, FUN_004d0640, FUN_004d72f0, FUN_004cea90, FUN_004cea20, …. Strings: none. Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d3af5, FUN_004bcbc0, FUN_004b6850, FUN_004eedb0, FUN_004d3ae6, FUN_004f1900, FUN_004b68a0, FUN_004d7b10, FUN_004d0640, FUN_004d72f0, FUN_004cea90, FUN_004cea20, FUN_004d5e10, FUN_004b8e90, FUN_004cf1c0, FUN_004d0d00, FUN_004d72a0, FUN_004ab8d0

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Switch with 1 destination removed at 0x004d048f */\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_004cfdd0(undefined4 param_1,short *param_2)\n\n{\n  uint uVar1;\n  char cVar2;\n  short sVar3;\n  undefined4 uVar4;\n  uint uVar5;\n  int iVar6;\n  int *piVar7;\n  int iVar8;\n  int iVar9;\n  uint *puVar10;\n  short sVar11;\n  int iVar12;\n  undefined4 unaff_EBP;\n  int *unaff_EDI;\n  bool bVar13;\n  undefined2 local_48;\n  uint local_46;\n  short local_3e;\n  short local_3c;\n  undefined2 local_3a;\n  char local_35;\n  short local_34;\n  short sStack_32;\n  undefined2 local_30;\n  undefined2 uStack_2e;\n  uint uStack_2c;\n  int local_28;\n  uint local_24;\n  int local_20;\n  short local_1c;\n  short local_1a;\n  undefined4 local_18;\n  short local_12;\n  undefined2 uStack_10;\n  undefined2 uStack_e;\n  \n  iVar9 = DAT_00864f40;\n  uStack_10 = (undefined2)unaff_EBP;\n  uStack_e = (undefined2)((uint)unaff_EBP >> 0x10);\n  local_35 = '\\0';\n  local_28 = 0;\n  uVar4 = FUN_004cea20();\n  local_30 = (undefined2)uVar4;\n  uStack_2e = (undefined2)((uint)uVar4 >> 0x10);\n  FUN_004ab8d0(0);\n  do {\n    uVar5 = FUN_004d72f0();\n    if (uVar5 == 0) break;\n  } while ((uVar5 & 0x8000) !
```
