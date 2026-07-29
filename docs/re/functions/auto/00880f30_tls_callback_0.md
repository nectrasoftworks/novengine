# tls_callback_0 — `00880f30`

| Field | Value |
|-------|-------|
| Entry | `00880f30` |
| Size | 144 bytes |
| Status | `skip:runtime` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 tls_callback_0(undefined4 param_1,int param_2,undefined4 param_3);
```

## Note

PE bootstrap/TLS (tls_callback_0); not engine simulation logic.

## Callees

FUN_00881910

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Removing unreachable block (ram,0x00880f75) */\n/* WARNING: Removing unreachable block (ram,0x00880f80) */\n/* WARNING: Removing unreachable block (ram,0x00880f86) */\n/* WARNING: Removing unreachable block (ram,0x00880f88) */\n/* WARNING: Removing unreachable block (ram,0x00880f93) */\n\nundefined4 tls_callback_0(undefined4 param_1,int param_2,undefined4 param_3)\n\n{\n  if (DAT_0088c05c != 2) {\n    DAT_0088c05c = 2;\n  }\n  if ((param_2 != 2) && (param_2 == 1)) {\n    FUN_00881910(param_1,1,param_3);\n    return 1;\n  }\n  return 1;\n}\n\n
```
