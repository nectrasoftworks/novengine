# FUN_004bcbc0 — `004bcbc0`

| Field | Value |
|-------|-------|
| Entry | `004bcbc0` |
| Size | 173 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
LONG FUN_004bcbc0(LPCSTR param_1,int param_2);
```

## Note

Role: function at 004bcbc0. Size: 173 bytes. Signature: LONG FUN_004bcbc0(LPCSTR param_1,int param_2); Callees: SelectObject, FUN_004bc670, DrawTextA. Strings: none. Decomp: \nLONG FUN_004bcbc0(LPCSTR param_1,int param_2)\n\n{\n HGDIOBJ h;\n tagRECT local_14;\n \n if (DAT_00870064 == 0) {\n return 0;\n }\n if ((param_1 != (LPCSTR)0x0) && (*param_1 !=… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

SelectObject, FUN_004bc670, DrawTextA

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nLONG FUN_004bcbc0(LPCSTR param_1,int param_2)\n\n{\n  HGDIOBJ h;\n  tagRECT local_14;\n  \n  if (DAT_00870064 == 0) {\n    return 0;\n  }\n  if ((param_1 != (LPCSTR)0x0) && (*param_1 != '\\0')) {\n    h = (HGDIOBJ)FUN_004bc670((int)*(short *)(DAT_00870064 + 0x48),\n                              (int)*(short *)(DAT_00870064 + 0x4c),\n                              (int)*(short *)(DAT_00870064 + 0x4a));\n    SelectObject(*(HDC *)(DAT_00870064 + 0x2c),h);\n    local_14.right = 0;\n    local_14.bottom = 0;\n    local_14.left = 0;\n    local_14.top = 0;\n    DrawTextA(*(HDC *)(DAT_00870064 + 0x2c),param_1,param_2,&local_14,0x520);\n    return local_14.right;\n  }\n  return 0;\n}\n\n
```
