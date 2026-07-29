# FUN_004aeda0 — `004aeda0`

| Field | Value |
|-------|-------|
| Entry | `004aeda0` |
| Size | 623 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004aeda0(void);
```

## Note

Role: function at 004aeda0. Signature (decomp): void FUN_004aeda0(void). Callees (sample): FUN_00470120, FUN_00470150, FUN_004701f0, FUN_004703c0, FUN_0047b7a0, FUN_00497500, FUN_004ab3b0, FUN_004ab8d0, FUN_004aeda0, FUN_004b4ee0. Strings: 'warning: ', 'warning: '. Source: prior decomp export 004aeda0_FUN_004aeda0.c.

## Callees

FUN_004ab3b0, FUN_00470150, FUN_00470120, FUN_004703c0, FUN_00497500, FUN_004ab8d0, FUN_004701f0, FUN_004b4ee0, FUN_0047b7a0

## Strings

```
warning:  | ) lacks target picture
 | warning:  | ) lacks shipyard picture

```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004aeda0(void)\n\n{\n  char cVar1;\n  short sVar2;\n  int iVar3;\n  short sVar4;\n  \n  iVar3 = 0;\n  sVar4 = 0;\n  do {\n    (&DAT_0085d27e)[iVar3] = 0xffff;\n    (&DAT_0085d280)[iVar3] = 0xffff;\n    (&DAT_0085d282)[iVar3] = 0xffff;\n    (&DAT_0085d284)[iVar3] = 0xffff;\n    (&DAT_0085d286)[iVar3] = 0xffff;\n    (&DAT_0085d288)[iVar3] = 0xffff;\n    sVar2 = sVar4 + 1;\n    (&DAT_00591afc)[sVar4] = 0;\n    (&DAT_005926fc)[sVar4] = 0;\n    (&DAT_00593f00)[sVar4] = 0;\n    (&DAT_00594b00)[sVar4] = 0;\n    (&DAT_00595700)[sVar4] = 0;\n    iVar3 = iVar3 + 6;\n    (&DAT_005932fc)[sVar4] = 0;\n    sVar4 = sVar2;\n  } while (sVar2 < 0x300);\n  sVar4 = 0;\n  iVar3 = 0;\n  do {\n    FUN_004ab8d0(0);\n    sVar2 = FUN_004b4ee0((int)sVar4);\n    if (0 < sVar2) {\n      FUN_004ab3b0(DAT_00575a90,DAT_00575a94);\n      if ((&DAT_00596d44)[sVar4] == 0) {\n        *(undefined2 *)(DAT_005912a4 + 0xa0c + iVar3) =\n             *(undefined2 *)(DAT_005912a4 + 0xa08 + iVar3);\n        if (sVar4 != 0x2ff) {\n          cVar1 = FUN_004703c0();\n          if ((cVar1 != '\\0') && ((&DAT_00596d44)[*(short *)(DAT_005912a4 + 0xa0c + iVar3)] == 0)) {\n            FUN_00470120("warning: ");\n            FUN_00470150(DAT_005912a4 + iVar3 + 0x6c
```
