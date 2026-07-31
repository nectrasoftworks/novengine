/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0047f9c0
 * Entry: 0047f9c0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_0047f9c0(void)

{
  short sVar1;
  
  FUN_0047fb70();
  DAT_007d17e8 = DAT_007d17e4;
  sVar1 = FUN_00482280(0,0x23);
  FUN_004d17a0(DAT_007d17b8);
  if (*(int *)(DAT_005912a0 + 0xa0) < DAT_007d17e8) {
    return 0xffffffff;
  }
  if (sVar1 == 1) {
    *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - DAT_007d17e8;
    DAT_00596d22 = 1;
    return 1;
  }
  DAT_007d17e4 = DAT_007d17e4 + 1000;
  return 0;
}

