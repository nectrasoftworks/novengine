# FUN_004fdec0 — `004fdec0`

| Field | Value |
|-------|-------|
| Entry | `004fdec0` |
| Size | 39 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004fdec0(undefined4 param_1);
```

## Note

Role: function at 004fdec0. Size: 39 bytes. Signature: undefined4 FUN_004fdec0(undefined4 param_1); Callees: FUN_0052ce80, EnterCriticalSection, LeaveCriticalSection. Strings: none. Decomp: \nundefined4 FUN_004fdec0(undefined4 param_1)\n\n{\n undefined4 uVar1;\n \n EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0086e330);\n uVar1 = FUN_0052ce80(param_1);\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0052ce80, EnterCriticalSection, LeaveCriticalSection

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004fdec0(undefined4 param_1)\n\n{\n  undefined4 uVar1;\n  \n  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0086e330);\n  uVar1 = FUN_0052ce80(param_1);\n  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0086e330);\n  return uVar1;\n}\n\n
```
