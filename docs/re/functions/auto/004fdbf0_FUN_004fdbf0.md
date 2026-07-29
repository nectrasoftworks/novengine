# FUN_004fdbf0 — `004fdbf0`

| Field | Value |
|-------|-------|
| Entry | `004fdbf0` |
| Size | 117 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004fdbf0(undefined4 *param_1,int param_2);
```

## Note

Role: function at 004fdbf0. Size: 117 bytes. Signature: void FUN_004fdbf0(undefined4 *param_1,int param_2); Callees: none. Strings: none. Decomp: \nvoid FUN_004fdbf0(undefined4 *param_1,int param_2)\n\n{\n int iVar1;\n int iVar2;\n byte *pbVar3;\n byte *local_14;\n \n pbVar3 = (byte *)*param_1;\n iVar2 = param_1[3];\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004fdbf0(undefined4 *param_1,int param_2)\n\n{\n  int iVar1;\n  int iVar2;\n  byte *pbVar3;\n  byte *local_14;\n  \n  pbVar3 = (byte *)*param_1;\n  iVar2 = param_1[3];\n  iVar1 = param_1[4];\n  if (((pbVar3 != (byte *)0x0) && (iVar2 != 0)) && (iVar1 != 0)) {\n    local_14 = pbVar3;\n    switch(param_1[6]) {\n    case 6:\n    case 7:\n    case 8:\n      do {\n        do {\n          *pbVar3 = *(byte *)(param_2 + (uint)*pbVar3);\n          pbVar3 = pbVar3 + 1;\n          iVar2 = iVar2 + -1;\n        } while (iVar2 != 0);\n        iVar2 = param_1[3];\n        pbVar3 = local_14 + param_1[5];\n        iVar1 = iVar1 + -1;\n        local_14 = pbVar3;\n      } while (iVar1 != 0);\n    }\n  }\n  return;\n}\n\n
```
