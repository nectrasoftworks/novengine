/* FindDialogIds auto-export 0047dc50 */
/* DO NOT paste into novengine */

void FUN_0047dc50(void)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  short sVar4;
  int iVar5;
  undefined4 unaff_EBP;
  int iVar6;
  int unaff_ESI;
  short sVar7;
  undefined *puVar8;
  short local_12;
  undefined2 uStack_10;
  undefined2 uStack_e;
  
  uStack_10 = (undefined2)unaff_EBP;
  uStack_e = (undefined2)((uint)unaff_EBP >> 0x10);
  DAT_007d0698 = 0;
  DAT_007d0698 = FUN_004cf760(0x3ff,FUN_0047e1e0,&LAB_0047e150);
  if (DAT_007d0698 != 0) {
    DAT_007d17a6 = -1;
    DAT_007d17a4 = -1;
    DAT_007d17aa = 0;
    DAT_007d064c = FUN_004b9050(0x2151);
    sVar4 = 0;
    iVar5 = 0;
    do {
      iVar6 = (int)sVar4;
      uVar3 = FUN_004b9050(iVar6 + 0x2152);
      *(undefined4 *)((int)&DAT_007d0650 + iVar5) = uVar3;
      uVar3 = FUN_004b9050(iVar6 + 0x215c);
      *(undefined4 *)((int)&DAT_007d0654 + iVar5) = uVar3;
      uVar3 = FUN_004b9050(iVar6 + 0x2166);
      *(undefined4 *)((int)&DAT_007d0658 + iVar5) = uVar3;
      uVar3 = FUN_004b9050(iVar6 + 0x2170);
      sVar4 = sVar4 + 1;
      *(undefined4 *)((int)&DAT_007d065c + iVar5) = uVar3;
      iVar5 = iVar5 + 0x10;
    } while (sVar4 < 4);
    uVar3 = FUN_004d17b0(DAT_007d2b78);
    uVar3 = FUN_004d17b0(DAT_007d0698,uVar3);
    FUN_00461bc0(uVar3);
    uVar3 = FUN_004d17b0(DAT_007d0698);
    FUN_0046e8b0(uVar3);
    FUN_004b68d0(0xff7f,0);
    FUN_004d17a0(DAT_007d0698);
    FUN_004cfdb0(DAT_007d0698);
    FUN_0047e1e0();
    FUN_004d17b0(DAT_007d0698);
    FUN_004d17b0(DAT_007d0698);
    bVar1 = false;
    do {
      if (DAT_00596d39 != '\0') {
        bVar1 = true;
      }
      FUN_00492f10(DAT_007d0698,&LAB_0047e150,&local_12,0);
      if (local_12 == 1) {
        bVar1 = true;
      }
      if (local_12 == 2) {
        FUN_004c6d50(&DAT_00731b0c,0x7ffc);
        FUN_004982a0(0,0,0);
        FUN_004d17a0(DAT_007d0698);
        FUN_0047e1e0();
      }
      if ((2 < local_12) && (local_12 < 7)) {
        cVar2 = FUN_00469d10(0x38);
        if ((cVar2 == '\0') && (cVar2 = FUN_00469d10(0x6f), cVar2 == '\0')) {
          DAT_007d17b4 = *(int *)(DAT_005912a0 + 0xa0);
          if (999 < DAT_007d17b4) {
            DAT_007d17b4 = 1000;
          }
        }
        else {
          iVar5 = *(int *)(DAT_005912a0 + 0xa0);
          if (10000 < iVar5) {
            iVar5 = 10000;
          }
          DAT_007d17b4 = FUN_0049e8e0(iVar5,2);
        }
        if ((DAT_007d17a6 == -1) && (0 < DAT_007d17b4)) {
          DAT_007d17a4 = local_12 + -3;
          *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - DAT_007d17b4;
          DAT_00596d22 = 1;
          FUN_0045d320();
          DAT_007d17a6 = FUN_004683b0(4);
          if (DAT_007d17a6 == DAT_007d17a8) {
            do {
              do {
                DAT_007d17a6 = FUN_004683b0(4);
              } while (DAT_007d17a6 == DAT_007d17a8);
            } while (DAT_007d17a6 == DAT_007d17a4);
          }
          DAT_007d17a8 = DAT_007d17a6;
          DAT_007d17aa = DAT_007d17aa + 1;
          FUN_004cfdb0(DAT_007d0698);
          FUN_004c6d50(&DAT_00731b0c,(int)(short)(DAT_007d17a6 + 0x7ff8));
          if (DAT_007d17a6 == DAT_007d17a4) {
            unaff_ESI = DAT_007d17b4 * 4;
            FUN_004d6070(&DAT_00731b0c,&DAT_0056cc20);
            FUN_004cd1a0(&DAT_00731b0c,0x7d2,0x172);
            FUN_004d6070(&DAT_00731b0c,&DAT_0056cc24);
            FUN_00465c10(unaff_ESI,&DAT_00731b0c);
            FUN_004d6070(&DAT_00731b0c,&DAT_0056cc18);
            if (unaff_ESI == 1) {
              puVar8 = &DAT_0072f2cc;
            }
            else {
              puVar8 = &DAT_0072f2ec;
            }
            FUN_004d6070(&DAT_00731b0c,puVar8);
            FUN_004d6070(&DAT_00731b0c,&DAT_0056cc1c);
          }
          FUN_004982a0(0,0,1);
          if (DAT_007d17a6 == DAT_007d17a4) {
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) + unaff_ESI;
            DAT_00596d22 = 1;
            FUN_0045d320();
          }
        }
        else {
          DAT_007d17a6 = -1;
          DAT_007d17a4 = -1;
        }
        FUN_004d17a0(DAT_007d0698);
        FUN_004cfdb0(DAT_007d0698);
        FUN_0047e1e0();
      }
    } while (!bVar1);
    if (DAT_007d064c != 0) {
      FUN_004b9130(DAT_007d064c);
      DAT_007d064c = 0;
    }
    sVar4 = 0;
    iVar5 = 0;
    do {
      sVar7 = 0;
      do {
        if ((&DAT_007d0650)[iVar5 + sVar7] != 0) {
          FUN_004b9130((&DAT_007d0650)[iVar5 + sVar7]);
          (&DAT_007d0650)[iVar5 + sVar7] = 0;
        }
        sVar7 = sVar7 + 1;
      } while (sVar7 < 4);
      sVar4 = sVar4 + 1;
      iVar5 = iVar5 + 4;
    } while (sVar4 < 4);
    FUN_0046e8e0(DAT_007d0698);
    DAT_007d0698 = 0;
    return;
  }
  return;
}

