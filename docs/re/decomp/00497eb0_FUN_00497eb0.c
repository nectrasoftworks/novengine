/* FindDialogIds auto-export 00497eb0 */
/* DO NOT paste into novengine */

undefined1 FUN_00497eb0(void)

{
  bool bVar1;
  undefined4 uVar2;
  undefined1 local_7;
  short local_6;
  
  bVar1 = false;
  DAT_007d2b98 = 0;
  DAT_007d2b98 = FUN_004cf760(0x3fa,FUN_00498110,&LAB_00498040);
  if (DAT_007d2b98 != 0) {
    DAT_007d4bd8 = FUN_004b9050(0x2144);
    uVar2 = FUN_004d17b0(DAT_007d2b98,DAT_00596d1c);
    FUN_00461bc0(uVar2);
    uVar2 = FUN_004d17b0(DAT_007d2b98);
    FUN_0046e8b0(uVar2);
    FUN_004d17a0(DAT_007d2b98);
    FUN_00498110();
    FUN_004d17b0(DAT_007d2b98);
    FUN_004d17b0(DAT_007d2b98);
    FUN_004b68d0(0xff7f,0);
    do {
      if (DAT_00596d39 != '\0') {
        bVar1 = true;
      }
      FUN_00492f10(DAT_007d2b98,&LAB_00498040,&local_6,0);
      if (local_6 == 1) {
        FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
        local_7 = 1;
        bVar1 = true;
      }
      if (local_6 == 2) {
        FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
        local_7 = 0;
        bVar1 = true;
      }
    } while (!bVar1);
    FUN_00477c70(DAT_00596d10);
    FUN_0046e8e0(DAT_007d2b98);
    DAT_007d2b98 = 0;
    if (DAT_007d4bd8 != 0) {
      FUN_004b9130(DAT_007d4bd8);
      DAT_007d4bd8 = 0;
    }
    return local_7;
  }
  return 0;
}

