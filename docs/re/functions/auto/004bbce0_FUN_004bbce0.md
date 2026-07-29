# FUN_004bbce0 — `004bbce0`

| Field | Value |
|-------|-------|
| Entry | `004bbce0` |
| Size | 53 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
void FUN_004bbce0(undefined4 param_1,undefined4 param_2);
```

## Note

Role: function at 004bbce0. Size: 53 bytes. Signature: void FUN_004bbce0(undefined4 param_1,undefined4 param_2); Callees: FUN_004fc170, FUN_008721c2. Strings: none. Decomp: \nvoid FUN_004bbce0(undefined4 param_1,undefined4 param_2)\n\n{\n undefined1 local_100 [256];\n \n FUN_008721c2(local_100,param_1,0);\n FUN_004fc170(param_2,local_100);\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004fc170, FUN_008721c2

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nvoid FUN_004bbce0(undefined4 param_1,undefined4 param_2)\n\n{\n  undefined1 local_100 [256];\n  \n  FUN_008721c2(local_100,param_1,0);\n  FUN_004fc170(param_2,local_100);\n  return;\n}\n\n
```
