# FUN_004fcac0 — `004fcac0`

| Field | Value |
|-------|-------|
| Entry | `004fcac0` |
| Size | 312 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
byte * FUN_004fcac0(byte *param_1,byte *param_2,int *param_3,undefined4 param_4);
```

## Note

Role: function at 004fcac0. Size: 312 bytes. Signature: byte * FUN_004fcac0(byte *param_1,byte *param_2,int *param_3,undefined4 param_4); Callees: none. Strings: none. Decomp: \nbyte * FUN_004fcac0(byte *param_1,byte *param_2,int *param_3,undefined4 param_4)\n\n{\n byte bVar1;\n byte *pbVar2;\n int iVar3;\n \n iVar3 = *param_3;\n if (iVar3 != 0) {\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nbyte * FUN_004fcac0(byte *param_1,byte *param_2,int *param_3,undefined4 param_4)\n\n{\n  byte bVar1;\n  byte *pbVar2;\n  int iVar3;\n  \n  iVar3 = *param_3;\n  if (iVar3 != 0) {\n    switch(param_4) {\n    case 1:\n      *param_3 = iVar3 * 8;\n      pbVar2 = param_1;\n      do {\n        bVar1 = *param_2;\n        param_2 = param_2 + 1;\n        *pbVar2 = bVar1 >> 7;\n        pbVar2[1] = bVar1 >> 6 & 1;\n        pbVar2[2] = bVar1 >> 5 & 1;\n        pbVar2[3] = bVar1 >> 4 & 1;\n        pbVar2[4] = bVar1 >> 3 & 1;\n        pbVar2[5] = bVar1 >> 2 & 1;\n        pbVar2[6] = bVar1 >> 1 & 1;\n        pbVar2[7] = bVar1 & 1;\n        pbVar2 = pbVar2 + 8;\n        iVar3 = iVar3 + -1;\n      } while (iVar3 != 0);\n      break;\n    case 2:\n      *param_3 = iVar3 * 4;\n      pbVar2 = param_1;\n      do {\n        bVar1 = *param_2;\n        param_2 = param_2 + 1;\n        *pbVar2 = bVar1 >> 6;\n        pbVar2[1] = bVar1 >> 4 & 3;\n        pbVar2[2] = bVar1 >> 2 & 3;\n        pbVar2[3] = bVar1 & 3;\n        pbVar2 = pbVar2 + 4;\n        iVar3 = iVar3 + -1;\n      } while (iVar3 != 0);\n      break;\n    case 4:\n      *param_3 = iVar3 * 2;\n      pbVar2 = param_1;\n      do {\n        bVar1 = *param_2;\n        param_2 = param_2 + 1;\n
```
