/* FindDialogIds auto-export 00482280 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short FUN_00482280(char param_1,short param_2)

{
  float fVar1;
  bool bVar2;
  short sVar3;
  undefined4 uVar4;
  uint uVar5;
  short sVar6;
  short local_10;
  char local_e;
  int local_c;
  
  bVar2 = false;
  if (param_1 == '\0') {
    DAT_007d17c6 = 2;
  }
  else {
    DAT_007d17c6 = 1;
  }
  sVar6 = 0;
  sVar3 = FUN_004683b0(100);
  local_e = sVar3 <= param_2;
  DAT_007d17bc = 0;
  DAT_007d17bc = FUN_004cf760(0x3f0,FUN_004826a0,&LAB_004825d0);
  if (DAT_007d17bc != 0) {
    DAT_007d1800 = FUN_004b9050(0x2142);
    uVar4 = FUN_004d17b0(DAT_007d17bc,DAT_00596d1c);
    FUN_00461bc0(uVar4);
    uVar4 = FUN_004d17b0(DAT_007d17bc);
    FUN_0046e8b0(uVar4);
    FUN_004d17a0(DAT_007d17bc);
    FUN_004826a0();
    FUN_004d17b0(DAT_007d17bc);
    FUN_004d17b0(DAT_007d17bc);
    FUN_004b68d0(0xff7f,0);
    do {
      if (DAT_00596d39 != '\0') {
        bVar2 = true;
      }
      FUN_00492f10(DAT_007d17bc,&LAB_004825d0,&local_10,0);
      if (local_10 == 1) {
        FUN_004a21e0(0xffffffff);
        if (sVar6 != 2) {
          sVar6 = 1;
        }
        bVar2 = true;
      }
      if (local_10 == 2) {
        if (local_e == '\0') {
          sVar6 = 2;
          bVar2 = true;
        }
        else {
          if (DAT_007d17c6 == 1) {
            fVar1 = (float)DAT_007d17e8 * (float)_DAT_005758e8;
            DAT_007d17e8 = (int)ROUND(fVar1);
            if ((int)fVar1 < 0) {
              uVar5 = (uint)(0 < (int)(fVar1 - (float)DAT_007d17e8));
            }
            else {
              uVar5 = -(uint)(0x80000000 < (uint)(fVar1 - (float)DAT_007d17e8));
            }
            DAT_007d17e8 = DAT_007d17e8 + uVar5;
          }
          if (DAT_007d17c6 == 2) {
            fVar1 = (float)DAT_007d17e8 * (float)_DAT_005758f0;
            DAT_007d17e8 = (int)ROUND(fVar1);
            if ((int)fVar1 < 0) {
              uVar5 = (uint)(0 < (int)(fVar1 - (float)DAT_007d17e8));
            }
            else {
              uVar5 = -(uint)(0x80000000 < (uint)(fVar1 - (float)DAT_007d17e8));
            }
            DAT_007d17e8 = DAT_007d17e8 + uVar5;
          }
          fVar1 = (float)DAT_007d17e8 * (float)_DAT_00575898;
          local_c = (int)ROUND(fVar1);
          if ((int)fVar1 < 0) {
            uVar5 = (uint)(0 < (int)(fVar1 - (float)local_c));
          }
          else {
            uVar5 = -(uint)(0x80000000 < (uint)(fVar1 - (float)local_c));
          }
          DAT_007d17e8 = (local_c + uVar5) * 100;
          FUN_004826a0();
          local_e = '\0';
          sVar6 = 1;
        }
        FUN_004a21e0(0xffffffff);
      }
    } while (!bVar2);
    if (DAT_007d1800 != 0) {
      FUN_004b9130(DAT_007d1800);
      DAT_007d1800 = 0;
    }
    FUN_004cfd30(DAT_007d17bc);
    FUN_004cfd30(DAT_007d17bc);
    FUN_004cfd30(DAT_007d17bc);
    FUN_004cfd30(DAT_007d17bc);
    FUN_004bba90(DAT_00596d1c);
    FUN_004bba90(DAT_00596d1c);
    FUN_004bba90(DAT_00596d1c);
    FUN_004bba90(DAT_00596d1c);
    FUN_0046e8e0(DAT_007d17bc);
    DAT_007d17bc = 0;
    return sVar6;
  }
  return 0;
}

