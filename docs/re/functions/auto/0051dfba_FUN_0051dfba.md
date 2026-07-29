# FUN_0051dfba — `0051dfba`

| Field | Value |
|-------|-------|
| Entry | `0051dfba` |
| Size | 611 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_0051dfba(int param_1,int param_2,char *param_3,char *param_4);
```

## Note

Role: function at 0051dfba. Size: 611 bytes. Signature: int FUN_0051dfba(int param_1,int param_2,char *param_3,char *param_4); Callees: FUN_0051e9f8, FUN_004eb7e6, FUN_004eb96d, FUN_004fe2b0, FUN_0051b7fc, FUN_00505dba, FUN_00540482, FUN_00505bc9. Strings: none. Decomp: \nint FUN_0051dfba(int param_1,int param_2,char *param_3,char *param_4)\n\n{\n char cVar1;\n bool bVar2;\n int iVar3;\n int iVar4;\n undefined4 *puVar5;\n int local_31c;\n char… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_0051e9f8, FUN_004eb7e6, FUN_004eb96d, FUN_004fe2b0, FUN_0051b7fc, FUN_00505dba, FUN_00540482, FUN_00505bc9

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_0051dfba(int param_1,int param_2,char *param_3,char *param_4)\n\n{\n  char cVar1;\n  bool bVar2;\n  int iVar3;\n  int iVar4;\n  undefined4 *puVar5;\n  int local_31c;\n  char local_311;\n  undefined1 local_310 [512];\n  undefined1 local_110 [256];\n  \n  local_31c = 0;\n  FUN_004fe2b0(param_4,0x40c);\n  if (param_3[1] == -0x6e) {\n    *param_4 = '\\x01';\n    iVar3 = FUN_0051b7fc(param_1,(*(uint *)(param_3 + 8) & 2) == 0,0,0,0);\n    if (iVar3 == 0) {\n      return 0;\n    }\n  }\n  else {\n    bVar2 = false;\n    local_311 = *param_3;\n    iVar3 = 0;\n    if ((*(uint *)(param_3 + 8) & 8) == 0) {\n      cVar1 = param_3[1];\n      if ((cVar1 == -0x6f) || (cVar1 == -0x6b)) {\n        local_311 = '+';\n      }\n      else if (cVar1 == -0x60) {\n        local_311 = '-';\n      }\n      else {\n        local_311 = '\\0';\n      }\n    }\n    else {\n      if (((local_311 < '0') || ('9' < local_311)) && ((local_311 < 'A' || ('Z' < local_311)))) {\n        if ((local_311 < 'a') || ('z' < local_311)) {\n          if (local_311 == '.') {\n            local_311 = '-';\n          }\n          else {\n            local_311 = '\\0';\n          }\n        }\n        else {\n          local_311 = local_311 + -0x20;\n        }\n      }\n
```
