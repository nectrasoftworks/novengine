/* FindDialogIds auto-export 004976b0 */
/* DO NOT paste into novengine */

void FUN_004976b0(undefined4 param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined1 local_14 [8];
  undefined4 local_c;
  undefined1 local_8 [2];
  short local_6;
  
  bVar1 = false;
  DAT_007d2b68 = 0;
  DAT_007d2b68 = FUN_004cf760(3000,0,0);
  if (DAT_007d2b68 != 0) {
    FUN_004d17a0(DAT_007d2b68);
    FUN_004cfa40(DAT_007d2b68,1);
    uVar2 = FUN_004d17b0(DAT_007d2b68);
    FUN_004b8ab0(uVar2);
    FUN_004d17a0(DAT_007d2b68);
    FUN_004d17b0(DAT_007d2b68);
    FUN_004d17a0(DAT_007d2b68);
    FUN_004d0d00(DAT_007d2b68);
    FUN_0049d630(DAT_007d2b68,1);
    FUN_004cf960(DAT_007d2b68,3,local_8,&local_c,local_14);
    FUN_004cfb90(local_c,param_1);
    FUN_004b68d0(0xff7f,0);
    FUN_0046ba10();
    do {
      FUN_004cfdd0(0,&local_6);
      if (local_6 == 1) {
        bVar1 = true;
      }
    } while (!bVar1);
    FUN_004cf890(DAT_007d2b68);
    DAT_007d2b68 = 0;
    return;
  }
  return;
}

