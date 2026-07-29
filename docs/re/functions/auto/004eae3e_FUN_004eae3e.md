# FUN_004eae3e — `004eae3e`

| Field | Value |
|-------|-------|
| Entry | `004eae3e` |
| Size | 1937 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
char FUN_004eae3e(HWND param_1,int param_2,int param_3,HDC param_4,uint param_5,undefined4 *param_6);
```

## Note

Role: function at 004eae3e. Size: 1937 bytes. Signature: char FUN_004eae3e(HWND param_1,int param_2,int param_3,HDC param_4,uint param_5,undefined4 *param_6); Callees: FUN_0052451e, FUN_0051add8, FUN_0051b248, FUN_0051b60a, DeleteObject, FUN_0051bf40, BeginPaint, GetDC, FUN_004fe2b0, EndPaint, IsWindowVisible, ReleaseDC, …. Strings: none. Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0052451e, FUN_0051add8, FUN_0051b248, FUN_0051b60a, DeleteObject, FUN_0051bf40, BeginPaint, GetDC, FUN_004fe2b0, EndPaint, IsWindowVisible, ReleaseDC, FUN_0051b7fc, GetLastError, FUN_0051b549, SetTextColor, FUN_0050fd00, FillRect, FUN_004eb5d4, GetTextColor, GetBkColor, FUN_0051b520, CreateSolidBrush, FUN_0051b1b1

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\n/* WARNING: Removing unreachable block (ram,0x004eb589) */\n\nchar FUN_004eae3e(HWND param_1,int param_2,int param_3,HDC param_4,uint param_5,undefined4 *param_6)\n\n{\n  char cVar1;\n  BOOL BVar2;\n  COLORREF CVar3;\n  undefined1 *puVar4;\n  HBRUSH pHVar5;\n  int iVar6;\n  uint uVar7;\n  undefined4 *puVar8;\n  int iVar9;\n  char *pcVar10;\n  HDC pHVar11;\n  HDC local_4e0;\n  int local_4dc;\n  char local_4d8 [1036];\n  tagPAINTSTRUCT local_cc;\n  undefined1 local_8c [24];\n  undefined1 local_74 [15];\n  char local_65;\n  tagRECT local_64;\n  undefined1 local_54 [26];\n  short local_3a;\n  tagRECT tStack_38;\n  undefined1 local_28 [4];\n  undefined1 local_24 [4];\n  uint local_20;\n  undefined1 local_1c [12];\n  \n  puVar8 = &DAT_00865f28;\n  pcVar10 = local_4d8;\n  for (iVar6 = 0x103; iVar6 != 0; iVar6 = iVar6 + -1) {\n    *(undefined4 *)pcVar10 = *puVar8;\n    puVar8 = puVar8 + 1;\n    pcVar10 = pcVar10 + 4;\n  }\n  iVar6 = 0;\n  pHVar11 = (HDC)0x0;\n  local_4e0 = (HDC)0x0;\n  local_4dc = 0;\n  *param_6 = 0;\n  if (((param_1 != (HWND)0x0) && (iVar6 = FUN_0051af7d(param_1), param_2 == 0)) &&\n     (local_4e0 = GetDC(param_1), local_4e0 == (HDC)0x0)) {\nLAB_004eb0d0:\n    GetLastError();\n    goto LAB_004eb585;\n  }\n  if ((iVar6
```
