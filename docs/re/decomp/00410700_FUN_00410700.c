/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00410700
 * Entry: 00410700
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_00410700(int param_1)

{
  char cVar1;
  
  cVar1 = FUN_0040f780(param_1);
  if ((((cVar1 == '\0') && (*(short *)(param_1 + 0xc8d0) != -1)) &&
      (*(short *)(param_1 + 0xc8d2) == -1)) &&
     ((*(ushort *)(DAT_005912d4 + 0x14 + *(short *)(param_1 + 0xc8d0) * 0x794) & 0x10) != 0)) {
    cVar1 = FUN_004687b0(param_1);
    if (cVar1 == '\0') {
      cVar1 = FUN_004688e0(DAT_005912a0);
      if (cVar1 == '\0') {
        DAT_0077430e = *(undefined2 *)(param_1 + 0x86);
        DAT_00597a12 = 0xffff;
        FUN_00426d10((int)*(short *)(DAT_005912d4 + 0xe + *(short *)(param_1 + 0xc8d0) * 0x794));
        *(undefined1 *)(param_1 + 0xbc) = 1;
        DAT_0077430e = 0xffff;
      }
    }
  }
  cVar1 = FUN_00410e80(param_1);
  if (cVar1 != '\0') {
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
  }
  *(undefined2 *)(param_1 + 0xc8c8) = 4;
  *(undefined2 *)(param_1 + 0x6c) = 0xffff;
  *(undefined2 *)(param_1 + 0x70) = 0;
  return;
}

