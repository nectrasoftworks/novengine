/* FindDialogIds auto-export 0047c8e0 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047c8e0(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  bool bVar3;
  char cVar4;
  short sVar5;
  int iVar6;
  undefined4 uVar7;
  short sVar8;
  short local_12;
  
  bVar3 = false;
  uVar1 = *(undefined2 *)(DAT_005912a0 + 0x6c);
  uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6a);
  FUN_0047d600();
  DAT_00774308 = 1;
  DAT_00773eea = 0;
  if (DAT_00598be4 == -1) {
    _DAT_00774ae0 = 0xffff;
  }
  else {
    _DAT_00774ae0 = 0;
  }
  iVar6 = FUN_004d5e10();
  DAT_00776af4 = iVar6 + 0xf;
  DAT_007d17a8 = 0xffff;
  FUN_004d6030(&DAT_007d069c,&DAT_0056cc10,3);
  FUN_004c6d50(&DAT_007d069c,(int)(short)(*(short *)(DAT_005912a0 + 0x6c) + 10000));
  DAT_007d0644 = 0;
  if (0x7f < DAT_007353f0) {
    DAT_007d0644 = FUN_004b9050((int)DAT_007353f0);
  }
  DAT_007d0690 = 0;
  if (DAT_007d0644 == 0) {
    DAT_007d0690 = FUN_004cf760(0x3f5,FUN_0047cfe0,&LAB_0047cdb0);
  }
  else {
    DAT_007d0690 = FUN_004cf760(0x3fd,FUN_0047cfe0,&LAB_0047cdb0);
  }
  if (DAT_007d0690 != 0) {
    if (DAT_007d0644 == 0) {
      DAT_007d0648 = FUN_004b9050(0x2137);
    }
    else {
      DAT_007d0648 = FUN_004b9050(0x2138);
    }
    uVar7 = FUN_004d17b0(DAT_007d2b78);
    uVar7 = FUN_004d17b0(DAT_007d0690,uVar7);
    FUN_00461bc0(uVar7);
    uVar7 = FUN_004d17b0(DAT_007d0690);
    FUN_0046e8b0(uVar7);
    FUN_004b68d0(0xff7f,0);
    FUN_004d17a0(DAT_007d0690);
    FUN_004cfdb0(DAT_007d0690);
    FUN_0047cfe0();
    FUN_004d17b0(DAT_007d0690);
    FUN_004d17b0(DAT_007d0690);
    do {
      if (DAT_00596d39 != '\0') {
        bVar3 = true;
      }
      FUN_00492f10(DAT_007d0690,&LAB_0047cdb0,&local_12,0);
      if (local_12 == 1) {
        bVar3 = true;
      }
      if (local_12 == 2) {
        if (*(int *)(DAT_005912a0 + 0xa0) < 1) {
          DAT_00731b0c = DAT_0056cc10;
          FUN_004cd1a0(&DAT_00731b0c,0x7d2,0x169);
          FUN_004982a0(0,0,0);
        }
        else {
          FUN_0047dc50();
        }
        FUN_00492c40();
        FUN_004d17a0(DAT_007d0690);
        FUN_0047cfe0();
      }
      if (local_12 == 3) {
        FUN_004d17a0(DAT_007d0690);
        FUN_004a2810(0xffffffff);
        FUN_0047d180();
        FUN_00492c40();
        FUN_004d17a0(DAT_007d0690);
        FUN_0047cfe0();
      }
      if (local_12 == 5) {
        cVar4 = FUN_00468920();
        if (cVar4 != '\0') {
          FUN_004d17a0(DAT_007d0690);
          FUN_004a2810(0xffffffff);
          DAT_007d4bae = 1;
          FUN_00492f30();
          FUN_00462ec0();
          FUN_004612c0();
          FUN_004d1810(1);
        }
      }
      if (local_12 == 6) {
        cVar4 = FUN_00448670(1);
        if (cVar4 != '\0') {
          FUN_004d17a0(DAT_007d2b78);
          FUN_00492c40();
          FUN_004d17a0(DAT_007d0690);
          FUN_0047cfe0();
        }
      }
      if (local_12 == 8) {
        DAT_007354a6 = 0;
        FUN_004a3aa0();
        *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar1;
        *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar2;
        FUN_00497430();
        FUN_004d17a0(DAT_007d0690);
        FUN_004cfdb0(DAT_007d0690);
      }
      if (local_12 == 9) {
        FUN_00499c10();
        FUN_00497430();
        FUN_004d17a0(DAT_007d0690);
        FUN_004cfdb0(DAT_007d0690);
      }
      if (local_12 == 10) {
        sVar8 = 0;
        iVar6 = 0;
        sVar5 = 0;
        do {
          if ((*(char *)(DAT_005914b8 + iVar6) != '\0') &&
             ((*(ushort *)(DAT_005914b8 + 4 + iVar6) & 0x400) == 0)) {
            sVar8 = sVar8 + 1;
          }
          sVar5 = sVar5 + 1;
          iVar6 = iVar6 + 0x14;
        } while (sVar5 < 0x10);
        if (0 < sVar8) {
          FUN_00446150();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00497430();
          FUN_004d17a0(DAT_007d0690);
          FUN_004cfdb0(DAT_007d0690);
        }
      }
    } while (!bVar3);
    if (DAT_007d0648 != 0) {
      FUN_004b9130(DAT_007d0648);
      DAT_007d0648 = 0;
    }
    if (DAT_007d0644 != 0) {
      FUN_004b9130(DAT_007d0644);
      DAT_007d0644 = 0;
    }
    FUN_0046e8e0(DAT_007d0690);
    DAT_007d0690 = 0;
    FUN_00448660();
    return;
  }
  return;
}

