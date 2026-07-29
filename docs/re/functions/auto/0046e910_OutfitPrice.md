# OutfitPrice — `0046e910`

| Field | Value |
|-------|-------|
| Entry | `0046e910` |
| Size | 52 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0046e910(int param_1,int param_2);
```

## Note

Role: OutfitPrice — outfit cost helper with mass-flag scale (runtime outfit table). Confidence A.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0046e910(int param_1,int param_2)\n\n{\n  int iVar1;\n  int iVar2;\n  \n  iVar1 = *(int *)(param_1 + 0x24);\n  if (0 < iVar1) {\n    iVar2 = iVar1;\n    if (((*(ushort *)(param_1 + 0x16) & 0x200) != 0) &&\n       (iVar2 = iVar1 * *(short *)(param_2 + 0x9ee), iVar2 < iVar1)) {\n      iVar2 = iVar1;\n    }\n    return iVar2;\n  }\n  return 0;\n}\n\n
```
