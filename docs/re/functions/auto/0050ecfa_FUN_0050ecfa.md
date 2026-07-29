# FUN_0050ecfa — `0050ecfa`

| Field | Value |
|-------|-------|
| Entry | `0050ecfa` |
| Size | 318 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
DWORD FUN_0050ecfa(undefined4 param_1,int param_2,int param_3,int param_4);
```

## Note

Role: function at 0050ecfa. Size: 318 bytes. Signature: DWORD FUN_0050ecfa(undefined4 param_1,int param_2,int param_3,int param_4); Callees: GetStockObject, CreateSolidBrush, GetTextColor, SelectObject, CreateBitmap, CreatePatternBrush, FUN_0051a307, SetTextColor, DeleteObject, FUN_004db810, SetBkColor, GetLastError. Strings: none. Decomp: \nDWORD FUN_0050ecfa(undefined4 param_1,int param_2,int param_3,int param_4)\n\n{\n int iVar1;\n COLORREF CVar2;\n undefined *color;\n HBRUSH h;\n HGDIOBJ ho;\n DWORD DVar3;\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

GetStockObject, CreateSolidBrush, GetTextColor, SelectObject, CreateBitmap, CreatePatternBrush, FUN_0051a307, SetTextColor, DeleteObject, FUN_004db810, SetBkColor, GetLastError

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nDWORD FUN_0050ecfa(undefined4 param_1,int param_2,int param_3,int param_4)\n\n{\n  int iVar1;\n  COLORREF CVar2;\n  undefined *color;\n  HBRUSH h;\n  HGDIOBJ ho;\n  DWORD DVar3;\n  HBITMAP hbm;\n  int i;\n  \n  iVar1 = FUN_004db810(param_1);\n  DVar3 = 0;\n  hbm = (HBITMAP)0x0;\n  if (param_2 == 0) {\nLAB_0050ed34:\n    if (param_3 != 0) {\n      CVar2 = FUN_0051a307(param_3);\n      CVar2 = SetBkColor(*(HDC *)(iVar1 + 0xc),CVar2);\n      if (CVar2 == 0xffffffff) goto LAB_0050edea;\n    }\n    if (param_4 != 0) {\n      *(int *)(iVar1 + 0x1c) = param_4;\n    }\n    if (*(undefined **)(iVar1 + 0x1c) == &DAT_00576d78) {\n      color = (undefined *)GetTextColor(*(HDC *)(iVar1 + 0xc));\n      if (color == (undefined *)0x0) {\n        i = 4;\n      }\n      else if ((color == &DAT_007f7f7f) || (color == (undefined *)0x808080)) {\n        i = 2;\n      }\n      else {\n        if (color != (undefined *)0xffffff) {\n          if ((color != (undefined *)0xffffffff) &&\n             (h = CreateSolidBrush((COLORREF)color), h != (HBRUSH)0x0)) goto LAB_0050edf9;\n          goto LAB_0050edea;\n        }\n        i = 0;\n      }\n      h = GetStockObject(i);\n    }\n    else {\n      hbm = CreateBitmap(8,8,1,1,*(undefined **)(iVar1 + 0x1
```
