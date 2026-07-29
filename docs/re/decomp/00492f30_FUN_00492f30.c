/* FindDialogIds auto-export 00492f30 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00492f30(void)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  short unaff_BP;
  uint uVar8;
  short sVar9;
  float10 fVar10;
  undefined4 uVar11;
  undefined1 local_33c [4];
  char local_338;
  undefined1 local_336 [2];
  undefined1 local_334 [256];
  uint local_234;
  float local_230;
  float local_22c;
  uint local_228;
  undefined1 local_224 [256];
  int local_124;
  int local_120;
  undefined1 local_11c [256];
  undefined2 local_1c;
  undefined2 local_1a;
  undefined2 local_18;
  undefined2 uStack_16;
  short local_12;
  
  FUN_00469e90(DAT_005912ac);
  bVar1 = true;
  sVar3 = 0;
  do {
    if ((&DAT_00597e14)[sVar3] != -1) {
      bVar1 = false;
      break;
    }
    sVar3 = sVar3 + 1;
  } while (sVar3 < 0x300);
  if (bVar1) {
    DAT_00731b0c = DAT_0056d0cc;
    if (DAT_007d4bae == 0) {
      uVar11 = 0xdf;
    }
    else {
      uVar11 = 0xe0;
    }
    FUN_004cd1a0(&DAT_00731b0c,0x7d2,uVar11);
    FUN_004982a0(0,0,0);
    return;
  }
  FUN_00477c70(DAT_00596d10);
  DAT_007d4ba0 = -1;
  DAT_007d4ba6 = 0xffff;
  DAT_007d4ba8 = 0xffff;
  DAT_007d4bac = 0;
  DAT_007d4c00 = '\0';
  local_228 = (uint)*(ushort *)(DAT_005912a0 + 0x6c);
  local_234 = (uint)*(ushort *)(DAT_005912a0 + 0x6a);
  DAT_007d4bf8 = 0;
  DAT_007d827a = 0xffff;
  DAT_00774308 = 5;
  DAT_00773eea = 0;
  sVar3 = FUN_004683b0(0x1e);
  iVar5 = FUN_004d5e10();
  DAT_00776af4 = sVar3 + iVar5 + 0x1e;
  DAT_007d2b8c = 0;
  DAT_007d2b8c = FUN_004cf760(0x3ec,FUN_004948b0,FUN_00493fc0);
  if (DAT_007d2b8c == 0) {
    return;
  }
  DAT_007d4bcc = FUN_004b9050(0x2135);
  uVar11 = FUN_004d17b0(DAT_007d2b78);
  uVar11 = FUN_004d17b0(DAT_007d2b8c,uVar11);
  FUN_00461bc0(uVar11);
  FUN_004cf960(DAT_007d2b8c,5,local_336,local_33c,&local_1c);
  thunk_FUN_008745b6(&local_1c);
  FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
  uVar11 = FUN_004d17b0(DAT_007d2b8c);
  FUN_0046e8b0(uVar11);
  FUN_004d17a0(DAT_007d2b8c);
  FUN_004b68d0(0xff7f,0);
  FUN_004b6990(PTR_DAT_00575acc);
  FUN_004948b0();
  FUN_004d17b0(DAT_007d2b8c);
  FUN_004d17b0(DAT_007d2b8c);
  if (DAT_007d4bae == 0) {
    FUN_00448670(5);
  }
  FUN_004cfdb0(DAT_007d2b8c);
  FUN_004cf960(DAT_007d2b8c,8,local_336,local_33c,&local_1c);
  bVar1 = false;
  do {
    if (DAT_00596d39 != '\0') {
      bVar1 = true;
    }
    FUN_00492f10(DAT_007d2b8c,FUN_00493fc0,&local_12,0);
    sVar3 = DAT_007d4ba0;
    if (local_12 == 1) {
      if (DAT_007d4ba0 == -1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        unaff_BP = sVar3;
        if (DAT_007d4c00 == '\0') {
          FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
        }
        else if (DAT_007d4bae == 0) {
          FUN_004cfdb0(DAT_007d2b8c);
          FUN_004d6010(local_224,&DAT_0056d0cc);
          FUN_004cd1a0(local_224,0x7d2,0x78);
          FUN_004d6070(local_224,&DAT_0056d0c4);
          iVar5 = (int)sVar3;
          FUN_004d6030(local_11c,&DAT_005a9bcc + iVar5 * 0x100,200);
          FUN_0046d250(local_11c);
          FUN_004d6070(local_224,local_11c);
          FUN_004d6070(local_224,&DAT_0056d0d4);
          FUN_0046d380(local_224);
          FUN_0046eeb0(local_11c,iVar5 * 0xabc + DAT_005912a4 + 0x6c);
          FUN_0046d250(local_11c);
          FUN_004d6070(local_11c,&DAT_0056d0c4);
          sVar9 = 0;
          do {
            sVar4 = FUN_004683b0(9,local_334);
            FUN_004bbce0(sVar4 + 1);
            FUN_0046d250(local_334);
            FUN_004d6070(local_11c,local_334);
            sVar9 = sVar9 + 1;
          } while (sVar9 < 3);
          FUN_0046d380(local_11c);
          local_338 = FUN_00497900(local_224,local_11c,0x40);
          FUN_004d17a0(DAT_007d2b8c);
          FUN_004cfdb0(DAT_007d2b8c);
          if (local_338 != '\0') {
            DAT_007d4c05 = 1;
            uVar11 = FUN_00469100(DAT_007d4bbc,
                                  (int)*(short *)(DAT_005912a4 + 10 +
                                                 *(short *)(DAT_005912a0 + 0x76) * 0xabc),
                                  (int)*(short *)(DAT_005912a8 + 0x12 +
                                                 *(short *)(DAT_005912a0 + 0x6c) * 0x498));
            uVar11 = FUN_0049d640(uVar11);
            iVar7 = FUN_0049d640(uVar11,DAT_007d4bc0,
                                 (int)*(short *)(DAT_005912a4 + 10 +
                                                *(short *)(DAT_005912a0 + 0x76) * 0xabc),
                                 (int)*(short *)(DAT_005912a8 + 0x12 +
                                                *(short *)(DAT_005912a0 + 0x6c) * 0x498));
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) + iVar7;
            iVar7 = *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4;
            FUN_00470220("retiring ship",iVar7 + 0x6c,1,
                         (int)(short)(*(short *)(DAT_005912a0 + 0x76) + 0x80),iVar7 + 0x4e8);
            FUN_00448020(*(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4 + 0x4e8);
            *(short *)(DAT_005912a0 + 0x76) = sVar3;
            iVar5 = FUN_0049d640(*(undefined4 *)(DAT_005912a4 + 0x58 + iVar5 * 0xabc),DAT_007d4bc0,
                                 (int)*(short *)(DAT_005912a4 + 10 + iVar5 * 0xabc),
                                 (int)*(short *)(DAT_005912a8 + 0x12 +
                                                *(short *)(DAT_005912a0 + 0x6c) * 0x498));
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - iVar5;
            FUN_0046eeb0(&DAT_00599acc,&DAT_007d4c0e);
            FUN_004665f0(&DAT_00599acc);
            sVar3 = 1;
            iVar5 = 0xc948;
            do {
              if (((*(char *)(DAT_005912a0 + 0xb8 + iVar5) != '\0') &&
                  (*(short *)(DAT_005912a0 + 0x9a + iVar5) == 0)) &&
                 (*(short *)(DAT_005912a0 + 0x88 + iVar5) == 5)) {
                *(undefined1 *)(DAT_005912a0 + 0xb8 + iVar5) = 0;
              }
              sVar3 = sVar3 + 1;
              iVar5 = iVar5 + 0xc948;
            } while (sVar3 < 0x40);
            sVar3 = 0;
            iVar5 = 0;
            do {
              bVar1 = false;
              sVar9 = 0;
              iVar7 = 0;
              do {
                if (((*(short *)(DAT_005912c8 + 4 + iVar7) == 1) &&
                    (sVar3 == *(short *)(DAT_005912c8 + 0xc + iVar7))) &&
                   (*(char *)(DAT_005912c8 + 0x378 + iVar7) != '\0')) {
                  bVar1 = true;
                  break;
                }
                sVar9 = sVar9 + 1;
                iVar7 = iVar7 + 0x37c;
              } while (sVar9 < 0x200);
              if (!bVar1) {
                *(undefined2 *)(DAT_005912a0 + 200 + iVar5) = 0;
                *(undefined2 *)(DAT_005912a0 + 0xd0 + iVar5) = 0;
              }
              sVar3 = sVar3 + 1;
              iVar5 = iVar5 + 200;
            } while (sVar3 < 0x100);
            sVar3 = 0;
            iVar5 = 0;
            do {
              if (*(char *)(DAT_005912c8 + 0x378 + iVar5) == '\0') {
                (&DAT_005993b4)[sVar3] = 0;
              }
              sVar3 = sVar3 + 1;
              iVar5 = iVar5 + 0x37c;
            } while (sVar3 < 0x200);
            sVar3 = 0;
            do {
              iVar5 = (int)sVar3 + *(short *)(DAT_005912a0 + 0x76) * 0x55e;
              sVar9 = *(short *)(DAT_005912a4 + 0x24 + iVar5 * 2);
              if (0 < sVar9) {
                (&DAT_005993b4)[*(short *)(DAT_005912a4 + 0x14 + iVar5 * 2)] =
                     (&DAT_005993b4)[*(short *)(DAT_005912a4 + 0x14 + iVar5 * 2)] + sVar9;
              }
              sVar3 = sVar3 + 1;
            } while (sVar3 < 8);
            FUN_00463260();
            sVar3 = 0;
            iVar5 = 0;
            do {
              sVar9 = *(short *)(DAT_005912a4 + 0x5e8 +
                                (*(short *)(DAT_005912a0 + 0x76) * 0x55e + (int)sVar3) * 2);
              if (*(short *)(DAT_005912a0 + 200 + iVar5) < sVar9) {
                *(short *)(DAT_005912a0 + 200 + iVar5) = sVar9;
              }
              sVar9 = *(short *)(DAT_005912a4 + 0x7e8 +
                                (*(short *)(DAT_005912a0 + 0x76) * 0x55e + (int)sVar3) * 2);
              if (0 < sVar9) {
                sVar4 = *(short *)(DAT_005912b4 + 8 + iVar5);
                if (((sVar4 < 0) || (0xff < sVar4)) || (*(short *)(DAT_005912b4 + 6 + iVar5) == 99))
                {
                  sVar4 = sVar3;
                }
                if (*(short *)(DAT_005912a0 + 0xd0 + sVar4 * 200) < sVar9) {
                  *(short *)(DAT_005912a0 + 0xd0 + sVar4 * 200) = sVar9;
                }
              }
              sVar3 = sVar3 + 1;
              iVar5 = iVar5 + 200;
            } while (sVar3 < 0x100);
            FUN_00469810(0);
            iVar5 = *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4;
            FUN_00470220("purchasing ship",iVar5 + 0x6c,1,
                         (int)(short)(*(short *)(DAT_005912a0 + 0x76) + 0x80),iVar5 + 0x1eb);
            FUN_00448020(*(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4 + 0x1eb);
            *(undefined2 *)(DAT_005912a0 + 0x70) = 0xffff;
            *(undefined2 *)(DAT_005912a0 + 0x72) = 0xffff;
            DAT_00733b4e = 0;
            DAT_00733b4c = 0;
            DAT_00733b4a = 0;
            DAT_00596d23 = 1;
            DAT_00596d20 = 1;
            DAT_00596d26 = 1;
            DAT_00596d22 = 1;
            fVar10 = (float10)FUN_00463550(DAT_005912a0);
            *(float *)(DAT_005912a0 + 0x54) = (float)fVar10;
            fVar10 = (float10)FUN_004637a0(DAT_005912a0);
            *(float *)(DAT_005912a0 + 0x58) = (float)fVar10;
            sVar3 = FUN_00463a20(DAT_005912a0);
            *(float *)(DAT_005912a0 + 0x38) = (float)(int)sVar3;
            *(float *)(DAT_005912a0 + 0x18) = (float)(int)*(short *)(DAT_005912ac + 4);
            local_120 = (int)*(short *)(DAT_005912ac + 6);
            *(float *)(DAT_005912a0 + 0x1c) = (float)local_120;
            DAT_00596d22 = 1;
            FUN_004cda50();
            FUN_0045d320();
            FUN_004d17a0(DAT_007d2b8c);
            bVar1 = true;
          }
          sVar3 = FUN_004683b0(100);
          *(short *)(DAT_005912a4 + 0xa2c + DAT_007d4ba0 * 0xabc) = sVar3 + 1;
          FUN_004d17a0(DAT_007d2b8c);
          FUN_004cfdb0(DAT_007d2b8c);
        }
        else {
          local_120 = FUN_0049d640(*(undefined4 *)(DAT_005912a4 + 0x58 + DAT_007d4ba0 * 0xabc),
                                   DAT_007d4bc0,
                                   (int)*(short *)(DAT_005912a4 + 10 + DAT_007d4ba0 * 0xabc),
                                   (int)*(short *)(DAT_005912a8 + 0x12 +
                                                  *(short *)(DAT_005912a0 + 0x6c) * 0x498));
          iVar5 = DAT_005912a0;
          local_230 = (float)*(int *)(DAT_005912a0 + 0xa0) - (float)local_120 * (float)_DAT_00575950
          ;
          *(int *)(DAT_005912a0 + 0xa0) = (int)ROUND(local_230);
          local_22c = local_230 - (float)*(int *)(iVar5 + 0xa0);
          if ((int)local_230 < 0) {
            uVar8 = (uint)(0 < (int)local_22c);
          }
          else {
            uVar8 = -(uint)(0x80000000 < (uint)local_22c);
          }
          *(uint *)(iVar5 + 0xa0) = *(int *)(iVar5 + 0xa0) + uVar8;
          DAT_00596d22 = 1;
          FUN_00422400((int)DAT_007d4ba0,(int)*(short *)(DAT_005912a0 + 0x6c));
          sVar3 = FUN_004683b0(100);
          *(short *)(DAT_005912a4 + 0xa2a + DAT_007d4ba0 * 0xabc) = sVar3 + 1;
          bVar1 = true;
        }
      }
    }
    if (local_12 == 3) {
      local_228 = (uint)*(ushort *)(DAT_005912a0 + 0x6c);
      local_234 = (uint)*(ushort *)(DAT_005912a0 + 0x6a);
      DAT_007354a6 = 0;
      FUN_004a3aa0();
      *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_228;
      *(undefined2 *)(DAT_005912a0 + 0x6a) = (undefined2)local_234;
      FUN_004d17a0(DAT_007d2b78);
      FUN_004cfdb0(DAT_007d2b78);
      FUN_00497430();
      FUN_004d17a0(DAT_007d2b8c);
      FUN_004cfdb0(DAT_007d2b8c);
    }
    if (local_12 == 4) {
      FUN_00499c10();
      FUN_004d17a0(DAT_007d2b78);
      FUN_004cfdb0(DAT_007d2b78);
      FUN_00497430();
      FUN_004d17a0(DAT_007d2b8c);
      FUN_004cfdb0(DAT_007d2b8c);
    }
    if ((local_12 == 8) && (DAT_007d4bae == 0)) {
      cVar2 = FUN_00448670(5);
      if (cVar2 != '\0') {
        FUN_004d17a0(DAT_007d2b78);
        FUN_00497430();
        FUN_004d17a0(DAT_007d2b8c);
        FUN_004948b0();
      }
    }
    if (local_12 == 0xb) {
      unaff_BP = 0;
      sVar3 = 0;
      iVar5 = 0;
      do {
        if ((*(char *)(DAT_005914b8 + iVar5) != '\0') &&
           ((*(ushort *)(DAT_005914b8 + 4 + iVar5) & 0x400) == 0)) {
          unaff_BP = unaff_BP + 1;
        }
        sVar3 = sVar3 + 1;
        iVar5 = iVar5 + 0x14;
      } while (sVar3 < 0x10);
      if (0 < unaff_BP) {
        FUN_00446150();
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00492c40();
        FUN_004d17a0(DAT_007d2b8c);
        FUN_004cfdb0(DAT_007d2b8c);
      }
    }
    if ((local_12 == 10) && (DAT_007d4ba0 != -1)) {
      FUN_004948b0();
      FUN_004956a0((int)DAT_007d4ba0);
      FUN_004d17a0(DAT_007d2b8c);
      FUN_004cfdb0(DAT_007d2b8c);
    }
    if ((local_12 == 0xc) && (3 < DAT_007d4bac)) {
      DAT_007d4bac = DAT_007d4bac + -4;
      DAT_007d4ba6 = 0xffff;
      DAT_007d4ba0 = -1;
      FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
      FUN_0049dab0();
      FUN_004cfdb0(DAT_007d2b8c);
    }
    if (local_12 == 0xd) {
      unaff_BP = 0;
      sVar3 = 0;
      do {
        if ((&DAT_00597e14)[sVar3] != -1) {
          unaff_BP = unaff_BP + 1;
        }
        sVar3 = sVar3 + 1;
      } while (sVar3 < 0x300);
      if ((int)DAT_007d4bac < unaff_BP + -0x14) {
        DAT_007d4bac = DAT_007d4bac + 4;
        DAT_007d4ba6 = 0xffff;
        DAT_007d4ba0 = -1;
        FUN_004d6030(&DAT_007d2b9c,&DAT_0056d0cc,3);
        FUN_0049dab0();
        FUN_004cfdb0(DAT_007d2b8c);
      }
    }
    if (local_12 == 7) {
      bVar1 = true;
    }
    if (bVar1) {
      if (DAT_007d4bae != 0) {
        iVar5 = FUN_004cfd30(DAT_007d2b8c);
        sVar3 = *(short *)(iVar5 + 2);
        iVar5 = FUN_004cfd30(DAT_007d2b8c);
        uVar8 = (int)*(short *)(iVar5 + 6) - (int)sVar3;
        unaff_BP = -(short)((int)((uVar8 + 1) - (uint)(uVar8 < 0x80000000)) >> 1);
        psVar6 = (short *)FUN_004cfd30(DAT_007d2b8c);
        sVar3 = *psVar6;
        iVar5 = FUN_004cfd30(DAT_007d2b8c);
        uVar8 = (int)*(short *)(iVar5 + 4) - (int)sVar3;
        local_124 = -((int)((uVar8 + 1) - (uint)(uVar8 < 0x80000000)) >> 1);
      }
      FUN_0049dab0();
      FUN_0046e8e0(DAT_007d2b8c);
      DAT_007d2b8c = 0;
      DAT_007d4c03 = 0;
      if (DAT_007d4bcc != 0) {
        FUN_004b9130(DAT_007d4bcc);
        DAT_007d4bcc = 0;
      }
      if (DAT_007d4bf8 != 0) {
        FUN_004b9130(DAT_007d4bf8);
        DAT_007d4bf8 = 0;
      }
      if (DAT_007d4bae != 0) {
        iVar5 = FUN_004bba90(DAT_00596d1c);
        sVar3 = *(short *)(iVar5 + 6);
        iVar5 = FUN_004bba90(DAT_00596d1c);
        uVar8 = (int)sVar3 + (int)*(short *)(iVar5 + 2);
        local_1a = (undefined2)((int)((uVar8 + 1) - (uint)(uVar8 < 0x80000000)) >> 1);
        uStack_16 = local_1a;
        iVar5 = FUN_004bba90(DAT_00596d1c);
        sVar3 = *(short *)(iVar5 + 4);
        psVar6 = (short *)FUN_004bba90(DAT_00596d1c);
        uVar8 = (int)sVar3 + (int)*psVar6;
        local_1c = (undefined2)((int)((uVar8 + 1) - (uint)(uVar8 < 0x80000000)) >> 1);
        local_18 = local_1c;
        FUN_004b8dc0(&local_1c,unaff_BP + -1,(short)local_124 + -1);
        FUN_00477c70(DAT_00596d10);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_004b6b90(&local_1c);
        FUN_0045d0a0(1);
        FUN_0047e430(0);
      }
      FUN_00477c10(DAT_00596d10);
      FUN_0046bbf0();
      FUN_004b6b90(*(int *)(DAT_00596d10 + 0x14) + 0x22);
      FUN_004b6990(PTR_DAT_00575acc);
      FUN_0045d0a0(0);
      FUN_00477c70(DAT_00596d10);
      *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_228;
      *(undefined2 *)(DAT_005912a0 + 0x6a) = (undefined2)local_234;
      DAT_00596d20 = 1;
      FUN_00448660();
      return;
    }
  } while( true );
}

