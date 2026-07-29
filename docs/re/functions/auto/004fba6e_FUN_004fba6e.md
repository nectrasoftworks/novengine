# FUN_004fba6e — `004fba6e`

| Field | Value |
|-------|-------|
| Entry | `004fba6e` |
| Size | 83 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004fba6e(undefined4 param_1,undefined4 param_2,char *param_3);
```

## Note

Role: function at 004fba6e. Size: 83 bytes. Signature: void FUN_004fba6e(undefined4 param_1,undefined4 param_2,char *param_3); Callees: FUN_004eb76d, FUN_004fb6a9. Strings: none. Decomp: \nvoid FUN_004fba6e(undefined4 param_1,undefined4 param_2,char *param_3)\n\n{\n bool bVar1;\n undefined4 uVar2;\n undefined4 uVar3;\n \n bVar1 = false;\n if ((param_3 != (char… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004eb76d, FUN_004fb6a9

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004fba6e(undefined4 param_1,undefined4 param_2,char *param_3)\n\n{\n  bool bVar1;\n  undefined4 uVar2;\n  undefined4 uVar3;\n  \n  bVar1 = false;\n  if ((param_3 != (char *)0x0) && (*param_3 != '\\0')) {\n    bVar1 = true;\n  }\n  if (bVar1) {\n    uVar3 = 0x3d;\n  }\n  else {\n    uVar3 = 0;\n  }\n  if (param_3 == (char *)0x0) {\n    uVar2 = 0;\n  }\n  else {\n    uVar2 = FUN_004eb76d(param_3);\n  }\n  uVar3 = FUN_004eb76d(param_2,param_3,uVar2,uVar3,1,0);\n  FUN_004fb6a9(param_1,param_2,uVar3);\n  return;\n}\n\n
```
