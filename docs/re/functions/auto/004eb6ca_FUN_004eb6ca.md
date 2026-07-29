# FUN_004eb6ca — `004eb6ca`

| Field | Value |
|-------|-------|
| Entry | `004eb6ca` |
| Size | 163 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
HINSTANCE FUN_004eb6ca(undefined4 param_1);
```

## Note

Role: function at 004eb6ca. Size: 163 bytes. Signature: HINSTANCE FUN_004eb6ca(undefined4 param_1); Callees: MessageBeep, ShellExecuteA, FUN_004eb76d, FUN_004fe501, FUN_004eb5d4, FUN_004d361f, FUN_0052682e, FUN_004fe7c3, FUN_004fe64b. Strings: none. Decomp: \nHINSTANCE FUN_004eb6ca(undefined4 param_1)\n\n{\n undefined4 uVar1;\n undefined4 *puVar2;\n HINSTANCE pHVar3;\n HWND hwnd;\n HINSTANCE pHVar4;\n LPCSTR lpOperation;\n LPCSTR… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

MessageBeep, ShellExecuteA, FUN_004eb76d, FUN_004fe501, FUN_004eb5d4, FUN_004d361f, FUN_0052682e, FUN_004fe7c3, FUN_004fe64b

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nHINSTANCE FUN_004eb6ca(undefined4 param_1)\n\n{\n  undefined4 uVar1;\n  undefined4 *puVar2;\n  HINSTANCE pHVar3;\n  HWND hwnd;\n  HINSTANCE pHVar4;\n  LPCSTR lpOperation;\n  LPCSTR lpFile;\n  LPCSTR lpParameters;\n  LPCSTR lpDirectory;\n  INT nShowCmd;\n  \n  uVar1 = FUN_004eb76d(param_1);\n  puVar2 = (undefined4 *)FUN_004fe501(param_1,uVar1);\n  if (puVar2 == (undefined4 *)0x0) {\n    pHVar3 = (HINSTANCE)0xffffe4a4;\n  }\n  else {\n    pHVar3 = (HINSTANCE)FUN_0052682e(puVar2,0,1,1,0);\n    if ((pHVar3 == (HINSTANCE)0x0) &&\n       (pHVar3 = (HINSTANCE)FUN_004fe7c3(puVar2,&DAT_005771a8,1), pHVar3 == (HINSTANCE)0x0)) {\n      FUN_004fe64b(puVar2,1);\n      lpFile = (LPCSTR)*puVar2;\n      FUN_004eb5d4(0x7f02);\n      nShowCmd = 1;\n      lpDirectory = (LPCSTR)0x0;\n      lpParameters = (LPCSTR)0x0;\n      lpOperation = &DAT_005771ac;\n      hwnd = (HWND)FUN_004d361f();\n      pHVar4 = ShellExecuteA(hwnd,lpOperation,lpFile,lpParameters,lpDirectory,nShowCmd);\n      pHVar3 = (HINSTANCE)0x0;\n      if (pHVar4 < (HINSTANCE)0x21) {\n        pHVar3 = pHVar4;\n      }\n    }\n  }\n  if (pHVar3 != (HINSTANCE)0x0) {\n    MessageBeep(0);\n  }\n  return pHVar3;\n}\n\n
```
