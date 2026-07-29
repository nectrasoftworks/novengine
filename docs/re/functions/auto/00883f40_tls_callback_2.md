# tls_callback_2 — `00883f40`

| Field | Value |
|-------|-------|
| Entry | `00883f40` |
| Size | 509 bytes |
| Status | `skip:runtime` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
BOOL tls_callback_2(undefined4 param_1,int param_2,int param_3);
```

## Note

PE bootstrap/TLS (tls_callback_2); not engine simulation logic.

## Callees

FUN_008831f0, CloseHandle, FUN_00883c60, FUN_00883640, FUN_008838a0, TlsGetValue, TlsSetValue, FUN_00887110

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nBOOL tls_callback_2(undefined4 param_1,int param_2,int param_3)\n\n{\n  HANDLE hObject;\n  undefined4 *puVar1;\n  BOOL BVar2;\n  int iVar3;\n  int in_stack_ffffffe8;\n  \n  if (param_2 == 0) {\n    if (param_3 != 0) {\n      return 0;\n    }\n    if (DAT_00bec22c != 0) {\n      iVar3 = DAT_00bec22c;\n      if (DAT_00bec224 != (code *)0x0) {\n        iVar3 = (*DAT_00bec224)(DAT_00bec22c);\n      }\n      DAT_00bec22c = 0;\n      return iVar3;\n    }\n    return 0;\n  }\n  if (param_2 == 1) {\n    if (DAT_00bec228 == (code *)0x0) {\n      DAT_00bec22c = 0;\n      return 0;\n    }\n    DAT_00bec22c = (*DAT_00bec228)(1,&LAB_008833a0);\n    return DAT_00bec22c;\n  }\n  if (param_2 != 3) {\n    return param_2;\n  }\n  if (DAT_0088c084 == 0xffffffff) {\n    return -1;\n  }\n  puVar1 = TlsGetValue(DAT_0088c084);\n  if (puVar1 == (undefined4 *)0x0) {\n    return 0;\n  }\n  if ((*(byte *)(puVar1 + 8) & 0x30) == 0) {\n    hObject = (HANDLE)puVar1[6];\n    if (puVar1[0x1a] == 0) {\n      if (hObject != (HANDLE)0x0) {\n        CloseHandle(hObject);\n      }\n      puVar1[6] = 0;\n      puVar1[0x1a] = 1;\n      if (puVar1[0x2d] != 0) {\n        FUN_00883c60();\n      }\n      if ((*(byte *)(puVar1 + 9) & 4) != 0) {\n        *puVar1 = 0xdeadbeef;\n
```
