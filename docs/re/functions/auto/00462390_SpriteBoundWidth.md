# SpriteBoundWidth — `00462390`

| Field | Value |
|-------|-------|
| Entry | `00462390` |
| Size | 47 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
short FUN_00462390(int param_1);
```

## Note

Role: SpriteBoundWidth(obj) — returns bound width (right-left) or 0x20 fallback. Confidence A.

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nshort FUN_00462390(int param_1)\n\n{\n  if (param_1 == 0) {\n    return 0x20;\n  }\n  if (((*(int *)(param_1 + 0x50) != 0) && (-1 < *(int *)(param_1 + 0x68))) &&\n     (*(int *)(param_1 + 0x68) < *(int *)(param_1 + 0x54))) {\n    return *(short *)(param_1 + 0x20) - *(short *)(param_1 + 0x1c);\n  }\n  return 0x20;\n}\n\n
```
