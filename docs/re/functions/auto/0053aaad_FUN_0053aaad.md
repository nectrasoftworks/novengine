# FUN_0053aaad — `0053aaad`

| Field | Value |
|-------|-------|
| Entry | `0053aaad` |
| Size | 373 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0053aaad(uint *param_1,byte *param_2,int param_3,int param_4);
```

## Note

Role: function at 0053aaad. Size: 373 bytes. Signature: void FUN_0053aaad(uint *param_1,byte *param_2,int param_3,int param_4); Callees: none. Strings: none. Decomp: \nvoid FUN_0053aaad(uint *param_1,byte *param_2,int param_3,int param_4)\n\n{\n byte *pbVar1;\n byte *pbVar2;\n char cVar3;\n byte bVar4;\n uint uVar5;\n uint uVar6;\n byte… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0053aaad(uint *param_1,byte *param_2,int param_3,int param_4)\n\n{\n  byte *pbVar1;\n  byte *pbVar2;\n  char cVar3;\n  byte bVar4;\n  uint uVar5;\n  uint uVar6;\n  byte *pbVar7;\n  \n  uVar5 = *param_1;\n  cVar3 = (char)param_1[2];\n  if (((cVar3 == '\\x02') && (param_3 != 0)) && (*(char *)((int)param_1 + 9) == '\\b')) {\n    pbVar7 = param_2;\n    for (uVar6 = 0; uVar6 < uVar5; uVar6 = uVar6 + 1) {\n      bVar4 = *param_2;\n      pbVar1 = param_2 + 1;\n      pbVar2 = param_2 + 2;\n      param_2 = param_2 + 3;\n      *pbVar7 = *(byte *)(param_3 +\n                         (((int)(uint)*pbVar1 >> 3) << 5 | ((int)(uint)bVar4 >> 3) << 10 |\n                         (int)(uint)*pbVar2 >> 3));\n      pbVar7 = pbVar7 + 1;\n    }\n    *(undefined1 *)(param_1 + 2) = 3;\n    *(undefined1 *)((int)param_1 + 10) = 1;\n    *(undefined1 *)((int)param_1 + 0xb) = *(undefined1 *)((int)param_1 + 9);\n    bVar4 = *(byte *)((int)param_1 + 0xb);\n    if (bVar4 < 8) {\n      uVar5 = bVar4 * uVar5 + 7 >> 3;\n    }\n    else {\n      uVar5 = (bVar4 >> 3) * uVar5;\n    }\n  }\n  else {\n    if (((cVar3 != '\\x06') || (param_3 == 0)) || (*(char *)((int)param_1 + 9) != '\\b')) {\n      if (cVar3 != '\\x03') {\n        return;\n      }\n      i
```
