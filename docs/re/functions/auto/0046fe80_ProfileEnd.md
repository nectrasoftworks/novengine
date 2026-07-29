# ProfileEnd — `0046fe80`

| Field | Value |
|-------|-------|
| Entry | `0046fe80` |
| Size | 118 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0046fe80(short param_1);
```

## Note

Role: ProfileEnd(slot) — accumulate profiler ms for slot. Confidence A.

## Callees

FUN_004d3b08, FUN_004f2800

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0046fe80(short param_1)\n\n{\n  int iVar1;\n  int iVar2;\n  undefined8 uVar3;\n  \n  if ((-1 < param_1) && (param_1 < 0x40)) {\n    uVar3 = FUN_004d3b08();\n    iVar2 = (int)param_1;\n    iVar1 = FUN_004f2800((uint)uVar3 - (&DAT_007ccde8)[iVar2 * 2],\n                         ((int)((ulonglong)uVar3 >> 0x20) - (&DAT_007ccdec)[iVar2 * 2]) -\n                         (uint)((uint)uVar3 < (uint)(&DAT_007ccde8)[iVar2 * 2]),1000,0);\n    (&DAT_007cd0e8)[iVar2] = (&DAT_007cd0e8)[iVar2] + iVar1;\n    (&DAT_007ccfe8)[iVar2] = (&DAT_007ccfe8)[iVar2] + 1;\n    if ((DAT_007cda68 == param_1) && (DAT_007cda68 = (&DAT_007cd9e8)[iVar2], DAT_007cda68 == -1)) {\n      DAT_007cda68 = -1;\n    }\n    return;\n  }\n  return;\n}\n\n
```
