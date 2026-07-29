# FUN_0050eeed — `0050eeed`

| Field | Value |
|-------|-------|
| Entry | `0050eeed` |
| Size | 422 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
DWORD FUN_0050eeed(undefined4 param_1,int param_2,int param_3,int param_4,int param_5);
```

## Note

Role: function at 0050eeed. Size: 422 bytes. Signature: DWORD FUN_0050eeed(undefined4 param_1,int param_2,int param_3,int param_4,int param_5); Callees: GetTextColor, CreatePen, SelectObject, CreateBitmap, CreatePatternBrush, FUN_0051a307, SetTextColor, DeleteObject, FUN_004db810, SetBkColor, GetLastError. Strings: none. Decomp: \nDWORD FUN_0050eeed(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)\n\n{\n int iVar1;\n COLORREF CVar2;\n HPEN pHVar3;\n HBRUSH h;\n DWORD DVar4;\n HGDIOBJ… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

GetTextColor, CreatePen, SelectObject, CreateBitmap, CreatePatternBrush, FUN_0051a307, SetTextColor, DeleteObject, FUN_004db810, SetBkColor, GetLastError

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nDWORD FUN_0050eeed(undefined4 param_1,int param_2,int param_3,int param_4,int param_5)\n\n{\n  int iVar1;\n  COLORREF CVar2;\n  HPEN pHVar3;\n  HBRUSH h;\n  DWORD DVar4;\n  HGDIOBJ ho;\n  HGDIOBJ ho_00;\n  HBITMAP local_14;\n  \n  iVar1 = FUN_004db810(param_1);\n  DVar4 = 0;\n  ho = (HGDIOBJ)0x0;\n  ho_00 = (HGDIOBJ)0x0;\n  local_14 = (HBITMAP)0x0;\n  if (param_5 != -1) {\n    *(int *)(iVar1 + 0x24) = param_5;\n  }\n  if (param_2 == 0) {\nLAB_0050ef40:\n    if (param_3 != 0) {\n      CVar2 = FUN_0051a307(param_3);\n      CVar2 = SetBkColor(*(HDC *)(iVar1 + 0xc),CVar2);\n      if (CVar2 == 0xffffffff) goto LAB_0050f02f;\n    }\n    if (param_4 != 0) {\n      *(int *)(iVar1 + 0x20) = param_4;\n    }\n    if ((*(undefined **)(iVar1 + 0x20) == (undefined *)0x0) ||\n       (*(undefined **)(iVar1 + 0x20) == &DAT_00576d78)) {\n      CVar2 = GetTextColor(*(HDC *)(iVar1 + 0xc));\n      pHVar3 = CreatePen(0,*(int *)(iVar1 + 0x24),CVar2);\n      ho = (HGDIOBJ)0x0;\n      if (pHVar3 != (HPEN)0x0) {\n        ho = SelectObject(*(HDC *)(iVar1 + 0xc),pHVar3);\n        if (ho == (HGDIOBJ)0x0) {\n          DVar4 = GetLastError();\n        }\n        if (*(char *)(iVar1 + 0x17) == '\\0') {\n          ho = (HGDIOBJ)0x0;\n          *(undefined
```
