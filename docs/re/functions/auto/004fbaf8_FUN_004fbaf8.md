# FUN_004fbaf8 — `004fbaf8`

| Field | Value |
|-------|-------|
| Entry | `004fbaf8` |
| Size | 58 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004fbaf8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4);
```

## Note

Role: function at 004fbaf8. Size: 58 bytes. Signature: void FUN_004fbaf8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4); Callees: FUN_00505975, FUN_004fb6a9. Strings: none. Decomp: \nvoid FUN_004fbaf8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)\n\n{\n undefined4 uVar1;\n \n if (param_4 == 0) {\n uVar1 = 0;\n }\n else {\n uVar1 =… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_00505975, FUN_004fb6a9

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004fbaf8(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)\n\n{\n  undefined4 uVar1;\n  \n  if (param_4 == 0) {\n    uVar1 = 0;\n  }\n  else {\n    uVar1 = 0x3d;\n  }\n  uVar1 = FUN_00505975(param_2,param_3,param_4,uVar1,0,0x1000000);\n  FUN_004fb6a9(param_1,param_2,uVar1);\n  return;\n}\n\n
```
