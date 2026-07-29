# FUN_004dbfcc — `004dbfcc`

| Field | Value |
|-------|-------|
| Entry | `004dbfcc` |
| Size | 157 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dbfcc(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,undefined1 *param_5,undefined4 param_6,uint param_7,uint param_8);
```

## Note

Role: function at 004dbfcc. Size: 157 bytes. Signature: void FUN_004dbfcc(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,undefined1 *param_5,undefined4 param_6,uint param_7,uint param_8); Callees: none. Strings: none. Decomp: \nvoid FUN_004dbfcc(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,undefined1 *param_5\n ,undefined4 param_6,uint param_7,uint param_8)\n\n{\n uint uVar1;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dbfcc(int param_1,int param_2,undefined4 param_3,undefined1 *param_4,undefined1 *param_5\n                 ,undefined4 param_6,uint param_7,uint param_8)\n\n{\n  uint uVar1;\n  undefined1 *puVar2;\n  uint uVar3;\n  undefined1 *puVar4;\n  \n  for (uVar3 = 0; uVar3 < param_7; uVar3 = uVar3 + 1) {\n    puVar2 = param_5;\n    puVar4 = param_4;\n    for (uVar1 = 0; uVar1 < param_8; uVar1 = uVar1 + 1) {\n      *puVar4 = *puVar2;\n      puVar4 = puVar4 + 1;\n      puVar2 = puVar2 + 1;\n    }\n    param_4 = param_4 + *(int *)(param_1 + 0x48);\n    param_5 = param_5 + *(int *)(param_2 + 0x48);\n  }\n  return;\n}\n\n
```
