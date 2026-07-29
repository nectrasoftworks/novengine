# LoadResourceMap — `004ce4d0`

| Field | Value |
|-------|-------|
| Entry | `004ce4d0` |
| Size | 354 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004ce4d0(undefined4 param_1);
```

## Note

Role: LoadResourceMap — load BRGR resource.map; BE field swaps; entry disk 0x10A→runtime 0x110. Confidence A.

## Callees

FUN_004d86d0, FUN_00500d80, FUN_004ff900, FUN_004ff850, FUN_00500f80, FUN_004d87d0, FUN_004d6010, FUN_00501710

## Strings

```
resource.map
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004ce4d0(undefined4 param_1)\n\n{\n  int iVar1;\n  int iVar2;\n  uint *puVar3;\n  uint uVar4;\n  uint uVar5;\n  int *piVar6;\n  uint *puVar7;\n  uint *local_20;\n  uint local_1c;\n  uint *local_14;\n  \n  if (DAT_00864f38 == 0) {\n    DAT_00864f38 = FUN_004ff850();\n  }\n  iVar1 = FUN_004d86d0(0x2c);\n  iVar2 = FUN_00500d80(iVar1,param_1,0);\n  if (iVar2 == 0) {\n    puVar3 = (uint *)FUN_00501710(iVar1,"resource.map");\n    if (puVar3 != (uint *)0x0) {\n      uVar4 = puVar3[1];\n      if (uVar4 != 0) {\n        uVar5 = *puVar3;\n        local_14 = (uint *)((int)puVar3 +\n                           (uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 |\n                           uVar5 << 0x18));\n        local_1c = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 | uVar4 << 0x18;\n        *(uint *)(iVar1 + 0x28) = local_1c;\n        local_20 = (uint *)FUN_004d86d0(*(int *)(iVar1 + 0x28) * 0xc);\n        *(uint **)(iVar1 + 0x24) = local_20;\n        do {\n          uVar4 = local_14[2];\n          if (uVar4 != 0) {\n            uVar5 = local_14[1];\n            puVar7 = (uint *)((int)puVar3 +\n                             (uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff
```
