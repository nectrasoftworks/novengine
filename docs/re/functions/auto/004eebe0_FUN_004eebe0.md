# FUN_004eebe0 — `004eebe0`

| Field | Value |
|-------|-------|
| Entry | `004eebe0` |
| Size | 229 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004eebe0(void);
```

## Note

Role: function at 004eebe0. Size: 229 bytes. Signature: int FUN_004eebe0(void); Callees: FUN_004d4480, FUN_0051f0f2, FUN_004eb994, FUN_004d4420. Strings: RT3_PRODUCT | RT3_DAY_COUNT | RT3_DAY_WORD | RT3_TIME_COUNT | times | times | RT3_TIME_WORD. Decomp: \nint FUN_004eebe0(void)\n\n{\n int iVar1;\n int iVar2;\n undefined **ppuVar3;\n char *pcVar4;\n undefined1 local_108 [256];\n \n iVar1 =… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

FUN_004d4480, FUN_0051f0f2, FUN_004eb994, FUN_004d4420

## Strings

```
RT3_PRODUCT | RT3_DAY_COUNT | RT3_DAY_WORD | RT3_TIME_COUNT | times | times | RT3_TIME_WORD
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004eebe0(void)\n\n{\n  int iVar1;\n  int iVar2;\n  undefined **ppuVar3;\n  char *pcVar4;\n  undefined1 local_108 [256];\n  \n  iVar1 = FUN_0051f0f2(0,s_RT3_PRODUCT_005774ac,&DAT_0086db70);\n  if (iVar1 == 0) {\n    iVar2 = FUN_004d4480();\n    FUN_004eb994(local_108,iVar2);\n    iVar1 = FUN_0051f0f2(0,s_RT3_DAY_COUNT_005774b8,local_108);\n    if (iVar1 == 0) {\n      if (iVar2 == 1) {\n        ppuVar3 = &PTR_DAT_005774c8;\n      }\n      else {\n        ppuVar3 = (undefined **)&DAT_005774cc;\n      }\n      iVar1 = FUN_0051f0f2(0,s_RT3_DAY_WORD_005774d4,ppuVar3);\n      if (iVar1 == 0) {\n        iVar2 = FUN_004d4420();\n        FUN_004eb994(local_108,iVar2);\n        iVar1 = FUN_0051f0f2(0,s_RT3_TIME_COUNT_005774e4,local_108);\n        if (iVar1 == 0) {\n          if (iVar2 == 1) {\n            pcVar4 = &DAT_005774f4;\n          }\n          else {\n            pcVar4 = s_times_005774fc;\n          }\n          iVar2 = FUN_0051f0f2(0,s_RT3_TIME_WORD_00577504,pcVar4);\n          iVar1 = 0;\n          if (iVar2 != 0) {\n            iVar1 = iVar2;\n          }\n        }\n      }\n    }\n  }\n  return iVar1;\n}\n\n
```
