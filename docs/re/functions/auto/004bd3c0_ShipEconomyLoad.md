# ShipEconomyLoad — `004bd3c0`

| Field | Value |
|-------|-------|
| Entry | `004bd3c0` |
| Size | 38894 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bd3c0(void);
```

## Note

Role: function at 004bd3c0. Signature (decomp): void FUN_004bd3c0(void). Callees (sample): FUN_004683b0, FUN_0046b9b0, FUN_0046bc90, FUN_0046bdf0, FUN_0046d250, FUN_0046d380, FUN_0046e910, FUN_0046e950, FUN_0046eeb0, FUN_00470120, FUN_00470150, FUN_004701f0. Strings: 'warning: ', 'warning: ', 'warning: ', 'warning: ', 'warning: ignoring reference to nonexistent stellar ID ', ' in system '. Source: prior decomp export 004bd3c0_FUN_004bd3c0.c.

## Callees

FUN_004cd0b0, FUN_004ce470, FUN_0046e950, FUN_0046bc90, FUN_004bba90, FUN_004cd230, FUN_004ce370, FUN_00470120, FUN_004fc170, FUN_004d8ba0, FUN_00477c70, FUN_0046b9b0, FUN_00470390, FUN_004d6010, FUN_004d6030, FUN_004ab8d0, FUN_0046d250, FUN_004d8b80, FUN_00470150, FUN_004b6960, FUN_0046e910, FUN_004d60e0, FUN_0046bdf0, FUN_0046eeb0

## Strings

```
warning:  | ) custom landing picture not found
 | warning:  | ) has a bar but no bar description
 | warning: ignoring reference to nonexistent stellar ID  |  in system  | warning:  | ) lacks landing picture for stellar type
 | warning:  | ) lacks landing description
 | warning: ignoring link from  | ) to nonexistent system 
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nvoid FUN_004bd3c0(void)\n\n{\n  short *psVar1;\n  uint *puVar2;\n  ushort *puVar3;\n  float fVar4;\n  byte bVar5;\n  ushort uVar6;\n  bool bVar7;\n  float fVar8;\n  float fVar9;\n  int *piVar10;\n  int *piVar11;\n  char cVar12;\n  undefined2 uVar13;\n  short sVar14;\n  int iVar15;\n  undefined4 uVar16;\n  short sVar17;\n  int iVar18;\n  int iVar19;\n  undefined *puVar20;\n  int iVar21;\n  short sVar22;\n  short sVar23;\n  int iVar24;\n  uint uVar25;\n  short sVar26;\n  uint uVar27;\n  undefined2 auStackY_1099c [4];\n  undefined2 auStackY_10994 [4];\n  undefined2 auStackY_1098c [4];\n  undefined2 auStackY_10984 [1038];\n  short asStackY_10168 [4];\n  short asStackY_10160 [15348];\n  char acStackY_8978 [32704];\n  char *pcVar28;\n  short local_9a4;\n  short local_9a2;\n  short local_9a0;\n  undefined4 local_99c;\n  undefined2 local_998;\n  undefined2 local_996;\n  undefined4 local_98c;\n  undefined2 local_988;\n  undefined2 local_986;\n  undefined1 local_97a [2];\n  char acStack_978 [2048];\n  undefined1 local_178 [4];\n  undefined *local_174;\n  int local_170;\n  int local_16c;\n  short local_168 [8];\n  undefined1 *local_158;\n  int local_154;\n  uint
```
