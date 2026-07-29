# FUN_004dbce3 — `004dbce3`

| Field | Value |
|-------|-------|
| Entry | `004dbce3` |
| Size | 48 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004dbce3(undefined4 param_1,undefined4 param_2);
```

## Note

Role: function at 004dbce3. Size: 48 bytes. Signature: void FUN_004dbce3(undefined4 param_1,undefined4 param_2); Callees: FUN_00512411, FUN_004db826, FUN_004db81b. Strings: none. Decomp: \nvoid FUN_004dbce3(undefined4 param_1,undefined4 param_2)\n\n{\n int iVar1;\n \n iVar1 = FUN_004db81b(param_1);\n FUN_004db826(param_2);\n *(uint *)(iVar1 + 0x14) = *(uint… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_00512411, FUN_004db826, FUN_004db81b

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004dbce3(undefined4 param_1,undefined4 param_2)\n\n{\n  int iVar1;\n  \n  iVar1 = FUN_004db81b(param_1);\n  FUN_004db826(param_2);\n  *(uint *)(iVar1 + 0x14) = *(uint *)(iVar1 + 0x14) | 0x20;\n  FUN_00512411(param_1,param_2);\n  return;\n}\n\n
```
