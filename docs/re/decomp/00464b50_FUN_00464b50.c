/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00464b50
 * Entry: 00464b50
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_00464b50(int param_1)

{
  char cVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  
  if (*(short *)(param_1 + 0x86) == 0) {
    sVar4 = 0;
    iVar3 = 0;
    do {
      if (0 < (short)(&DAT_005993b4)[sVar4]) {
        sVar2 = 0;
        do {
          if (*(short *)(DAT_005912c8 + iVar3 * 2 + 4 + sVar2 * 2) == 0x11) {
            return 1;
          }
          sVar2 = sVar2 + 1;
        } while (sVar2 < 4);
      }
      sVar4 = sVar4 + 1;
      iVar3 = iVar3 + 0x1be;
    } while (sVar4 < 0x200);
  }
  else {
    if ((((*(short *)(param_1 + 0x9a) != -1) && (cVar1 = FUN_00410ee0(param_1), cVar1 != '\0')) &&
        (cVar1 = FUN_0046c7a0(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0), cVar1 != '\0'))
       && (cVar1 = FUN_00464c80(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0), cVar1 != '\0'))
    {
      return 1;
    }
    sVar4 = 0;
    do {
      iVar3 = DAT_005912a4 + *(short *)(param_1 + 0x76) * 0xabc;
      if (0 < *(short *)(iVar3 + 0x24 + sVar4 * 2)) {
        sVar2 = 0;
        do {
          if (*(short *)(DAT_005912c8 + *(short *)(iVar3 + 0x14 + sVar4 * 2) * 0x37c + 4 + sVar2 * 2
                        ) == 0x11) {
            return 1;
          }
          sVar2 = sVar2 + 1;
        } while (sVar2 < 4);
      }
      sVar4 = sVar4 + 1;
    } while (sVar4 < 8);
  }
  return 0;
}

