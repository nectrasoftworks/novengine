# FUN_004aa2da — `004aa2da`

| Field | Value |
|-------|-------|
| Entry | `004aa2da` |
| Size | 23 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004aa2da(void);
```

## Note

Role: function at 004aa2da. Size: 23 bytes. Signature: undefined4 FUN_004aa2da(void); Callees: FUN_00872500. Strings: none. Decomp: \nundefined4 FUN_004aa2da(void)\n\n{\n ushort uVar1;\n undefined4 uVar2;\n int iVar3;\n char in_SF;\n char in_OF;\n undefined4 in_stack_00000010;\n undefined4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_00872500

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 FUN_004aa2da(void)\n\n{\n  ushort uVar1;\n  undefined4 uVar2;\n  int iVar3;\n  char in_SF;\n  char in_OF;\n  undefined4 in_stack_00000010;\n  undefined4 in_stack_00000020;\n  short sStack00000024;\n  short in_stack_00000028;\n  int in_stack_0000002c;\n  \n  if ((in_OF != in_SF) && (-1 < sStack00000024)) {\n    uVar2 = FUN_00872500();\n    return uVar2;\n  }\n  do {\n    uVar1 = sStack00000024 + DAT_007dcf8e;\n    _sStack00000024 = (uint)uVar1;\n    iVar3 = (int)in_stack_00000010._2_2_;\n    if (iVar3 + in_stack_0000002c < (int)(short)uVar1) {\n      do {\n        in_stack_00000028 = in_stack_00000028 + DAT_007dcf8e;\n        if (in_stack_00000020._2_2_ + in_stack_0000002c < (int)in_stack_00000028) {\n          return CONCAT31((int3)(char)((ushort)in_stack_00000028 >> 8),1);\n        }\n        _sStack00000024 = iVar3 - in_stack_0000002c;\n      } while (iVar3 + in_stack_0000002c < (int)sStack00000024);\n    }\n  } while (in_stack_00000028 < 0);\n  uVar2 = FUN_008724e0();\n  return uVar2;\n}\n\n
```
