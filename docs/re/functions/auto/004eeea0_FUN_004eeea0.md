# FUN_004eeea0 — `004eeea0`

| Field | Value |
|-------|-------|
| Entry | `004eeea0` |
| Size | 124 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 * FUN_004eeea0(undefined4 *param_1,undefined4 *param_2,uint param_3);
```

## Note

Role: function at 004eeea0. Size: 124 bytes. Signature: undefined4 * FUN_004eeea0(undefined4 *param_1,undefined4 *param_2,uint param_3); Callees: none. Strings: none. Decomp: \nundefined4 * FUN_004eeea0(undefined4 *param_1,undefined4 *param_2,uint param_3)\n\n{\n uint uVar1;\n undefined4 *puVar2;\n undefined1 *puVar3;\n undefined4 *puVar4;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nundefined4 * FUN_004eeea0(undefined4 *param_1,undefined4 *param_2,uint param_3)\n\n{\n  uint uVar1;\n  undefined4 *puVar2;\n  undefined1 *puVar3;\n  undefined4 *puVar4;\n  undefined1 *puVar5;\n  \n  if (param_2 < param_1) {\n    puVar3 = (undefined1 *)((int)param_2 + (param_3 - 1));\n    puVar5 = (undefined1 *)((int)param_1 + (param_3 - 1));\n    uVar1 = param_3;\n    if (0xf < (int)param_3) {\n      uVar1 = (uint)(puVar5 + -3) & 3;\n      if (uVar1 != 0) {\n        param_3 = param_3 - uVar1;\n        for (; uVar1 != 0; uVar1 = uVar1 - 1) {\n          *puVar5 = *puVar3;\n          puVar3 = puVar3 + -1;\n          puVar5 = puVar5 + -1;\n        }\n      }\n      uVar1 = param_3 & 3;\n      puVar2 = (undefined4 *)(puVar3 + -3);\n      puVar4 = (undefined4 *)(puVar5 + -3);\n      for (param_3 = param_3 >> 2; param_3 != 0; param_3 = param_3 - 1) {\n        *puVar4 = *puVar2;\n        puVar2 = puVar2 + -1;\n        puVar4 = puVar4 + -1;\n      }\n      if (uVar1 == 0) {\n        return param_1;\n      }\n      puVar3 = (undefined1 *)((int)puVar2 + 3);\n      puVar5 = (undefined1 *)((int)puVar4 + 3);\n    }\n    for (; uVar1 != 0; uVar1 = uVar1 - 1) {\n      *puVar5 = *puVar3;\n      puVar3 = puVar3 + -1;\n      puVar5 = puVa
```
