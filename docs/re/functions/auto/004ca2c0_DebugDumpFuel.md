# DebugDumpFuel — `004ca2c0`

| Field | Value |
|-------|-------|
| Entry | `004ca2c0` |
| Size | 3949 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004ca2c0(void);
```

## Note

Role: function at 004ca2c0. Signature (decomp): void FUN_004ca2c0(void). Callees (sample): FUN_0046d250, FUN_0046e3c0, FUN_0046eeb0, FUN_0046f690, FUN_004bbb10, FUN_004ca2c0, FUN_004f0eb0, FUN_004f1000, FUN_004f1080, FUN_004f1180. Strings: 'pilotlog.txt', 'pilotlog.txt', ');\n    FUN_004bbb10();\n    FUN_004f0eb0(iVar4,', '%i:%02i AM', '%i:%02i PM', 'Game version:      %s'. Source: prior decomp export 004ca2c0_FUN_004ca2c0.c.

## Callees

FUN_0046d250, FUN_0046f690, FUN_004f1180, FUN_004f0eb0, FUN_0046e3c0, FUN_0046eeb0, FUN_004f1080, FUN_004f1000, FUN_004bbb10

## Strings

```
pilotlog.txt | pilotlog.txt | EV Nova pilot data dump

 | Output on %i/%i/%i at  | %i:%02i PM | 1.0.A | Game version:      %s | Plugins loaded:
 | Nova Plug-Ins |   none
 | female | female
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004ca2c0(void)\n\n{\n  short sVar1;\n  char cVar2;\n  short sVar3;\n  int iVar4;\n  undefined **ppuVar5;\n  char *pcVar6;\n  int iVar7;\n  int iVar8;\n  short sVar9;\n  undefined8 uVar10;\n  short local_120;\n  short local_11e;\n  short local_11c;\n  undefined4 local_11a;\n  short sStack_118;\n  undefined1 local_110 [256];\n  \n  if (*(short *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) == 0) {\n    return;\n  }\n  iVar4 = FUN_004f1180("pilotlog.txt",&DAT_0056e495);\n  if (iVar4 != 0) {\n    FUN_004f1000();\n    iVar4 = FUN_004f1180("pilotlog.txt",&DAT_0056e4a9);\n    if (iVar4 == 0) {\n      return;\n    }\n    FUN_004f0eb0(iVar4,"EV Nova pilot data dump\\n\\n");\n    FUN_004bbb10();\n    FUN_004f0eb0(iVar4,"Output on %i/%i/%i at ",(int)local_11e,(int)local_11c,(int)local_120);\n    sVar3 = (short)local_11a;\n    if (sVar3 < 0xc) {\n      FUN_004f0eb0(iVar4,"%i:%02i AM",(int)sVar3,(int)sStack_118);\n    }\n    else {\n      if (sVar3 == 0xc) {\n        uVar10 = CONCAT44((int)sStack_118,0xc);\n      }\n      else {\n        uVar10 = CONCAT44((int)sStack_118,sVar3 + -0xc);\n      }\n      FUN_004f0eb0(iVar4,"%i:%02i PM",uVar10);\n    }\n    FUN_004f0eb0(iVar4,&DAT_0056e4ed);\n    FUN_004f0eb0(iVar4,"Game version:
```
