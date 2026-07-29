# FUN_004ecbd0 — `004ecbd0`

| Field | Value |
|-------|-------|
| Entry | `004ecbd0` |
| Size | 5846 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
undefined4 FUN_004ecbd0(int param_1,int param_2,uint param_3,uint param_4);
```

## Note

Role: function at 004ecbd0. Size: 5846 bytes. Signature: undefined4 FUN_004ecbd0(int param_1,int param_2,uint param_3,uint param_4); Callees: GetProcAddress, SystemParametersInfoA, SelectObject, CreateDIBSection, FUN_00503dd0, DeleteDC, FUN_004d86d0, FUN_004ec480, SetPixel, FUN_004ee5a0, GetDC, FUN_004d7ba0, …. Strings: Couldn't create the direct draw instance for device #%d; | Couldn't set display mode %dx%dx%d at %d hertz; | Couldn't get attached surface on the front buffe…. Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

GetProcAddress, SystemParametersInfoA, SelectObject, CreateDIBSection, FUN_00503dd0, DeleteDC, FUN_004d86d0, FUN_004ec480, SetPixel, FUN_004ee5a0, GetDC, FUN_004d7ba0, ReleaseDC, CreateCompatibleDC, GetWindowLongA, SetWindowLongA, FUN_004ec990, SetWindowPos, LoadLibraryA, AdjustWindowRectEx, CreatePalette, GetPixel, GetWindowRect, FUN_00503e80

## Strings

```
Couldn't create the direct draw instance for device #%d
 | Couldn't set display mode %dx%dx%d at %d hertz
 | Couldn't get attached surface on the front buffer
 | DDRAW.DLL | DirectDrawCreate | DirectDrawEnumerate | DirectDrawEnumerateExA | DDRAW.DLL | DirectDrawCreate | DirectDrawEnumerate | DirectDrawEnumerateExA | Device number #%d is too high

```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */\n\nundefined4 FUN_004ecbd0(int param_1,int param_2,uint param_3,uint param_4)\n\n{\n  bool bVar1;\n  int *piVar2;\n  undefined4 *puVar3;\n  uint uVar4;\n  int iVar5;\n  HDC hdc;\n  BYTE *pBVar6;\n  DWORD dwExStyle;\n  HMENU pHVar7;\n  HDC hdc_00;\n  COLORREF CVar8;\n  undefined4 *puVar9;\n  uint uVar10;\n  uint uVar11;\n  uint unaff_ESI;\n  PALETTEENTRY *pPVar12;\n  int *piVar13;\n  ushort *puVar14;\n  tagRECT local_988 [2];\n  int iStack_95c;\n  LOGPALETTE aLStack_928 [3];\n  uint local_90c;\n  LONG *local_908;\n  int local_904;\n  int local_900;\n  undefined4 uStack_53c;\n  int iStack_524;\n  HDC apHStack_520 [8];\n  undefined4 uStack_500;\n  uint local_4f0;\n  PALETTEENTRY *local_4ec;\n  BITMAPINFO BStack_4e8;\n  undefined4 local_4bc;\n  undefined4 local_4b8;\n  undefined1 auStack_4b4 [988];\n  undefined1 auStack_d8 [24];\n  undefined4 uStack_c0;\n  undefined4 uStack_b4;\n  undefined4 uStack_b0;\n  int iStack_ac;\n  undefined4 uStack_a8;\n  undefined4 uStack_a4;\n  undefined4 uStack_a0;\n  undefined4 uStack_90;\n  int iStack_4c;\n  int iStack_48;\n  uint uStack_40;\n  uint uStack_3c;\n  int iStack_30;\n  int iStack_2c;\n  undefined4 uStack_24;\n  ta
```
