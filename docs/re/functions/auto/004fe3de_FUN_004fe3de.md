# FUN_004fe3de — `004fe3de`

| Field | Value |
|-------|-------|
| Entry | `004fe3de` |
| Size | 181 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
uint * FUN_004fe3de(uint param_1);
```

## Note

Role: function at 004fe3de. Size: 181 bytes. Signature: uint * FUN_004fe3de(uint param_1); Callees: FUN_004ff774, FUN_005060f4, FUN_004fe356, FUN_00504616, FUN_00506ec0, FUN_004d35ea. Strings: none. Decomp: \nuint * FUN_004fe3de(uint param_1)\n\n{\n int iVar1;\n uint uVar2;\n uint *puVar3;\n uint *puVar4;\n uint uVar5;\n uint *puVar6;\n \n puVar4 = (uint *)0x0;\n FUN_004d35ea();\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004ff774, FUN_005060f4, FUN_004fe356, FUN_00504616, FUN_00506ec0, FUN_004d35ea

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nuint * FUN_004fe3de(uint param_1)\n\n{\n  int iVar1;\n  uint uVar2;\n  uint *puVar3;\n  uint *puVar4;\n  uint uVar5;\n  uint *puVar6;\n  \n  puVar4 = (uint *)0x0;\n  FUN_004d35ea();\n  FUN_005060f4();\n  FUN_00504616();\n  iVar1 = FUN_004ff774(0);\n  puVar3 = DAT_008676f0;\n  if (iVar1 == 0) {\n    while( true ) {\n      if ((puVar3 == (uint *)0x0) && (iVar1 = FUN_004fe356(0), puVar3 = DAT_008676f0, iVar1 != 0)) {\n        return (uint *)0x0;\n      }\n      uVar5 = 0;\n      while ((uVar5 < *puVar3 && (*(char *)((int)puVar3 + uVar5 * 0x14 + 0x1d) != '\\0'))) {\n        uVar5 = uVar5 + 1;\n      }\n      if (uVar5 < *puVar3) break;\n      puVar3 = (uint *)puVar3[3];\n    }\n    puVar6 = puVar3 + uVar5 * 5 + 4;\n    uVar2 = param_1;\n    if (param_1 == 0) {\n      uVar2 = 1;\n    }\n    uVar2 = FUN_00506ec0(uVar2);\n    *puVar6 = uVar2;\n    if (*puVar6 != 0) {\n      puVar3[uVar5 * 5 + 6] = param_1;\n      *(undefined1 *)(puVar3 + uVar5 * 5 + 7) = 0;\n      *(undefined1 *)((int)puVar3 + uVar5 * 0x14 + 0x1d) = 1;\n      puVar4 = puVar6;\n    }\n  }\n  return puVar4;\n}\n\n
```
