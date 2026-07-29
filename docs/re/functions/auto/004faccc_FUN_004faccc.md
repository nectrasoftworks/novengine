# FUN_004faccc — `004faccc`

| Field | Value |
|-------|-------|
| Entry | `004faccc` |
| Size | 847 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004faccc(int param_1);
```

## Note

Role: function at 004faccc. Size: 847 bytes. Signature: int FUN_004faccc(int param_1); Callees: FUN_004fe7c3, FUN_004fe3de, FUN_004fe546, FUN_004f9ed5, FUN_004fe674, FUN_004fe5cd, FUN_004fbe7d, FUN_004fe31a. Strings: none. Decomp: \nint FUN_004faccc(int param_1)\n\n{\n byte bVar1;\n uint uVar2;\n uint uVar3;\n char *pcVar4;\n int iVar5;\n int iVar6;\n int iVar7;\n uint uVar8;\n undefined *puVar9;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fe7c3, FUN_004fe3de, FUN_004fe546, FUN_004f9ed5, FUN_004fe674, FUN_004fe5cd, FUN_004fbe7d, FUN_004fe31a

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004faccc(int param_1)\n\n{\n  byte bVar1;\n  uint uVar2;\n  uint uVar3;\n  char *pcVar4;\n  int iVar5;\n  int iVar6;\n  int iVar7;\n  uint uVar8;\n  undefined *puVar9;\n  undefined4 uVar10;\n  undefined4 *local_24;\n  int local_1c;\n  int local_18;\n  char *local_14;\n  \n  local_24 = (undefined4 *)0x0;\n  iVar5 = FUN_004fe3de(0);\n  if (iVar5 == 0) {\nLAB_004faf50:\n    iVar7 = -0x1b5c;\n  }\n  else {\n    uVar2 = *(uint *)(param_1 + 0x14);\n    local_1c = 0;\n    while (iVar6 = FUN_004fbe7d(param_1,local_1c,&local_18,&local_14), pcVar4 = local_14, iVar7 = 0,\n          iVar6 != 0) {\n      iVar7 = 0;\n      while ((bVar1 = *(byte *)(local_18 + iVar7), bVar1 != 0 &&\n             (((byte)(&DAT_00578450)[bVar1] & uVar2) != 0))) {\n        iVar7 = iVar7 + 1;\n      }\n      if ((iVar7 != 0) && (bVar1 == 0)) {\n        iVar7 = FUN_004fe7c3(iVar5,local_18,iVar7);\n        if (iVar7 != 0) break;\n        if ((pcVar4[-1] == '\\0') || (pcVar4[-1] == '=')) {\n          if (*local_14 != '\\0') goto LAB_004fad8c;\nLAB_004fae49:\n          uVar10 = 1;\n          puVar9 = &DAT_005785e4;\n        }\n        else {\n          iVar7 = FUN_004fe7c3(iVar5,pcVar4 + -1,1);\n          if (iVar7 != 0) break;\nLAB_004fad8c:\n          uVar8
```
