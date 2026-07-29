# tls_callback_1 — `00880ee0`

| Field | Value |
|-------|-------|
| Entry | `00880ee0` |
| Size | 62 bytes |
| Status | `skip:runtime` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 tls_callback_1(undefined4 param_1,int param_2,undefined4 param_3);
```

## Note

PE bootstrap/TLS (tls_callback_1); not engine simulation logic.

## Callees

FUN_00881910

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 tls_callback_1(undefined4 param_1,int param_2,undefined4 param_3)\n\n{\n  if ((param_2 != 3) && (param_2 != 0)) {\n    return 1;\n  }\n  FUN_00881910(param_1,param_2,param_3);\n  return 1;\n}\n\n
```
