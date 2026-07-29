# FUN_004ceec0 — `004ceec0`

| Field | Value |
|-------|-------|
| Entry | `004ceec0` |
| Size | 143 bytes |
| Status | `doc` |
| Namespace | Global |
| Confidence | B (fundoc export; promote to A when bible formula locked) |

## Signature

```c
int FUN_004ceec0(int param_1,ushort *param_2);
```

## Note

Role: function at 004ceec0. Size: 143 bytes. Signature: int FUN_004ceec0(int param_1,ushort *param_2); Callees: none. Strings: none. Decomp: \nint FUN_004ceec0(int param_1,ushort *param_2)\n\n{\n ushort uVar1;\n short sVar2;\n short sVar3;\n uint uVar4;\n \n *(ushort *)(param_1 + 0xc) = *param_2 >> 8 | *param_2 <<… Source: Ghidra fundoc export (headless ExportAllFunctionDocs).

## Callees

none

## Strings

```
none
```

## Decomp excerpt (reference only — not engine source)

```c
\nint FUN_004ceec0(int param_1,ushort *param_2)\n\n{\n  ushort uVar1;\n  short sVar2;\n  short sVar3;\n  uint uVar4;\n  \n  *(ushort *)(param_1 + 0xc) = *param_2 >> 8 | *param_2 << 8;\n  *(ushort *)(param_1 + 0xe) = param_2[1] >> 8 | param_2[1] << 8;\n  *(ushort *)(param_1 + 0x10) = param_2[2] >> 8 | param_2[2] << 8;\n  *(ushort *)(param_1 + 0x12) = param_2[3] >> 8 | param_2[3] << 8;\n  uVar1 = param_2[9];\n  uVar4 = DAT_0087019c >> 1;\n  sVar3 = (short)((int)*(short *)(param_1 + 0x12) - (int)*(short *)(param_1 + 0xe) >> 1);\n  sVar2 = (short)(DAT_008700a0 >> 1);\n  *(short *)(param_1 + 0xe) = sVar2 - sVar3;\n  *(short *)(param_1 + 0x12) = sVar2 + sVar3;\n  sVar3 = (short)((int)*(short *)(param_1 + 0x10) - (int)*(short *)(param_1 + 0xc) >> 1);\n  sVar2 = (short)uVar4;\n  *(short *)(param_1 + 0xc) = sVar2 - sVar3;\n  *(short *)(param_1 + 0x10) = sVar2 + sVar3;\n  return (int)(short)(uVar1 >> 8 | uVar1 << 8);\n}\n\n
```
