# FUN_0054eedd — `0054eedd`

| Field | Value |
|-------|-------|
| Entry | `0054eedd` |
| Size | 53 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_0054eedd(int param_1);
```

## Note

Role: function at 0054eedd. Size: 53 bytes. Signature: void FUN_0054eedd(int param_1); Callees: FUN_0054f083. Strings: none. Decomp: \nvoid FUN_0054eedd(int param_1)\n\n{\n undefined4 *puVar1;\n \n puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x1c);\n *(undefined4 **)(param_1 +… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0054f083

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_0054eedd(int param_1)\n\n{\n  undefined4 *puVar1;\n  \n  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x1c);\n  *(undefined4 **)(param_1 + 0x174) = puVar1;\n  *puVar1 = &LAB_0054ef35;\n  puVar1[1] = &LAB_0054ef12;\n  *(undefined1 *)(puVar1 + 2) = 0;\n  FUN_0054f083(param_1);\n  return;\n}\n\n
```
