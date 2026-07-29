/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00468920
 * Entry: 00468920
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_00468920(void)

{
  int iVar1;
  short sVar2;
  short sVar3;
  
  sVar2 = 0;
  sVar3 = 1;
  iVar1 = 0xc948;
  do {
    if ((((*(char *)(DAT_005912a0 + 0xb8 + iVar1) != '\0') &&
         (*(short *)(DAT_005912a0 + 0x9a + iVar1) == 0)) &&
        (*(short *)(DAT_005912a0 + 0x88 + iVar1) == 6)) &&
       (*(short *)(DAT_005912a0 + 0xc8d2 + iVar1) == -1)) {
      sVar2 = sVar2 + 1;
    }
    sVar3 = sVar3 + 1;
    iVar1 = iVar1 + 0xc948;
  } while (sVar3 < 0x40);
  if (sVar2 < 6) {
    return 1;
  }
  return 0;
}

