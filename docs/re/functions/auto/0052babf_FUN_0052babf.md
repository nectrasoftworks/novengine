# FUN_0052babf — `0052babf`

| Field | Value |
|-------|-------|
| Entry | `0052babf` |
| Size | 143 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int * FUN_0052babf(int *param_1,int *param_2);
```

## Note

Role: function at 0052babf. Size: 143 bytes. Signature: int * FUN_0052babf(int *param_1,int *param_2); Callees: ReleaseMutex, WaitForSingleObject. Strings: none. Decomp: \nint * FUN_0052babf(int *param_1,int *param_2)\n\n{\n int *piVar1;\n int *piVar2;\n \n if (*param_1 == 0) {\n piVar2 = (int *)0x0;\n }\n else {\n… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

ReleaseMutex, WaitForSingleObject

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint * FUN_0052babf(int *param_1,int *param_2)\n\n{\n  int *piVar1;\n  int *piVar2;\n  \n  if (*param_1 == 0) {\n    piVar2 = (int *)0x0;\n  }\n  else {\n    WaitForSingleObject((HANDLE)param_1[3],0xffffffff);\n    piVar2 = param_1;\n    do {\n      piVar1 = piVar2;\n      piVar2 = (int *)*piVar1;\n      if (piVar2 == (int *)0x0) break;\n    } while (piVar2 != param_2);\n    if (piVar2 == (int *)0x0) {\n      piVar2 = (int *)0x0;\n    }\n    else {\n      *piVar1 = *param_2;\n      if (*param_1 == 0) {\n        param_1[1] = 0;\n      }\n      else if (*piVar1 == 0) {\n        param_1[1] = *param_1;\n        while (*(int *)param_1[1] != 0) {\n          param_1[1] = *(int *)param_1[1];\n        }\n      }\n      *param_2 = 0;\n      param_1[2] = param_1[2] + -1;\n      piVar2 = param_2;\n    }\n    ReleaseMutex((HANDLE)param_1[3]);\n  }\n  if (piVar2 == (int *)0x0) {\n    param_2 = (int *)0x0;\n  }\n  else {\n    piVar2[1] = 0;\n  }\n  return param_2;\n}\n\n
```
