/* FindDialogIds auto-export 004977d0 */
/* DO NOT paste into novengine */

undefined1 FUN_004977d0(undefined4 param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined1 local_18 [9];
  undefined1 local_f;
  undefined1 local_e [2];
  undefined4 local_c;
  short local_6;
  
  bVar1 = false;
  DAT_007d2b68 = 0;
  DAT_007d2b68 = FUN_004cf760(0xbba,0,0);
  if (DAT_007d2b68 != 0) {
    FUN_004cfa40(DAT_007d2b68,1);
    uVar2 = FUN_004d17b0(DAT_007d2b68);
    FUN_004b8ab0(uVar2);
    FUN_004d17b0(DAT_007d2b68);
    FUN_004d17a0(DAT_007d2b68);
    FUN_0049d630(DAT_007d2b68,1);
    FUN_004cf960(DAT_007d2b68,3,local_e,&local_c,local_18);
    FUN_004cfb90(local_c,param_1);
    FUN_004b68d0(0xff7f,0);
    FUN_0046ba10();
    do {
      FUN_004cfdd0(0,&local_6);
      if (local_6 == 1) {
        local_f = 1;
        bVar1 = true;
      }
      if (local_6 == 5) {
        local_f = 0;
        bVar1 = true;
      }
    } while (!bVar1);
    FUN_00477c70(DAT_00596d10);
    FUN_004cf890(DAT_007d2b68);
    DAT_007d2b68 = 0;
    FUN_00477c70(DAT_00596d10);
    return local_f;
  }
  return 0;
}

