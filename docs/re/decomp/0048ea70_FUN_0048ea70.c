/* FindDialogIds auto-export 0048ea70 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048ea70(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  bool bVar6;
  bool bVar7;
  char cVar8;
  short sVar9;
  undefined4 uVar10;
  short sVar11;
  undefined1 *puVar12;
  short sVar13;
  int iVar14;
  short sVar15;
  int iVar16;
  int iVar17;
  float10 fVar18;
  undefined1 local_662 [2];
  undefined1 local_660 [4];
  undefined1 local_65c [10];
  ushort local_652;
  int local_650;
  short local_64a;
  uint local_648;
  uint local_644;
  int local_640;
  uint local_63c;
  undefined4 local_638;
  uint local_634;
  char local_62e;
  int local_62c;
  int local_628;
  short local_622;
  undefined4 uStack_620;
  undefined2 auStack_61c [510];
  float local_220;
  float local_21c;
  undefined1 local_214 [256];
  int local_114;
  undefined1 local_110 [256];
  
  local_62e = '\0';
  sVar9 = 0;
  do {
    iVar16 = (int)sVar9;
    uVar1 = (&DAT_005993b6)[iVar16];
    uVar2 = (&DAT_005993b8)[iVar16];
    *(undefined2 *)((int)&uStack_620 + iVar16 * 2) = (&DAT_005993b4)[iVar16];
    auStack_61c[iVar16 + -1] = uVar1;
    auStack_61c[iVar16] = uVar2;
    uVar1 = (&DAT_005993bc)[iVar16];
    uVar2 = (&DAT_005993be)[iVar16];
    uVar3 = (&DAT_005993c0)[iVar16];
    uVar4 = (&DAT_005993c2)[iVar16];
    sVar9 = sVar9 + 8;
    auStack_61c[iVar16 + 1] = (&DAT_005993ba)[iVar16];
    auStack_61c[iVar16 + 2] = uVar1;
    auStack_61c[iVar16 + 3] = uVar2;
    auStack_61c[iVar16 + 4] = uVar3;
    auStack_61c[iVar16 + 5] = uVar4;
  } while (sVar9 < 0x200);
  local_648 = (uint)*(ushort *)(DAT_005912a0 + 0x6c);
  local_644 = (uint)*(ushort *)(DAT_005912a0 + 0x6a);
  DAT_007d4b9e = -1;
  DAT_007d4ba2 = -1;
  DAT_007d4baa = 0;
  DAT_007d4c09 = 0;
  DAT_007d4c08 = 0;
  DAT_007d4c01 = '\0';
  DAT_007d4c00 = '\0';
  FUN_00462ec0();
  FUN_0046a220(DAT_005912ac);
  if (*(short *)(DAT_005912ac + 0x12) == 0) {
    DAT_007d4c0d = 1;
    sVar9 = 0;
    do {
      if (0 < *(short *)(DAT_005912ac + 0x16 + sVar9 * 2)) {
        DAT_007d4c0d = 0;
        break;
      }
      sVar9 = sVar9 + 1;
    } while (sVar9 < 8);
  }
  else {
    DAT_007d4c0d = 0;
  }
  bVar6 = false;
  sVar9 = 0;
  do {
    if ((&DAT_00597a14)[sVar9] != -1) {
      bVar6 = true;
      break;
    }
    sVar9 = sVar9 + 1;
  } while (sVar9 < 0x200);
  if (!bVar6) {
    FUN_004d6010(&DAT_00731b0c,&DAT_0056d0cc);
    FUN_004cd1a0(&DAT_00731b0c,0x7d2,0xce);
    FUN_004982a0(0,0,0);
    return;
  }
  DAT_007d4bf8 = 0;
  DAT_007d827a = 0xffff;
  DAT_00774308 = 6;
  DAT_00773eea = 0;
  sVar9 = FUN_004683b0(0x1e);
  iVar16 = FUN_004d5e10();
  DAT_00776af4 = sVar9 + iVar16 + 0x1e;
  DAT_007d2b84 = 0;
  DAT_007d2b84 = FUN_004cf760(0x3ea,FUN_00490c70,FUN_004903c0);
  if (DAT_007d2b84 == 0) {
    return;
  }
  DAT_007d4bd0 = FUN_004b9050(0x2136);
  uVar10 = FUN_004d17b0(DAT_007d2b78);
  uVar10 = FUN_004d17b0(DAT_007d2b84,uVar10);
  FUN_00461bc0(uVar10);
  FUN_004cf960(DAT_007d2b84,5,local_662,local_660,local_65c);
  thunk_FUN_008745b6(local_65c);
  FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
  uVar10 = FUN_004d17b0(DAT_007d2b84);
  FUN_0046e8b0(uVar10);
  FUN_004d17a0(DAT_007d2b84);
  FUN_004b68d0(0xff7f,0);
  FUN_004b6990(PTR_DAT_00575acc);
  FUN_00490c70();
  FUN_004d17b0(DAT_007d2b84);
  FUN_004d17b0(DAT_007d2b84);
  FUN_00448670(6);
  FUN_004cfdb0(DAT_007d2b84);
  do {
    if (DAT_00596d39 != '\0') {
      local_62e = '\x01';
    }
    FUN_00492f10(DAT_007d2b84,FUN_004903c0,&local_622,&local_652);
    if (local_622 == 1) {
      local_62e = '\x01';
    }
    if (local_622 == 2) {
      DAT_007354a6 = 0;
      FUN_004a3aa0();
      *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_648;
      *(undefined2 *)(DAT_005912a0 + 0x6a) = (undefined2)local_644;
      FUN_004d17a0(DAT_007d2b78);
      FUN_004cfdb0(DAT_007d2b78);
      FUN_00497430();
      FUN_004d17a0(DAT_007d2b84);
      FUN_004cfdb0(DAT_007d2b84);
    }
    if (local_622 == 0xd) {
      sVar15 = 0;
      sVar9 = 0;
      iVar16 = 0;
      do {
        if ((*(char *)(DAT_005914b8 + iVar16) != '\0') &&
           ((*(ushort *)(DAT_005914b8 + 4 + iVar16) & 0x400) == 0)) {
          sVar15 = sVar15 + 1;
        }
        sVar9 = sVar9 + 1;
        iVar16 = iVar16 + 0x14;
      } while (sVar9 < 0x10);
      if (0 < sVar15) {
        FUN_00446150();
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00497430();
        FUN_004d17a0(DAT_007d2b84);
        FUN_004cfdb0(DAT_007d2b78);
      }
    }
    if ((local_622 == 8) && (cVar8 = FUN_00448670(6), cVar8 != '\0')) {
      FUN_004d17a0(DAT_007d2b78);
      FUN_00497430();
      FUN_004d17a0(DAT_007d2b84);
    }
    if (local_622 == 7) {
      if (DAT_007d4b9e == -1) {
        DAT_007d4c00 = '\0';
      }
      else {
        DAT_007d4c00 = FUN_00491950((int)DAT_007d4b9e);
      }
      if ((DAT_007d4c00 != '\0') && (DAT_007d4b9e != -1)) {
        sVar9 = 1;
        if ((local_652 & 0x800) != 0) {
          FUN_0049d640(*(undefined4 *)(DAT_005912c8 + 0x24 + DAT_007d4b9e * 0x37c),DAT_007d4bbc,
                       (int)*(short *)(DAT_005912c8 + DAT_007d4b9e * 0x37c),
                       (int)*(short *)(DAT_005912a8 + 0x12 + *(short *)(DAT_005912a0 + 0x6c) * 0x498
                                      ));
          iVar16 = FUN_0046e910(DAT_007d4b9e * 0x37c + DAT_005912c8,
                                *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4);
          if (iVar16 < 1) {
            iVar16 = 32000;
          }
          else {
            iVar16 = *(int *)(DAT_005912a0 + 0xa0) / iVar16;
            if (32000 < iVar16) {
              iVar16 = 32000;
            }
          }
          sVar15 = *(short *)(DAT_005912c8 + 0x14 + DAT_007d4b9e * 0x37c);
          if (((short)(&DAT_005993b4)[DAT_007d4b9e] < sVar15) &&
             (iVar14 = (int)sVar15 - (int)(short)(&DAT_005993b4)[DAT_007d4b9e], iVar14 < iVar16)) {
            iVar16 = iVar14;
          }
          if (1 < iVar16) {
            FUN_004656a0((int)DAT_007d4b9e,0,&local_64a);
            if (local_64a < iVar16) {
              iVar16 = (int)local_64a;
            }
            iVar14 = (int)local_64a - (int)(short)(&DAT_005993b4)[DAT_007d4b9e];
            if (iVar14 < iVar16) {
              iVar16 = iVar14;
            }
          }
          if (1 < iVar16) {
            sVar9 = FUN_0049e8e0(iVar16,0);
            FUN_00490c70();
          }
        }
        sVar15 = 0;
        if (0 < sVar9) {
          do {
            if (DAT_007d4c00 != '\0') {
              FUN_0049d640(*(undefined4 *)(DAT_005912c8 + 0x24 + DAT_007d4b9e * 0x37c),DAT_007d4bbc,
                           (int)*(short *)(DAT_005912c8 + DAT_007d4b9e * 0x37c),
                           (int)*(short *)(DAT_005912a8 + 0x12 +
                                          *(short *)(DAT_005912a0 + 0x6c) * 0x498));
              iVar16 = FUN_0046e910(DAT_007d4b9e * 0x37c + DAT_005912c8,
                                    *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4);
              FUN_00427770((int)DAT_007d4b9e);
              *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - iVar16;
              iVar16 = DAT_007d4b9e * 0x37c + DAT_005912c8;
              FUN_00470220("purchasing outfit",iVar16 + 0x2a,1,(int)(short)(DAT_007d4b9e + 0x80),
                           iVar16 + 0x169);
              if (*(int *)(DAT_005912a0 + 0xa0) < 0) {
                FUN_00470390("warning: player\'s cash went below zero");
                *(undefined4 *)(DAT_005912a0 + 0xa0) = 0;
                sVar15 = sVar9;
              }
              FUN_00448020(DAT_007d4b9e * 0x37c + DAT_005912c8 + 0x169);
            }
            if (DAT_007d4b9e == -1) {
              DAT_007d4c00 = '\0';
            }
            else {
              DAT_007d4c00 = FUN_00491950((int)DAT_007d4b9e);
            }
            sVar15 = sVar15 + 1;
          } while (sVar15 < sVar9);
        }
        FUN_00463260();
        cVar8 = FUN_0046a220(DAT_005912ac);
        if (cVar8 != '\0') {
          DAT_007d4b9e = 0;
          DAT_007d4ba2 = -1;
          DAT_007d4baa = 0;
          DAT_007d4c01 = '\0';
          DAT_007d4c00 = '\0';
          FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
          FUN_004cfdb0(DAT_007d2b84);
          bVar6 = false;
          sVar9 = 0;
          do {
            if ((&DAT_00597a14)[sVar9] != -1) {
              bVar6 = true;
              break;
            }
            sVar9 = sVar9 + 1;
          } while (sVar9 < 0x200);
          if (!bVar6) {
            local_62e = '\x01';
          }
        }
        FUN_004cfdb0(DAT_007d2b84);
        DAT_007d4c04 = 1;
        if ((short)(&DAT_005993b4)[DAT_007d4b9e] < 1) {
          DAT_007d4c01 = '\0';
        }
        else if ((*(ushort *)(DAT_005912c8 + 0x16 + DAT_007d4b9e * 0x37c) & 8) == 0) {
          DAT_007d4c01 = '\x01';
        }
        else {
          DAT_007d4c01 = '\0';
        }
        DAT_00596d22 = 1;
        FUN_0045d320();
        FUN_004d17a0(DAT_007d2b84);
        FUN_0049fbb0(0xffffffff);
      }
    }
    if ((local_622 == 4) && (DAT_007d4c01 != '\0')) {
      local_638 = 1;
      if ((local_652 & 0x800) != 0) {
        iVar16 = (int)(short)(&DAT_005993b4)[DAT_007d4b9e];
        if (32000 < iVar16) {
          iVar16 = 32000;
        }
        if (1 < iVar16) {
          local_638 = FUN_0049e8e0(iVar16,1);
          FUN_00490c70();
        }
      }
      bVar6 = false;
      local_628 = 0;
      if (0 < (short)local_638) {
        local_650 = (int)(short)local_638;
        local_640 = local_650 + -1;
        do {
          if (((DAT_007d4c01 != '\0') &&
              (iVar16 = FUN_0046e950(DAT_007d4b9e * 0x37c + DAT_005912c8,
                                     *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4),
              iVar16 < 0)) && (iVar14 = FUN_00463470(), iVar14 + iVar16 < 0)) {
            if (!bVar6) {
              FUN_004b8ca0(local_110,0x7d2,0xcf);
              FUN_0046d250(local_110);
              FUN_004d6010(&DAT_00731b0c,local_110);
              FUN_004982a0(0,0,0);
              bVar6 = true;
            }
            DAT_007d4c01 = '\0';
          }
          if (DAT_007d4c01 != '\0') {
            sVar9 = 0;
            local_114 = (int)(short)local_628;
            do {
              iVar16 = (int)DAT_007d4b9e;
              iVar14 = (int)sVar9;
              iVar17 = iVar16 * 0x1be + iVar14;
              if (((*(short *)(DAT_005912c8 + 4 + iVar17 * 2) == 0x1b) &&
                  (sVar15 = *(short *)(DAT_005912c8 + 0xc + iVar17 * 2), 0x7f < sVar15)) &&
                 ((sVar15 < 0x280 &&
                  (iVar17 = *(short *)(DAT_005912c8 + 0xc + (iVar16 * 0x1be + iVar14) * 2) + -0x80,
                  sVar15 = (&DAT_005993b4)[iVar17] -
                           ((&DAT_005993b4)[iVar16] - (short)local_650) *
                           *(short *)(DAT_005912c8 + 0x14 + iVar17 * 0x37c), 0 < sVar15)))) {
                if (!bVar6) {
                  local_110[0] = DAT_0056d0cc;
                  FUN_004cd1a0(local_110,0x7d2,0xd0);
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  if (sVar15 < 4) {
                    FUN_00465d90((int)sVar15,local_110,0);
                  }
                  else {
                    FUN_00465c10((int)sVar15,local_110);
                  }
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  if (sVar15 < 2) {
                    puVar12 = &DAT_0063cccc +
                              (*(short *)(DAT_005912c8 + 0xc + (DAT_007d4b9e * 0x1be + iVar14) * 2)
                              + -0x80) * 0x100;
                  }
                  else {
                    puVar12 = &DAT_0065cccc +
                              (*(short *)(DAT_005912c8 + 0xc + (DAT_007d4b9e * 0x1be + iVar14) * 2)
                              + -0x80) * 0x100;
                  }
                  FUN_0046eeb0(local_214,puVar12);
                  FUN_0046d250(local_214);
                  FUN_004d6070(local_110,local_214);
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  FUN_004cd1a0(local_110,0x7d2,0xd4);
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  if (local_114 < local_640) {
                    puVar12 = &DAT_0065cccc + DAT_007d4b9e * 0x100;
                  }
                  else {
                    puVar12 = &DAT_0063cccc + DAT_007d4b9e * 0x100;
                  }
                  FUN_0046eeb0(local_214,puVar12);
                  FUN_0046d250(local_214);
                  FUN_004d6070(local_110,local_214);
                  FUN_004d6070(local_110,&DAT_0056d0c8);
                  FUN_004d6010(&DAT_00731b0c,local_110);
                  FUN_004982a0(0,0,0);
                  bVar6 = true;
                }
                DAT_007d4c01 = '\0';
              }
              sVar9 = sVar9 + 1;
            } while (sVar9 < 4);
            sVar9 = 0;
            local_634 = 0xffffffff;
            do {
              if (*(short *)(DAT_005912c8 + DAT_007d4b9e * 0x37c + 4 + sVar9 * 2) == 1) {
                local_634 = (uint)*(ushort *)
                                   (DAT_005912c8 + 0xc + (DAT_007d4b9e * 0x1be + (int)sVar9) * 2);
                break;
              }
              sVar9 = sVar9 + 1;
            } while (sVar9 < 4);
            if (((short)local_634 != -1) &&
               (iVar16 = (short)local_634 * 200, 0 < *(short *)(DAT_005912b4 + 0x1e + iVar16))) {
              sVar9 = *(short *)(DAT_005912b4 + 8 + iVar16);
              if ((sVar9 < 0) || ((0xff < sVar9 || (*(short *)(DAT_005912b4 + 6 + iVar16) == 99))))
              {
                uVar5 = *(ushort *)(DAT_005912a0 + 0xd0 + iVar16);
              }
              else {
                uVar5 = *(ushort *)(DAT_005912a0 + 0xd0 + sVar9 * 200);
              }
              local_63c = (uint)uVar5;
              if (*(short *)(DAT_005912b4 + 6 + iVar16) == 99) {
                sVar9 = 1;
                iVar14 = 0xc948;
                do {
                  if ((((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
                       (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) &&
                      (*(short *)(DAT_005912a0 + 0x88 + iVar14) == 5)) &&
                     (((int)*(short *)(DAT_005912a0 + 0x76 + iVar14) ==
                       *(short *)(iVar16 + 8 + DAT_005912b4) + -0x80 &&
                      (cVar8 = FUN_004687b0(DAT_005912a0 + iVar14), cVar8 == '\0')))) {
                    local_63c = local_63c + 1;
                  }
                  sVar9 = sVar9 + 1;
                  iVar14 = iVar14 + 0xc948;
                } while (sVar9 < 0x40);
              }
              iVar14 = (uint)(ushort)(&DAT_005993b4)[DAT_007d4b9e] - (local_114 + 1);
              local_62c = local_63c -
                          CONCAT22((short)((uint)iVar14 >> 0x10),
                                   (short)iVar14 * *(short *)(DAT_005912b4 + 0x1e + iVar16));
              if ((0 < (short)local_62c) && (0 < (short)local_63c)) {
                if (!bVar6) {
                  local_110[0] = DAT_0056d0cc;
                  FUN_004cd1a0(local_110,0x7d2,0xd0);
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  if ((short)local_62c < 4) {
                    FUN_00465d90((int)(short)local_62c,local_110,0);
                  }
                  else {
                    FUN_00465c10((int)(short)local_62c,local_110);
                  }
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  sVar15 = 0;
                  iVar16 = 0;
                  sVar9 = -1;
                  do {
                    sVar11 = 0;
                    do {
                      iVar14 = DAT_005912c8 + iVar16 * 2;
                      if ((*(short *)(iVar14 + 4 + sVar11 * 2) == 3) &&
                         (sVar13 = sVar15, (short)local_634 == *(short *)(iVar14 + 0xc + sVar11 * 2)
                         )) break;
                      sVar11 = sVar11 + 1;
                      sVar13 = sVar9;
                    } while (sVar11 < 4);
                    if (sVar13 != -1) break;
                    sVar15 = sVar15 + 1;
                    iVar16 = iVar16 + 0x1be;
                    sVar9 = sVar13;
                  } while (sVar15 < 0x200);
                  if (sVar13 == -1) {
                    if ((short)local_62c < 2) {
                      uVar10 = 0xd1;
                    }
                    else {
                      uVar10 = 0xd2;
                    }
                    FUN_004cd1a0(local_110,0x7d2,uVar10);
                    FUN_004d6070(local_110,&DAT_0056d0c4);
                    FUN_004cd1a0(local_110,0x7d2,0xd3);
                  }
                  else {
                    if ((short)local_62c < 2) {
                      puVar12 = &DAT_0063cccc + sVar13 * 0x100;
                    }
                    else {
                      puVar12 = &DAT_0065cccc + sVar13 * 0x100;
                    }
                    FUN_0046eeb0(local_214,puVar12);
                    FUN_0046d250(local_214);
                    FUN_004d6070(local_110,local_214);
                  }
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  FUN_004cd1a0(local_110,0x7d2,0xd4);
                  FUN_004d6070(local_110,&DAT_0056d0c4);
                  if (local_114 < local_640) {
                    puVar12 = &DAT_0065cccc + DAT_007d4b9e * 0x100;
                  }
                  else {
                    puVar12 = &DAT_0063cccc + DAT_007d4b9e * 0x100;
                  }
                  FUN_0046eeb0(local_214,puVar12);
                  FUN_0046d250(local_214);
                  FUN_004d6070(local_110,local_214);
                  FUN_004d6070(local_110,&DAT_0056d0c8);
                  FUN_004d6010(&DAT_00731b0c,local_110);
                  FUN_004982a0(0,0,0);
                  bVar6 = true;
                }
                DAT_007d4c01 = '\0';
              }
            }
          }
          if (DAT_007d4c01 != '\0') {
            FUN_0049d640(*(undefined4 *)(DAT_005912c8 + 0x24 + DAT_007d4b9e * 0x37c),DAT_007d4bbc,
                         (int)*(short *)(DAT_005912c8 + DAT_007d4b9e * 0x37c),
                         (int)*(short *)(DAT_005912a8 + 0x12 +
                                        *(short *)(DAT_005912a0 + 0x6c) * 0x498));
            iVar16 = FUN_0046e910(DAT_007d4b9e * 0x37c + DAT_005912c8,
                                  *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4);
            if ((short)(&DAT_005993b4)[DAT_007d4b9e] <=
                (short)*(undefined4 *)((int)&uStack_620 + DAT_007d4b9e * 2)) {
              local_220 = (float)iVar16 * (float)_DAT_00575940;
              local_114 = (int)ROUND(local_220);
              local_21c = local_220 - (float)local_114;
              if ((int)local_220 < 0) {
                iVar16 = local_114 + (uint)(0 < (int)local_21c);
              }
              else {
                iVar16 = local_114 - (uint)(0x80000000 < (uint)local_21c);
              }
            }
            iVar14 = FUN_00463470();
            (&DAT_005993b4)[DAT_007d4b9e] = (&DAT_005993b4)[DAT_007d4b9e] + -1;
            iVar17 = FUN_00463470();
            if ((iVar17 < 0) && (-1 < iVar14)) {
              (&DAT_005993b4)[DAT_007d4b9e] = (&DAT_005993b4)[DAT_007d4b9e] + 1;
              FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
              break;
            }
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) + iVar16;
            sVar9 = 0;
            do {
              if ((short)(&DAT_005993b4)[DAT_007d4b9e] < 1) {
                iVar16 = DAT_005912c8 + DAT_007d4b9e * 0x37c;
                if ((*(short *)(iVar16 + 4 + sVar9 * 2) == 1) &&
                   (*(short *)(DAT_005912a0 + 0x72) == *(short *)(iVar16 + 0xc + sVar9 * 2))) {
                  *(undefined2 *)(DAT_005912a0 + 0x72) = 0xffff;
                  DAT_00596d23 = 1;
                  break;
                }
              }
              sVar9 = sVar9 + 1;
            } while (sVar9 < 4);
            iVar16 = DAT_007d4b9e * 0x37c + DAT_005912c8;
            FUN_00470220("selling outfit",iVar16 + 0x2a,1,(int)(short)(DAT_007d4b9e + 0x80),
                         iVar16 + 0x268);
            FUN_00448020(DAT_007d4b9e * 0x37c + DAT_005912c8 + 0x268);
            FUN_00463260();
            cVar8 = FUN_0046a220(DAT_005912ac);
            if (cVar8 != '\0') {
              DAT_007d4b9e = 0;
              DAT_007d4ba2 = -1;
              DAT_007d4baa = 0;
              DAT_007d4c01 = 0;
              DAT_007d4c00 = '\0';
              FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
              FUN_004cfdb0(DAT_007d2b84);
              bVar7 = false;
              local_628 = 0;
              do {
                if ((&DAT_00597a14)[(short)local_628] != -1) {
                  bVar7 = true;
                  break;
                }
                local_628 = local_628 + 1;
              } while ((short)local_628 < 0x200);
              if (!bVar7) {
                local_62e = '\x01';
              }
            }
          }
          if ((DAT_007d4b9e == -1) || ((short)(&DAT_005993b4)[DAT_007d4b9e] < 1)) {
            DAT_007d4c01 = '\0';
          }
          else if ((*(ushort *)(DAT_005912c8 + 0x16 + DAT_007d4b9e * 0x37c) & 8) == 0) {
            DAT_007d4c01 = '\x01';
          }
          else {
            DAT_007d4c01 = '\0';
          }
          local_628 = local_628 + 1;
        } while ((short)local_628 < (short)local_638);
      }
      if (DAT_007d4b9e == -1) {
        DAT_007d4c00 = '\0';
      }
      else {
        DAT_007d4c00 = FUN_00491950((int)DAT_007d4b9e);
      }
      FUN_004cfdb0(DAT_007d2b84);
      DAT_007d4c04 = 1;
      DAT_00596d22 = 1;
      FUN_0045d320();
      FUN_004d17a0(DAT_007d2b84);
      FUN_0049fbb0(0xffffffff);
    }
    if ((local_622 == 10) && (3 < DAT_007d4baa)) {
      DAT_007d4baa = DAT_007d4baa + -4;
      if ((DAT_007d4ba2 < 0) || (0xf < DAT_007d4ba2)) {
        DAT_007d4ba2 = -1;
        DAT_007d4b9e = -1;
        FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
      }
      else {
        DAT_007d4ba2 = DAT_007d4ba2 + 4;
        DAT_007d4b9e = (&DAT_00597a14)[(int)DAT_007d4ba2 + (int)DAT_007d4baa];
        FUN_004c6d50(&DAT_007d2b9c,(int)(short)(DAT_007d4b9e + 3000));
      }
      FUN_004d17a0(DAT_007d2b84);
      FUN_004cfdb0(DAT_007d2b84);
    }
    if (local_622 == 0xb) {
      sVar15 = 0;
      sVar9 = 0;
      do {
        if ((&DAT_00597a14)[sVar15] != -1) {
          sVar9 = sVar9 + 1;
        }
        sVar15 = sVar15 + 1;
      } while (sVar15 < 0x200);
      if ((int)DAT_007d4baa < sVar9 + -0x14) {
        DAT_007d4baa = DAT_007d4baa + 4;
        if (DAT_007d4ba2 < 4) {
          DAT_007d4ba2 = -1;
          DAT_007d4b9e = -1;
          FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
        }
        else {
          DAT_007d4ba2 = DAT_007d4ba2 + -4;
          DAT_007d4b9e = (&DAT_00597a14)[(int)DAT_007d4ba2 + (int)DAT_007d4baa];
          FUN_004c6d50(&DAT_007d2b9c,(int)(short)(DAT_007d4b9e + 3000));
        }
        FUN_004d17a0(DAT_007d2b84);
        FUN_004cfdb0(DAT_007d2b84);
      }
    }
    if (local_62e != '\0') {
      sVar9 = FUN_00463a20(DAT_005912a0);
      if ((byte)((float)(int)sVar9 < *(float *)(DAT_005912a0 + 0x38) |
                (byte)((ushort)((ushort)(NAN((float)(int)sVar9) ||
                                        NAN(*(float *)(DAT_005912a0 + 0x38))) << 10) >> 8)) == 1) {
        *(float *)(DAT_005912a0 + 0x38) = (float)(int)sVar9;
        DAT_00596d24 = 1;
      }
      local_114 = (int)sVar9;
      fVar18 = (float10)FUN_00463550(DAT_005912a0);
      local_220 = (float)fVar18;
      local_21c = (float)(fVar18 - (float10)(int)ROUND(fVar18));
      if ((int)local_220 < 0) {
        uVar5 = (ushort)(0 < (int)local_21c);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)local_21c);
      }
      sVar9 = (short)(int)ROUND(fVar18) + uVar5;
      if ((byte)((float)(int)sVar9 < *(float *)(DAT_005912a0 + 0x54) |
                (byte)((ushort)((ushort)(NAN((float)(int)sVar9) ||
                                        NAN(*(float *)(DAT_005912a0 + 0x54))) << 10) >> 8)) == 1) {
        *(float *)(DAT_005912a0 + 0x54) = (float)(int)sVar9;
        DAT_00596d21 = 1;
      }
      local_114 = (int)sVar9;
      fVar18 = (float10)FUN_004637a0(DAT_005912a0);
      local_220 = (float)fVar18;
      local_21c = (float)(fVar18 - (float10)(int)ROUND(fVar18));
      if ((int)local_220 < 0) {
        uVar5 = (ushort)(0 < (int)local_21c);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)local_21c);
      }
      sVar9 = (short)(int)ROUND(fVar18) + uVar5;
      if ((byte)((float)(int)sVar9 < *(float *)(DAT_005912a0 + 0x58) |
                (byte)((ushort)((ushort)(NAN((float)(int)sVar9) ||
                                        NAN(*(float *)(DAT_005912a0 + 0x58))) << 10) >> 8)) == 1) {
        *(float *)(DAT_005912a0 + 0x58) = (float)(int)sVar9;
        DAT_00596d21 = 1;
      }
      local_114 = (int)sVar9;
      sVar9 = 0;
      iVar16 = 0;
      do {
        if ((0 < (short)(&DAT_005993b4)[sVar9]) &&
           ((*(ushort *)(DAT_005912c8 + 0x16 + iVar16) & 0x10) != 0)) {
          (&DAT_005993b4)[sVar9] = 0;
        }
        sVar9 = sVar9 + 1;
        iVar16 = iVar16 + 0x37c;
      } while (sVar9 < 0x200);
      FUN_00463260();
      FUN_0046e8e0(DAT_007d2b84);
      DAT_007d2b84 = 0;
      if (DAT_007d4bd0 != 0) {
        FUN_004b9130(DAT_007d4bd0);
        DAT_007d4bd0 = 0;
      }
      if (DAT_007d4bf8 != 0) {
        FUN_004b9130(DAT_007d4bf8);
        DAT_007d4bf8 = 0;
      }
      FUN_00477c10(DAT_00596d10);
      FUN_0046bbf0();
      FUN_004b6b90(*(int *)(DAT_00596d10 + 0x14) + 0x22);
      FUN_004b6990(PTR_DAT_00575acc);
      FUN_0045d0a0(0);
      FUN_00477c70(DAT_00596d10);
      iVar16 = DAT_005912a0;
      *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_648;
      *(undefined2 *)(iVar16 + 0x6a) = (undefined2)local_644;
      DAT_00596d20 = 1;
      FUN_00448660();
      return;
    }
  } while( true );
}

