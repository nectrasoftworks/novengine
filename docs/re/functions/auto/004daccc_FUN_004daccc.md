# FUN_004daccc — `004daccc`

| Field | Value |
|-------|-------|
| Entry | `004daccc` |
| Size | 52 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004daccc(int param_1,uint param_2,undefined4 param_3);
```

## Note

Role: function at 004daccc. Size: 52 bytes. Signature: int FUN_004daccc(int param_1,uint param_2,undefined4 param_3); Callees: none. Strings: none. Decomp: \nint FUN_004daccc(int param_1,uint param_2,undefined4 param_3)\n\n{\n int iVar1;\n int iVar2;\n \n if ((uint)(*(int *)(param_1 + 4) - *(int *)(param_1 + 8)) < param_2) {\n iVar2… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004daccc(int param_1,uint param_2,undefined4 param_3)\n\n{\n  int iVar1;\n  int iVar2;\n  \n  if ((uint)(*(int *)(param_1 + 4) - *(int *)(param_1 + 8)) < param_2) {\n    iVar2 = -0x1c2a;\n  }\n  else {\n    iVar1 = (**(code **)(param_1 + 0x14))(param_1,param_2,param_3);\n    iVar2 = 0;\n    if (iVar1 != 0) {\n      iVar2 = iVar1;\n    }\n  }\n  return iVar2;\n}\n\n
```
