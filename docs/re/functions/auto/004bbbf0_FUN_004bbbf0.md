# FUN_004bbbf0 — `004bbbf0`

| Field | Value |
|-------|-------|
| Entry | `004bbbf0` |
| Size | 177 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bbbf0(int param_1,undefined4 *param_2);
```

## Note

Role: function at 004bbbf0. Size: 177 bytes. Signature: void FUN_004bbbf0(int param_1,undefined4 *param_2); Callees: FUN_004b8d80, FUN_004b8a70, FUN_004b8530. Strings: none. Decomp: \nvoid FUN_004bbbf0(int param_1,undefined4 *param_2)\n\n{\n undefined4 uVar1;\n undefined1 local_38 [8];\n uint local_30;\n undefined4 local_2c;\n undefined4 local_28;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004b8d80, FUN_004b8a70, FUN_004b8530

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bbbf0(int param_1,undefined4 *param_2)\n\n{\n  undefined4 uVar1;\n  undefined1 local_38 [8];\n  uint local_30;\n  undefined4 local_2c;\n  undefined4 local_28;\n  undefined4 local_24;\n  undefined4 local_20;\n  undefined4 local_1c;\n  undefined4 local_18;\n  undefined4 local_14;\n  \n  if ((param_2 != (undefined4 *)0x0) && (param_1 != 0)) {\n    if (DAT_00870064 != 0) {\n      FUN_004b8d80(local_38,0,0,param_2[3],param_2[4]);\n      local_30 = param_2[6] + 7 & 0xfffffff8;\n      local_2c = *param_2;\n      local_28 = param_2[1];\n      local_24 = param_2[2];\n      local_20 = param_2[3];\n      local_1c = param_2[4];\n      local_18 = param_2[5];\n      local_14 = param_2[6];\n      uVar1 = FUN_004b8a70(DAT_00870064,local_38,param_1,1,0);\n      FUN_004b8530(local_38,uVar1);\n      return;\n    }\n    return;\n  }\n  return;\n}\n\n
```
