# FUN_004eadb7 — `004eadb7`

| Field | Value |
|-------|-------|
| Entry | `004eadb7` |
| Size | 129 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004eadb7(void);
```

## Note

Role: function at 004eadb7. Size: 129 bytes. Signature: void FUN_004eadb7(void); Callees: DestroyCursor, FUN_004fb5e6, FUN_0051add8, FUN_004fe25f. Strings: none. Decomp: \nvoid FUN_004eadb7(void)\n\n{\n int iVar1;\n undefined4 *puVar2;\n int iVar3;\n \n while (iVar1 = DAT_00870184, DAT_00870184 != 0) {\n do {\n iVar3 = iVar1;\n iVar1 = *(int… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

DestroyCursor, FUN_004fb5e6, FUN_0051add8, FUN_004fe25f

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004eadb7(void)\n\n{\n  int iVar1;\n  undefined4 *puVar2;\n  int iVar3;\n  \n  while (iVar1 = DAT_00870184, DAT_00870184 != 0) {\n    do {\n      iVar3 = iVar1;\n      iVar1 = *(int *)(iVar3 + 4);\n    } while (iVar1 != 0);\n    FUN_0051add8(iVar3);\n  }\n  while (puVar2 = DAT_008700bc, DAT_008700bc != (undefined4 *)0x0) {\n    DAT_008700bc = (undefined4 *)*DAT_008700bc;\n    FUN_004fe25f(puVar2);\n  }\n  if (DAT_00870074 != 0) {\n    FUN_004fb5e6(DAT_00870074);\n    DAT_00870074 = 0;\n  }\n  if (DAT_00870df8 != (HCURSOR)0x0) {\n    DestroyCursor(DAT_00870df8);\n    DAT_00870df8 = (HCURSOR)0x0;\n  }\n  DAT_00577000 = 0xffff;\n  DAT_00870e09 = 0;\n  return;\n}\n\n
```
