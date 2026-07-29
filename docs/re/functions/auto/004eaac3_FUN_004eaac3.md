# FUN_004eaac3 — `004eaac3`

| Field | Value |
|-------|-------|
| Entry | `004eaac3` |
| Size | 715 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004eaac3(void);
```

## Note

Role: function at 004eaac3. Size: 715 bytes. Signature: int FUN_004eaac3(void); Callees: FUN_004db31b, GetLastError, FUN_004eadb7, RegisterClassA, FUN_004d3457, FUN_0051f76c, GetModuleHandleA, LoadIconA, FUN_004d3163, FUN_004da12a, LoadCursorA, FUN_004d34a0, …. Strings: interface_tool | IDI_APPICON | interface_tool_closebox | IDI_APPICON | interface_tool_parent | IDI_APPICON | BUTTON | IMAGE | BORDER | FRAME | POPUP | TEXTBOX. Decomp: \nint FUN_004eaac3(void)\n\n{\n ATOM AVar1;\n int iVar2;\n HMODULE pHVar3;\n int iVar4;\n char *pcVar5;\n WNDCLASSA local_2c;\n \n iVar2 = 0;\n if ((((DAT_00870e09 != '\\0') ||… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004db31b, GetLastError, FUN_004eadb7, RegisterClassA, FUN_004d3457, FUN_0051f76c, GetModuleHandleA, LoadIconA, FUN_004d3163, FUN_004da12a, LoadCursorA, FUN_004d34a0, GetStockObject

## Strings

```
interface_tool | IDI_APPICON | interface_tool_closebox | IDI_APPICON | interface_tool_parent | IDI_APPICON | BUTTON | IMAGE | BORDER | FRAME | POPUP | TEXTBOX
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004eaac3(void)\n\n{\n  ATOM AVar1;\n  int iVar2;\n  HMODULE pHVar3;\n  int iVar4;\n  char *pcVar5;\n  WNDCLASSA local_2c;\n  \n  iVar2 = 0;\n  if ((((DAT_00870e09 != '\\0') || (iVar2 = FUN_004d3163(), iVar2 != 0)) ||\n      (iVar2 = FUN_004da12a(), iVar2 != 0)) || (iVar2 = FUN_004db31b(), iVar2 != 0))\n  goto LAB_004ead7e;\n  FUN_004d3457(&LAB_004ead8e);\n  FUN_004d34a0(FUN_004eadb7);\n  local_2c.lpszClassName = s_interface_tool_00577004;\n  local_2c.hInstance = GetModuleHandleA((LPCSTR)0x0);\n  local_2c.lpfnWndProc = FUN_0051c610;\n  local_2c.hCursor = LoadCursorA((HINSTANCE)0x0,(LPCSTR)0x7f00);\n  pcVar5 = s_IDI_APPICON_00577014;\n  pHVar3 = GetModuleHandleA((LPCSTR)0x0);\n  local_2c.hIcon = LoadIconA(pHVar3,pcVar5);\n  local_2c.lpszMenuName = (LPCSTR)0x0;\n  local_2c.hbrBackground = GetStockObject(2);\n  local_2c.style = 0x200;\n  local_2c.cbClsExtra = 0;\n  local_2c.cbWndExtra = 0;\n  if (DAT_00865b10 == 0) {\n    AVar1 = RegisterClassA(&local_2c);\n    if (AVar1 != 0) {\n      DAT_00865b10 = 1;\n      goto LAB_004eaba3;\n    }\nLAB_004eacad:\n    GetLastError();\n    iVar2 = -0x20d0;\n  }\n  else {\nLAB_004eaba3:\n    local_2c.lpszClassName = s_interface_tool_closebox_00577020;\n    local_2c.hInstance = GetMo
```
