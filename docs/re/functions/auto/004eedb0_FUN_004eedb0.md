# FUN_004eedb0 — `004eedb0`

| Field | Value |
|-------|-------|
| Entry | `004eedb0` |
| Size | 140 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004eedb0(uint param_1);
```

## Note

Role: function at 004eedb0. Size: 140 bytes. Signature: int FUN_004eedb0(uint param_1); Callees: none. Strings: none. Decomp: \nint FUN_004eedb0(uint param_1)\n\n{\n uint *puVar1;\n int *piVar2;\n int iVar3;\n uint uVar4;\n uint uVar5;\n \n iVar3 = -(param_1 & 3);\n if (iVar3 != 0) {\n puVar1 = (uint… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004eedb0(uint param_1)\n\n{\n  uint *puVar1;\n  int *piVar2;\n  int iVar3;\n  uint uVar4;\n  uint uVar5;\n  \n  iVar3 = -(param_1 & 3);\n  if (iVar3 != 0) {\n    puVar1 = (uint *)(param_1 + iVar3);\n    iVar3 = iVar3 + 4;\n    uVar4 = *puVar1 | 0xffffffffU >> ((char)(param_1 & 3) * -8 + 0x20U & 0x1f);\n    uVar5 = uVar4 + 0xfefefeff;\n    if ((uVar5 & (uVar4 ^ 0xffffffff) & 0x80808080) != 0) goto LAB_004eee0c;\n  }\n  do {\n    piVar2 = (int *)(param_1 + iVar3);\n    puVar1 = (uint *)(param_1 + iVar3);\n    iVar3 = iVar3 + 4;\n    uVar5 = *piVar2 + 0xfefefeff;\n  } while ((uVar5 & (*puVar1 ^ 0xffffffff) & 0x80808080) == 0);\nLAB_004eee0c:\n  uVar5 = uVar5 + 0x1010101;\n  if ((uVar5 & 0xff) == 0) {\n    return iVar3 + -4;\n  }\n  if ((uVar5 & 0xff00) == 0) {\n    return iVar3 + -3;\n  }\n  if ((uVar5 & 0xff0000) == 0) {\n    return iVar3 + -2;\n  }\n  return iVar3 + -1;\n}\n\n
```
