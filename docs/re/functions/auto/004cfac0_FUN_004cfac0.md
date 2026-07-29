# FUN_004cfac0 — `004cfac0`

| Field | Value |
|-------|-------|
| Entry | `004cfac0` |
| Size | 78 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004cfac0(undefined4 param_1,undefined4 param_2,undefined1 *param_3);
```

## Note

Role: function at 004cfac0. Size: 78 bytes. Signature: void FUN_004cfac0(undefined4 param_1,undefined4 param_2,undefined1 *param_3); Callees: FUN_004eedb0, FUN_004eef30, FUN_004cfa60. Strings: none. Decomp: \nvoid FUN_004cfac0(undefined4 param_1,undefined4 param_2,undefined1 *param_3)\n\n{\n undefined1 uVar1;\n undefined1 local_104 [256];\n \n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004eedb0, FUN_004eef30, FUN_004cfa60

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004cfac0(undefined4 param_1,undefined4 param_2,undefined1 *param_3)\n\n{\n  undefined1 uVar1;\n  undefined1 local_104 [256];\n  \n  FUN_004cfa60(param_1,param_2,local_104);\n  uVar1 = FUN_004eedb0(local_104);\n  *param_3 = uVar1;\n  FUN_004eef30(param_3 + 1,local_104,*param_3);\n  return;\n}\n\n
```
