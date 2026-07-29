/* FindDialogIds auto-export 0043c470 */
/* DO NOT paste into novengine */

void FUN_0043c470(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  bool bVar3;
  char cVar4;
  undefined4 uVar5;
  short sVar6;
  int iVar7;
  short sVar8;
  char local_215;
  undefined1 local_214 [258];
  short local_112;
  undefined1 local_110 [256];
  
  bVar3 = false;
  sVar8 = 0;
  sVar6 = 0;
  DAT_00774308 = 0;
  iVar7 = 0;
  do {
    if (*(char *)(DAT_005914b8 + iVar7) == '\0') {
      sVar8 = sVar8 + 1;
    }
    sVar6 = sVar6 + 1;
    iVar7 = iVar7 + 0x14;
  } while (sVar6 < 0x10);
  if (0 < sVar8) {
    DAT_007dcf88 = 0xffff;
    sVar6 = 0;
    DAT_007dc745 = 1;
    sVar8 = 0;
    do {
      if ((&DAT_00598414)[sVar8] != -1) {
        cVar4 = FUN_00441b40((int)(short)(&DAT_00598414)[sVar8],1);
        if (cVar4 != '\0') {
          sVar6 = sVar6 + 1;
        }
      }
      sVar8 = sVar8 + 1;
    } while (sVar8 < 1000);
    if (sVar6 < 1) {
      if (DAT_00773eec == '\0') {
        DAT_00731b0c = DAT_0056bd88;
        FUN_004cd1a0(&DAT_00731b0c,0x7d2,0x161);
        FUN_004982a0(0,0,0);
      }
      else {
        DAT_00773eec = '\0';
      }
      FUN_004d17a0(DAT_007d2b78);
      return;
    }
    DAT_00774ae4 = 0;
    DAT_00774ae4 = FUN_004cf760(0x3ee,FUN_00441620,FUN_00440c90);
    if (DAT_00774ae4 != 0) {
      DAT_007742d8 = FUN_004b9050(0x2139);
      uVar5 = FUN_004d17b0(DAT_00774ae4,DAT_00596d1c);
      FUN_00461bc0(uVar5);
      uVar5 = FUN_004d17b0(DAT_00774ae4);
      FUN_0046e8b0(uVar5);
      FUN_004d17a0(DAT_00774ae4);
      FUN_004b68d0(0xff7f,0);
      DAT_00773eec = 0;
      FUN_004b6990(PTR_DAT_00575acc);
      FUN_004cfdb0(DAT_00774ae4);
      FUN_0043cc20();
      FUN_0046ba10();
      FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
      if (DAT_0077430a != -1) {
        FUN_004c6d50(&DAT_00774af4,(int)(short)((&DAT_00598414)[DAT_0077430a] + 4000));
        FUN_004444f0(1,(int)(short)(&DAT_00598414)[DAT_0077430a]);
      }
      FUN_00441620();
      FUN_004d17b0(DAT_00774ae4);
      FUN_004d17b0(DAT_00774ae4);
      do {
        if (DAT_00596d39 != '\0') {
          bVar3 = true;
        }
        FUN_00492f10(DAT_00774ae4,FUN_00440c90,&local_112,0);
        if (local_112 == 1) {
          FUN_004b68d0(3,0);
          FUN_004b68d0(5,0);
          FUN_004b68d0(1,0);
          FUN_004b68d0(2,0);
          if (DAT_0077430a != -1) {
            local_215 = FUN_0043f100((int)(short)(&DAT_00598414)[DAT_0077430a]);
          }
          if (DAT_0077430a != -1) {
            FUN_004c6d50(&DAT_00774af4,(int)(short)((&DAT_00598414)[DAT_0077430a] + 4000));
          }
          if (local_215 == '\0') {
            if (DAT_0077430a != -1) {
              FUN_004c6d50(&DAT_00774af4,(int)(short)((&DAT_00598414)[DAT_0077430a] + 4000));
              FUN_004444f0(1,(int)(short)(&DAT_00598414)[DAT_0077430a]);
            }
          }
          else {
            DAT_00773eec = 1;
            bVar3 = true;
          }
          FUN_00441620();
        }
        if (local_112 == 7) {
          DAT_00773eec = 0;
          bVar3 = true;
        }
        if (local_112 == 6) {
          FUN_004b68d0(3,0);
          FUN_004b68d0(5,0);
          FUN_004b68d0(1,0);
          FUN_004b68d0(2,0);
          DAT_007dcf88 = 0xffff;
          DAT_007dc745 = 1;
          if ((DAT_0077430a != -1) &&
             (((&DAT_0077f644)[(short)(&DAT_00598414)[DAT_0077430a] * 0x96] & 0x100) != 0)) {
            iVar7 = (short)(&DAT_00598414)[DAT_0077430a] * 0x20;
            if (*(short *)(&DAT_00776b04 + iVar7) == -1) {
              if (*(short *)(&DAT_00776b0c + iVar7) != -1) {
                DAT_007dcf88 = *(undefined2 *)
                                (DAT_005912a8 + 0x14 + *(short *)(&DAT_00776b0c + iVar7) * 0x498);
              }
            }
            else {
              DAT_007dcf88 = *(undefined2 *)
                              (DAT_005912a8 + 0x14 + *(short *)(&DAT_00776b04 + iVar7) * 0x498);
            }
          }
          uVar1 = *(undefined2 *)(DAT_005912a0 + 0x6c);
          uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6a);
          DAT_007354a6 = 0;
          FUN_004d17a0(DAT_00774ae4);
          FUN_004a3aa0();
          DAT_007dcf88 = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar1;
          *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar2;
          DAT_00596d20 = 1;
          FUN_0045d320();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00492c40();
          FUN_004d17a0(DAT_00774ae4);
          FUN_004cfdb0(DAT_00774ae4);
        }
        if (local_112 == 10) {
          FUN_004b68d0(3,0);
          FUN_004b68d0(5,0);
          FUN_004b68d0(1,0);
          FUN_004b68d0(2,0);
          sVar6 = 0;
          sVar8 = 0;
          iVar7 = 0;
          do {
            if ((*(char *)(DAT_005914b8 + iVar7) != '\0') &&
               ((*(ushort *)(DAT_005914b8 + 4 + iVar7) & 0x400) == 0)) {
              sVar6 = sVar6 + 1;
            }
            sVar8 = sVar8 + 1;
            iVar7 = iVar7 + 0x14;
          } while (sVar8 < 0x10);
          if (0 < sVar6) {
            FUN_00446150();
          }
          if (DAT_0077430a != -1) {
            FUN_004c6d50(&DAT_00774af4,(int)(short)((&DAT_00598414)[DAT_0077430a] + 4000));
            FUN_004444f0(1,(int)(short)(&DAT_00598414)[DAT_0077430a]);
          }
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00492c40();
          FUN_004d17a0(DAT_00774ae4);
          FUN_004cfdb0(DAT_00774ae4);
        }
        if (local_112 == 9) {
          FUN_004b68d0(3,0);
          FUN_004b68d0(5,0);
          FUN_004b68d0(1,0);
          FUN_004b68d0(2,0);
          FUN_00499c10();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00492c40();
          FUN_004d17a0(DAT_00774ae4);
          FUN_004cfdb0(DAT_00774ae4);
        }
      } while (!bVar3);
      if (DAT_007742d8 != 0) {
        FUN_004b9130(DAT_007742d8);
        DAT_007742d8 = 0;
      }
      if (DAT_00774aec != 0) {
        FUN_004d1b40(DAT_00774aec);
      }
      FUN_0046e8e0(DAT_00774ae4);
      DAT_00774ae4 = 0;
      return;
    }
    return;
  }
  if (DAT_00773eec == '\0') {
    local_110[0] = DAT_0056bd88;
    FUN_004cd1a0(local_110,0x7d2,0x15f);
    FUN_004d6070(local_110,&DAT_0056be24);
    FUN_004bbce0(0x10,local_214);
    FUN_0046d250(local_214);
    FUN_004d6070(local_110,local_214);
    FUN_004d6070(local_110,&DAT_0056be24);
    FUN_004cd1a0(local_110,0x7d2,0x160);
    FUN_004d6030(&DAT_00731b0c,local_110,0xfa);
    FUN_004982a0(0,0,0);
    FUN_004d17a0(DAT_007d2b78);
  }
  else {
    DAT_00773eec = '\0';
  }
  return;
}

