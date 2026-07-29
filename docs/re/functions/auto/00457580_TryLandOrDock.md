# TryLandOrDock — `00457580`

| Field | Value |
|-------|-------|
| Entry | `00457580` |
| Size | 9002 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_00457580(void);
```

## Note

Role: TryLandOrDock — land gates: |v|≤0.75/frame/axis, R=75 or sprite_width×1.75, approach timer 0x2ee uninhabited, hypergate/wormhole flags2. License noise at top. Confidence A. Bible §7.

## Callees

FUN_0046e850, FUN_0047e2d0, FUN_00426dd0, FUN_004eb76d, FUN_004eb81d, FUN_004d6010, FUN_0041af90, FUN_004d6030, FUN_004688e0, FUN_0046eeb0, FUN_00470120, FUN_004cda50, FUN_00478d70, FUN_0045d320, FUN_0046d4b0, FUN_0046ab60, FUN_0046ede0, FUN_0042f1b0, FUN_004701f0, FUN_0046d250, FUN_004159e0, FUN_00455e10, FUN_00419210, FUN_0046e860

## Strings

```
EV NovaEV NovaEV | EV NovaEV NovaEV | EV NovaEV NovaEV | EV NovaEV NovaEV | EV NovaEV NovaEV | EV Nova License.lcs | landing on spob 
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_00457580(void)\n\n{\n  char *pcVar1;\n  float fVar2;\n  float fVar3;\n  ushort uVar4;\n  ushort uVar5;\n  bool bVar6;\n  byte bVar7;\n  char cVar8;\n  short sVar9;\n  short sVar10;\n  short sVar11;\n  int iVar12;\n  uint uVar13;\n  byte bVar14;\n  int iVar15;\n  ushort uVar16;\n  ushort uVar17;\n  int iVar18;\n  undefined4 uVar19;\n  undefined2 local_262;\n  undefined1 local_260;\n  byte local_25f;\n  bool local_25e;\n  undefined4 local_25c;\n  undefined1 local_258 [256];\n  uint local_158;\n  uint local_154;\n  undefined4 local_150;\n  undefined4 local_14c;\n  byte local_148;\n  byte bStack_147;\n  byte bStack_146;\n  byte local_144;\n  byte bStack_143;\n  byte bStack_142;\n  char local_140;\n  byte bStack_13f;\n  byte bStack_13d;\n  byte local_13c;\n  byte bStack_13b;\n  byte bStack_13a;\n  char local_138;\n  undefined4 local_134;\n  undefined4 local_130;\n  undefined4 local_12c;\n  undefined4 uStack_128;\n  undefined1 uStack_124;\n  float local_120;\n  float local_11c;\n  int local_118;\n  undefined1 local_114 [256];\n  int local_14;\n  \n  _local_148 = s_EV_NovaEV_NovaEV_0056c667._0_4_;\n  local_118 = DAT_005912a0;\n  _local_144 = s_EV_Nova
```
