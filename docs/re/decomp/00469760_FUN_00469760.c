/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00469760
 * Entry: 00469760
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


int FUN_00469760(void)

{
  char cVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  sVar2 = FUN_0046a730();
  iVar5 = (int)sVar2;
  sVar2 = 1;
  iVar4 = 0xc948;
  do {
    if (*(char *)(DAT_005912a0 + 0xb8 + iVar4) != '\0') {
      cVar1 = FUN_004688e0(DAT_005912a0 + iVar4);
      if ((((cVar1 == '\0') && (*(short *)(DAT_005912a0 + 0x9a + iVar4) == 0)) &&
          (*(short *)(DAT_005912a0 + 0x88 + iVar4) == 6)) &&
         (*(short *)(DAT_005912a0 + 0xc8d2 + iVar4) == -1)) {
        iVar3 = *(short *)(DAT_005912a0 + 0x76 + iVar4) * 0xabc;
        if (*(short *)(DAT_005912a4 + 0x12 + iVar3) < 3) {
          iVar5 = iVar5 + *(short *)(DAT_005912a4 + iVar3);
        }
      }
    }
    sVar2 = sVar2 + 1;
    iVar4 = iVar4 + 0xc948;
  } while (sVar2 < 0x40);
  if (32000 < iVar5) {
    iVar5 = 32000;
  }
  return iVar5;
}

