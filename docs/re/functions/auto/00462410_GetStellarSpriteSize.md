# GetStellarSpriteSize — `00462410`

| Field | Value |
|-------|-------|
| Entry | `00462410` |
| Size | 159 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_00462410(short param_1);
```

## Note

Role: GetStellarSpriteSize(spob_index) — land radius size helper; fallback 0x96; uses SpriteBoundWidth. Confidence A.

## Callees

FUN_00462390, FUN_004701f0, FUN_00470120

## Strings

```
warning: tried to get size of nonexistent sprite for stellar 
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_00462410(short param_1)\n\n{\n  short sVar1;\n  int iVar2;\n  undefined4 uVar3;\n  \n  if ((((-1 < param_1) && (param_1 < 0x800)) &&\n      (*(short *)(DAT_005912a0 + 0x74) == *(short *)(param_1 * 0x498 + 0x14 + DAT_005912a8))) &&\n     (((sVar1 = *(short *)(param_1 * 0x498 + 0xe + DAT_005912a8), -1 < sVar1 && (sVar1 < 0x100)) &&\n      ((iVar2 = (&DAT_00596300)[sVar1], iVar2 != 0 && (*(int *)(iVar2 + 0x50) != 0)))))) {\n    uVar3 = FUN_00462390(iVar2);\n    return uVar3;\n  }\n  FUN_00470120("warning: tried to get size of nonexistent sprite for stellar ");\n  FUN_004701f0(param_1 + 0x80);\n  FUN_00470120(&DAT_0056c7b0);\n  return 0x96;\n}\n\n
```
