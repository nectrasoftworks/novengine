# FUN_004fa0ad — `004fa0ad`

| Field | Value |
|-------|-------|
| Entry | `004fa0ad` |
| Size | 156 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004fa0ad(undefined4 *param_1,char param_2);
```

## Note

Role: function at 004fa0ad. Size: 156 bytes. Signature: int FUN_004fa0ad(undefined4 *param_1,char param_2); Callees: FUN_004fe3de, FUN_0052c842, FUN_0052c7b7, FUN_004f9ed5, FUN_004fe5b8, FUN_004fe5cd, FUN_0052c753, FUN_0052c6e5, FUN_004f9fb9. Strings: none. Decomp: \nint FUN_004fa0ad(undefined4 *param_1,char param_2)\n\n{\n undefined4 uVar1;\n undefined4 *puVar2;\n int iVar3;\n \n uVar1 = FUN_004fe5b8(param_1);\n uVar1 =… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fe3de, FUN_0052c842, FUN_0052c7b7, FUN_004f9ed5, FUN_004fe5b8, FUN_004fe5cd, FUN_0052c753, FUN_0052c6e5, FUN_004f9fb9

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004fa0ad(undefined4 *param_1,char param_2)\n\n{\n  undefined4 uVar1;\n  undefined4 *puVar2;\n  int iVar3;\n  \n  uVar1 = FUN_004fe5b8(param_1);\n  uVar1 = FUN_0052c753(*param_1,uVar1);\n  puVar2 = (undefined4 *)FUN_004fe3de(uVar1);\n  if (puVar2 == (undefined4 *)0x0) {\n    iVar3 = -0x1b5c;\n  }\n  else {\n    FUN_0052c842(*puVar2,*param_1,uVar1,0xffffffff,0);\n    if (param_2 == '\\0') {\n      iVar3 = FUN_004f9fb9(puVar2);\n    }\n    else {\n      iVar3 = FUN_004f9ed5(puVar2);\n    }\n    if (iVar3 == 0) {\n      uVar1 = FUN_004fe5b8(puVar2);\n      uVar1 = FUN_0052c6e5(*puVar2,uVar1);\n      iVar3 = FUN_004fe5cd(param_1,uVar1);\n      if (iVar3 == 0) {\n        FUN_0052c7b7(*param_1,*puVar2,uVar1,0xffffffff,0);\n        iVar3 = 0;\n      }\n    }\n  }\n  return iVar3;\n}\n\n
```
