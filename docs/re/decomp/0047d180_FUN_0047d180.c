/* FindDialogIds auto-export 0047d180 */
/* DO NOT paste into novengine */

void FUN_0047d180(void)

{
  short sVar1;
  bool bVar2;
  undefined4 uVar3;
  short sVar4;
  short local_6;
  
  FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
  sVar4 = 9000;
  if ((*(short *)(DAT_005912ac + 10) != -1) &&
     (sVar1 = *(short *)(DAT_005912d0 + 0x44 + *(short *)(DAT_005912ac + 10) * 0x88), sVar1 != -1))
  {
    sVar4 = sVar1;
  }
  DAT_007d0640 = FUN_004b9050((int)sVar4);
  if ((DAT_007d0640 == 0) && (sVar4 != 9000)) {
    DAT_007d0640 = FUN_004b9050(9000);
  }
  DAT_007d0694 = 0;
  DAT_007d0694 = FUN_004cf760(0x3f6,FUN_0047d370,FUN_0047d560);
  if (DAT_007d0694 != 0) {
    uVar3 = FUN_004d17b0(DAT_007d0690);
    uVar3 = FUN_004d17b0(DAT_007d0694,uVar3);
    FUN_00461bc0(uVar3);
    uVar3 = FUN_004d17b0(DAT_007d0694);
    FUN_0046e8b0(uVar3);
    FUN_004d17a0(DAT_007d0694);
    FUN_004b68d0(0xff7f,0);
    FUN_0047d370();
    FUN_004d17b0(DAT_007d0694);
    FUN_004d17b0(DAT_007d0694);
    bVar2 = false;
    do {
      if (DAT_00596d39 != '\0') {
        bVar2 = true;
      }
      FUN_00492f10(DAT_007d0694,FUN_0047d560,&local_6,0);
      if (local_6 == 1) {
        bVar2 = true;
      }
    } while (!bVar2);
    FUN_004b9130(DAT_007d0640);
    DAT_007d0640 = 0;
    FUN_0046e8e0(DAT_007d0694);
    DAT_007d0694 = 0;
    FUN_004b68d0(1,0);
    FUN_004b68d0(2,0);
    FUN_004b68d0(3,0);
    FUN_004b68d0(4,0);
    FUN_004b68d0(5,0);
    FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
    return;
  }
  return;
}

