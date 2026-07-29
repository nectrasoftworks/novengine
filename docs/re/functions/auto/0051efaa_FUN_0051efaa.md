# FUN_0051efaa — `0051efaa`

| Field | Value |
|-------|-------|
| Entry | `0051efaa` |
| Size | 33 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0051efaa(int param_1);
```

## Note

Role: function at 0051efaa. Size: 33 bytes. Signature: int FUN_0051efaa(int param_1); Callees: none. Strings: none. Decomp: \nint FUN_0051efaa(int param_1)\n\n{\n int iVar1;\n undefined4 *puVar2;\n \n iVar1 = 0;\n for (puVar2 = *(undefined4 **)(*(int *)(param_1 + 0x168) + 4); puVar2 != (undefined4… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0051efaa(int param_1)\n\n{\n  int iVar1;\n  undefined4 *puVar2;\n  \n  iVar1 = 0;\n  for (puVar2 = *(undefined4 **)(*(int *)(param_1 + 0x168) + 4); puVar2 != (undefined4 *)0x0;\n      puVar2 = (undefined4 *)*puVar2) {\n    iVar1 = iVar1 + 1;\n  }\n  return iVar1;\n}\n\n
```
