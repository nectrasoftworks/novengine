/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0046a5d0
 * Entry: 0046a5d0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


uint FUN_0046a5d0(int param_1)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  
  uVar2 = (uint)(ushort)(*(short *)(param_1 + 0x7a) + *(short *)(param_1 + 0x7c) +
                         *(short *)(param_1 + 0x7e) + *(short *)(param_1 + 0x80) +
                         *(short *)(param_1 + 0x82) + *(short *)(param_1 + 0x84));
  if (*(short *)(param_1 + 0x86) == 0) {
    sVar5 = 0;
    iVar4 = 0;
    iVar3 = 0;
    do {
      if (((*(char *)(DAT_005914b8 + iVar4) != '\0') &&
          (*(char *)(DAT_005914b4 + 0x33 + iVar3) != '\0')) &&
         (uVar1 = *(ushort *)(DAT_005914b4 + 0x14 + iVar3), -1 < (short)uVar1)) {
        uVar2 = uVar2 + uVar1;
      }
      sVar5 = sVar5 + 1;
      iVar4 = iVar4 + 0x14;
      iVar3 = iVar3 + 0x8e6;
    } while (sVar5 < 0x10);
    sVar5 = 0;
    iVar3 = 0;
    do {
      uVar1 = *(ushort *)(DAT_005914bc + 0x22 + iVar3);
      if (0 < (short)uVar1) {
        uVar2 = uVar2 + uVar1;
      }
      sVar5 = sVar5 + 1;
      iVar3 = iVar3 + 0x526;
    } while (sVar5 < 0x80);
  }
  return uVar2;
}

