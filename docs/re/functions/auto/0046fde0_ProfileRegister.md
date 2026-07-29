# ProfileRegister — `0046fde0`

| Field | Value |
|-------|-------|
| Entry | `0046fde0` |
| Size | 44 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0046fde0(short param_1,undefined4 param_2);
```

## Note

Role: ProfileRegister(slot,name) — copy profiler section name into slot table. Confidence A.

## Callees

FUN_004d6030

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0046fde0(short param_1,undefined4 param_2)\n\n{\n  if ((-1 < param_1) && (param_1 < 0x40)) {\n    FUN_004d6030(&DAT_007cd1e8 + param_1 * 0x20,param_2,0x1f);\n    return;\n  }\n  return;\n}\n\n
```
