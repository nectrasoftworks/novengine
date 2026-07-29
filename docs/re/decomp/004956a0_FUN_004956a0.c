/* FindDialogIds auto-export 004956a0 */
/* DO NOT paste into novengine */

void FUN_004956a0(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  bool bVar3;
  short sVar4;
  int iVar5;
  short sVar6;
  undefined4 uVar7;
  short local_12;
  
  bVar3 = false;
  DAT_007d2b90 = 0;
  DAT_007d4bc8 = 0;
  if (0x7f < DAT_007353f0) {
    DAT_007d4bc8 = FUN_004b9050((int)DAT_007353f0);
  }
  if (DAT_007d4bc8 == 0) {
    DAT_007d2b90 = FUN_004cf760(0x3ed,FUN_00495c80,&LAB_004959d0);
  }
  else {
    DAT_007d2b90 = FUN_004cf760(0x3fb,FUN_00495c80,&LAB_004959d0);
  }
  if (DAT_007d2b90 != 0) {
    if (DAT_007353f0 < 0x80) {
      uVar7 = 0x213a;
    }
    else {
      uVar7 = 0x213b;
    }
    DAT_007d4bd4 = FUN_004b9050(uVar7);
    uVar7 = FUN_004d17b0(DAT_007d2b78);
    uVar7 = FUN_004d17b0(DAT_007d2b90,uVar7);
    FUN_00461bc0(uVar7);
    uVar7 = FUN_004d17b0(DAT_007d2b90);
    FUN_0046e8b0(uVar7);
    FUN_004d17a0(DAT_007d2b90);
    FUN_004b68d0(0xff7f,0);
    FUN_004b6990(PTR_DAT_00575acc);
    FUN_004cfdb0(DAT_007d2b90);
    FUN_00495c80();
    FUN_004d17b0(DAT_007d2b90);
    FUN_004d17b0(DAT_007d2b90);
    do {
      if (DAT_00596d39 != '\0') {
        bVar3 = true;
      }
      FUN_00492f10(DAT_007d2b90,&LAB_004959d0,&local_12,0);
      if (local_12 == 1) {
        bVar3 = true;
      }
      if (local_12 == 4) {
        uVar1 = *(undefined2 *)(DAT_005912a0 + 0x6c);
        uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6a);
        DAT_007354a6 = 0;
        FUN_004a3aa0();
        *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar1;
        *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar2;
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b90);
        FUN_00492c40();
        FUN_004d17a0(DAT_007d2b90);
        FUN_004cfdb0(DAT_007d2b90);
      }
      if (local_12 == 2) {
        FUN_00499c10();
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00492c40();
        FUN_004d17a0(DAT_007d2b90);
        FUN_004cfdb0(DAT_007d2b90);
      }
      if (local_12 == 6) {
        sVar6 = 0;
        iVar5 = 0;
        sVar4 = 0;
        do {
          if ((*(char *)(DAT_005914b8 + iVar5) != '\0') &&
             ((*(ushort *)(DAT_005914b8 + 4 + iVar5) & 0x400) == 0)) {
            sVar4 = sVar4 + 1;
          }
          sVar6 = sVar6 + 1;
          iVar5 = iVar5 + 0x14;
        } while (sVar6 < 0x10);
        if (0 < sVar4) {
          FUN_00446150();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00492c40();
          FUN_004d17a0(DAT_007d2b90);
          FUN_004cfdb0(DAT_007d2b90);
        }
      }
    } while (!bVar3);
    FUN_0046e8e0(DAT_007d2b90);
    DAT_007d2b90 = 0;
    if (DAT_007d4bd4 != 0) {
      FUN_004b9130(DAT_007d4bd4);
      DAT_007d4bd4 = 0;
    }
    if (DAT_007d4bc8 != 0) {
      FUN_004b9130(DAT_007d4bc8);
    }
    DAT_007d4bc8 = 0;
    return;
  }
  return;
}

