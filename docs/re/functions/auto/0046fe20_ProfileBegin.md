# ProfileBegin — `0046fe20`

| Field | Value |
|-------|-------|
| Entry | `0046fe20` |
| Size | 89 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0046fe20(short param_1);
```

## Note

Role: ProfileBegin(slot) — start profiler timer for slot. Confidence A.

## Callees

FUN_004d3b08

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0046fe20(short param_1)\n\n{\n  int iVar1;\n  undefined8 uVar2;\n  \n  if ((-1 < param_1) && (param_1 < 0x40)) {\n    iVar1 = (int)param_1;\n    uVar2 = FUN_004d3b08();\n    (&DAT_007ccde8)[iVar1 * 2] = (int)uVar2;\n    (&DAT_007ccdec)[iVar1 * 2] = (int)((ulonglong)uVar2 >> 0x20);\n    if ((DAT_007cda68 != -1) && ((&DAT_007cd9e8)[iVar1] == -1)) {\n      (&DAT_007cd9e8)[iVar1] = DAT_007cda68;\n    }\n    DAT_007cda68 = param_1;\n    return;\n  }\n  return;\n}\n\n
```
