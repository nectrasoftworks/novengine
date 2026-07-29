# FUN_004dad5f — `004dad5f`

| Field | Value |
|-------|-------|
| Entry | `004dad5f` |
| Size | 44 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004dad5f(int param_1,undefined4 param_2);
```

## Note

Role: function at 004dad5f. Size: 44 bytes. Signature: int FUN_004dad5f(int param_1,undefined4 param_2); Callees: none. Strings: none. Decomp: \nint FUN_004dad5f(int param_1,undefined4 param_2)\n\n{\n int iVar1;\n int iVar2;\n \n if (*(uint *)(param_1 + 4) < *(uint *)(param_1 + 8)) {\n iVar2 = -0x1c2a;\n }\n else {\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004dad5f(int param_1,undefined4 param_2)\n\n{\n  int iVar1;\n  int iVar2;\n  \n  if (*(uint *)(param_1 + 4) < *(uint *)(param_1 + 8)) {\n    iVar2 = -0x1c2a;\n  }\n  else {\n    iVar1 = (**(code **)(param_1 + 0x28))(param_1,param_2);\n    iVar2 = 0;\n    if (iVar1 != 0) {\n      iVar2 = iVar1;\n    }\n  }\n  return iVar2;\n}\n\n
```
