# HandleShip — `00433050`

| Field | Value |
|-------|-------|
| Entry | `00433050` |
| Size | 9993 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_00433050(int param_1);
```

## Note

Role: HandleShip(ship) — per-ship tick. Validates type/govt/dude; weapon reloads; disabled damp vx/vy by 0.995; person/hail; position integrate x+=vx*frame_scale when not frozen; GetMaxSpeed; turn/fire tail. Confidence A. See GAME-LOOP.md.

## Callees

FUN_0043b020, FUN_00463a20, FUN_00441b40, FUN_00416070, FUN_004d5e10, FUN_00465090, FUN_00410dd0, FUN_004637a0, FUN_00410e80, FUN_004612c0, FUN_0046c160, FUN_00464520, FUN_0041e640, FUN_00464db0, FUN_0046f100, FUN_00426d10, FUN_004688e0, FUN_004642e0, FUN_00467e80, FUN_0046df70, FUN_00468190, FUN_00462ec0, FUN_00464600, FUN_0046c080

## Strings

```
warning: ship index  |  had bad type, setting to 0
 | warning: ship index  |  (type  | ) had bad govt, setting to -1
 | warning: ship index  |  (type  | ) had bad dude class, setting to -1
 | warning: ship index  |  (type  | ) had bad person class, setting to -1
 | warning: ship index 
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_00433050(int param_1)\n\n{\n  float fVar1;\n  short sVar2;\n  float fVar3;\n  double dVar4;\n  char cVar5;\n  char cVar6;\n  char cVar7;\n  short sVar8;\n  byte bVar12;\n  ushort uVar9;\n  uint uVar10;\n  undefined4 uVar11;\n  int iVar13;\n  int iVar14;\n  int iVar15;\n  bool bVar16;\n  bool bVar17;\n  float10 fVar18;\n  undefined1 local_14c [256];\n  float local_4c;\n  undefined4 local_48;\n  undefined4 uStack_44;\n  undefined4 local_3c;\n  uint local_38;\n  undefined4 uStack_34;\n  float local_30;\n  undefined4 uStack_2c;\n  double local_28;\n  float local_20;\n  float local_1c;\n  float local_18;\n  float local_14;\n  \n  local_3c = 0;\n  sVar8 = *(short *)(param_1 + 0x76);\n  if ((sVar8 < 0) || (0x2ff < sVar8)) {\n    *(undefined1 *)(param_1 + 0xb8) = 0;\n    return;\n  }\n  if (*(short *)(DAT_005912a4 + 10 + sVar8 * 0xabc) == -9999) {\n    *(undefined1 *)(param_1 + 0xb8) = 0;\n    return;\n  }\n  if ((sVar8 < 0) || (0x2ff < sVar8)) {\n    *(undefined2 *)(param_1 + 0x76) = 0;\n    FUN_00470120("warning: ship index ");\n    FUN_004701f0((int)*(short *)(param_1 + 0x86));\n    FUN_00470120(" had bad type, setting to 0\\n");\n  }\n  if ((*
```
