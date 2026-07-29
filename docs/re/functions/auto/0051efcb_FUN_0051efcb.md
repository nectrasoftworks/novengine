# FUN_0051efcb — `0051efcb`

| Field | Value |
|-------|-------|
| Entry | `0051efcb` |
| Size | 184 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0051efcb(int param_1,undefined4 param_2);
```

## Note

Role: function at 0051efcb. Size: 184 bytes. Signature: int FUN_0051efcb(int param_1,undefined4 param_2); Callees: FUN_004eba1b, FUN_004fbd31, FUN_004eb866. Strings: none. Decomp: \nint FUN_0051efcb(int param_1,undefined4 param_2)\n\n{\n char *pcVar1;\n int iVar2;\n int iVar3;\n undefined4 *puVar4;\n undefined1 local_20c [256];\n undefined1 local_10c… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004eba1b, FUN_004fbd31, FUN_004eb866

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0051efcb(int param_1,undefined4 param_2)\n\n{\n  char *pcVar1;\n  int iVar2;\n  int iVar3;\n  undefined4 *puVar4;\n  undefined1 local_20c [256];\n  undefined1 local_10c [256];\n  \n  iVar3 = 0;\n  FUN_004eba1b(local_20c,param_2,0x100);\n  for (puVar4 = *(undefined4 **)(*(int *)(param_1 + 0x168) + 4); puVar4 != (undefined4 *)0x0;\n      puVar4 = (undefined4 *)*puVar4) {\n    pcVar1 = (char *)FUN_004fbd31(*(undefined4 *)(puVar4[3] + 0x10),&DAT_0057ba8c,0);\n    if ((pcVar1 != (char *)0x0) && (*pcVar1 != '\\0')) {\n      FUN_004eba1b(local_10c,pcVar1,0x100);\n      iVar2 = FUN_004eb866(local_20c,local_10c);\n      if (iVar2 == 0) break;\n    }\n    iVar3 = iVar3 + 1;\n  }\n  if (puVar4 == (undefined4 *)0x0) {\n    iVar3 = -1;\n  }\n  return iVar3;\n}\n\n
```
