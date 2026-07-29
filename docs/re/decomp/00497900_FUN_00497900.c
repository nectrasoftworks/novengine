/* FindDialogIds auto-export 00497900 */
/* DO NOT paste into novengine */

undefined1 FUN_00497900(undefined4 param_1,undefined4 param_2,short param_3)

{
  bool bVar1;
  undefined4 uVar2;
  byte local_124 [256];
  undefined1 local_24 [10];
  short local_1a;
  undefined1 local_18;
  undefined4 local_14;
  undefined1 local_e [2];
  
  bVar1 = false;
  DAT_007d2b68 = 0;
  DAT_007d2b68 = FUN_004cf760(0xbb9,0,0);
  if (DAT_007d2b68 != 0) {
    FUN_004cfa40(DAT_007d2b68,1);
    uVar2 = FUN_004d17b0(DAT_007d2b68);
    FUN_004b8ab0(uVar2);
    FUN_004d17b0(DAT_007d2b68);
    FUN_004d17a0(DAT_007d2b68);
    FUN_0049d630(DAT_007d2b68,1);
    FUN_004cf960(DAT_007d2b68,3,local_e,&local_14,local_24);
    FUN_004cfb90(local_14,param_1);
    FUN_004cf960(DAT_007d2b68,5,local_e,&local_14,local_24);
    FUN_004cfb90(local_14,param_2);
    FUN_004cfca0(DAT_007d2b68,5,0,0xfe);
    FUN_004b68d0(0xff7f,0);
    FUN_0046ba10();
    do {
      FUN_004cfdd0(0,&local_1a);
      if (local_1a == 1) {
        FUN_004cf960(DAT_007d2b68,5,local_e,&local_14,local_24);
        FUN_004cfc10(local_14,local_124);
        if ((int)param_3 < (int)(uint)local_124[0]) {
          FUN_004bc300(0);
          FUN_004cfca0(DAT_007d2b68,5,0,param_3 + -1);
        }
        else {
          local_18 = 1;
          bVar1 = true;
        }
      }
      if (local_1a == 6) {
        local_18 = 0;
        bVar1 = true;
      }
    } while (!bVar1);
    FUN_004cf960(DAT_007d2b68,5,local_e,&local_14,local_24);
    FUN_004cfc10(local_14,&DAT_007d4c0e);
    FUN_00477c70(DAT_00596d10);
    FUN_004cf890(DAT_007d2b68);
    DAT_007d2b68 = 0;
    FUN_00477c70(DAT_00596d10);
    return local_18;
  }
  return 0;
}

