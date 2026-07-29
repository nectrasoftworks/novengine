# OutfitShopDialog — `0048ea70`

| Field | Value |
|-------|-------|
| Entry | `0048ea70` |
| Size | 6389 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0048ea70(void);
```

## Note

Role: function at 0048ea70. Signature (decomp): void FUN_0048ea70(void). Callees (sample): FUN_00427770, FUN_00446150, FUN_00448020, FUN_00448660, FUN_00448670, FUN_0045d0a0, FUN_0045d320, FUN_00461bc0, FUN_00462ec0, FUN_00463260, FUN_00463470, FUN_00463550. Strings: 'purchasing outfit', 'selling outfit'. Source: prior decomp export 0048ea70_FUN_0048ea70.c.

## Callees

FUN_00497430, FUN_004d17b0, FUN_0046e8b0, FUN_0045d320, FUN_004637a0, FUN_00465c10, FUN_004cfdb0, FUN_004683b0, FUN_00448670, FUN_00461bc0, FUN_00427770, FUN_004656a0, FUN_004d5e10, FUN_004cd1a0, FUN_00470220, FUN_00446150, FUN_004b8ca0, FUN_00477c70, FUN_004cf960, FUN_004cf760, FUN_0046bbf0, thunk_FUN_008745b6, FUN_004982a0, FUN_0045d0a0

## Strings

```
purchasing outfit | warning: player's cash went below zero | selling outfit
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_0048ea70(void)\n\n{\n  undefined2 uVar1;\n  undefined2 uVar2;\n  undefined2 uVar3;\n  undefined2 uVar4;\n  ushort uVar5;\n  bool bVar6;\n  bool bVar7;\n  char cVar8;\n  short sVar9;\n  undefined4 uVar10;\n  short sVar11;\n  undefined1 *puVar12;\n  short sVar13;\n  int iVar14;\n  short sVar15;\n  int iVar16;\n  int iVar17;\n  float10 fVar18;\n  undefined1 local_662 [2];\n  undefined1 local_660 [4];\n  undefined1 local_65c [10];\n  ushort local_652;\n  int local_650;\n  short local_64a;\n  uint local_648;\n  uint local_644;\n  int local_640;\n  uint local_63c;\n  undefined4 local_638;\n  uint local_634;\n  char local_62e;\n  int local_62c;\n  int local_628;\n  short local_622;\n  undefined4 uStack_620;\n  undefined2 auStack_61c [510];\n  float local_220;\n  float local_21c;\n  undefined1 local_214 [256];\n  int local_114;\n  undefined1 local_110 [256];\n  \n  local_62e = '\\0';\n  sVar9 = 0;\n  do {\n    iVar16 = (int)sVar9;\n    uVar1 = (&DAT_005993b6)[iVar16];\n    uVar2 = (&DAT_005993b8)[iVar16];\n    *(undefined2 *)((int)&uStack_620 + iVar16 * 2) = (&DAT_005993b4)[iVar16];\n    auStack_61c[iVar16 + -1] = uVar1;\n    auStack_61c[iVar16] =
```
