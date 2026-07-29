/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00482940
 * Entry: 00482940
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00482940(void)

{
  short *psVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  undefined4 uVar6;
  ushort uVar7;
  uint uVar8;
  undefined1 *puVar9;
  int iVar10;
  short sVar11;
  int iVar12;
  float10 fVar13;
  undefined *puVar14;
  undefined *puVar15;
  int iVar16;
  undefined *puVar17;
  short local_22a;
  undefined *local_228;
  char local_223;
  char local_222;
  float local_220;
  float local_21c;
  byte local_214 [256];
  float local_114;
  undefined1 local_110 [256];
  
  local_223 = '\0';
  local_222 = '\0';
  iVar5 = FUN_004683b0(0x1a);
  iVar5 = iVar5 + 0xf;
  FUN_00484230();
  sVar3 = *(short *)(DAT_005912a0 + 0xc8d0 + *(short *)(DAT_005912a0 + 0x70) * 0xc948);
  if ((((sVar3 != -1) && (iVar12 = sVar3 * 0x794, 0 < *(short *)(iVar12 + 0x784 + DAT_005912d4))) &&
      (0 < *(short *)(iVar12 + 0x786 + DAT_005912d4))) &&
     ((0 < *(short *)(iVar12 + 0x788 + DAT_005912d4) &&
      (sVar3 = FUN_004683b0(100), sVar3 + 1 <= (int)*(short *)(iVar12 + 0x786 + DAT_005912d4))))) {
    sVar3 = 0;
    iVar16 = 0;
    iVar10 = 0;
    do {
      if ((*(short *)(DAT_005912c8 + 0x18 + iVar10) == *(short *)(iVar12 + 0x784 + DAT_005912d4)) &&
         (cVar2 = FUN_004656a0((int)sVar3,0,0), cVar2 == '\0')) {
        iVar16 = iVar16 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar10 = iVar10 + 0x37c;
    } while (sVar3 < 0x200);
    if (0 < (short)iVar16) {
      do {
        do {
          sVar3 = FUN_004683b0(0x200);
          local_228 = (undefined *)(int)sVar3;
          iVar16 = (int)local_228 * 0x37c;
        } while (*(short *)(DAT_005912c8 + 0x18 + iVar16) !=
                 *(short *)(iVar12 + 0x784 + DAT_005912d4));
        cVar2 = FUN_004656a0((int)sVar3,0,0);
      } while (cVar2 != '\0');
      sVar4 = FUN_004683b0(0x33);
      local_220 = (float)((sVar4 + 0x32) * (int)*(short *)(iVar12 + 0x788 + DAT_005912d4)) /
                  (float)_DAT_005758f8;
      local_114 = (float)(int)ROUND(local_220);
      local_21c = local_220 - (float)(int)local_114;
      if ((int)local_220 < 0) {
        uVar8 = (uint)(0 < (int)local_21c);
      }
      else {
        uVar8 = -(uint)(0x80000000 < (uint)local_21c);
      }
      iVar12 = (int)local_114 + uVar8;
      if ((short)iVar12 < 1) {
        iVar12 = 1;
      }
      FUN_00462ec0();
      sVar4 = FUN_00463470();
      while ((sVar11 = (short)iVar12, 0 < sVar11 &&
             (iVar10 = (int)*(short *)(DAT_005912c8 + 2 + iVar16) * (int)sVar11,
             iVar10 - sVar4 != 0 && sVar4 <= iVar10))) {
        iVar12 = iVar12 + -1;
      }
      if (0 < sVar11) {
        sVar4 = 0;
        if (0 < sVar11) {
          do {
            FUN_00427770((int)sVar3);
            sVar4 = sVar4 + 1;
          } while (sVar4 < sVar11);
        }
        FUN_00463260();
        local_110[0] = DAT_0056cc7c;
        FUN_004cd1a0(local_110,0x7d2,0x6a);
        if (sVar11 == 1) {
          cVar2 = FUN_004d6230((&DAT_0063cccd)[(int)local_228 * 0x100]);
          if ((((cVar2 == 'a') || (cVar2 == 'e')) || (cVar2 == 'i')) ||
             ((cVar2 == 'o' || (cVar2 == 'u')))) {
            FUN_004cd1a0(local_110,0x7d2,0x18a);
          }
          else {
            FUN_004cd1a0(local_110,0x7d2,0x189);
          }
        }
        else if ((sVar11 < 2) || (10 < sVar11)) {
          FUN_004bbce0((int)sVar11,local_214);
          FUN_0046d250(local_214);
          FUN_004d6070(local_110,local_214);
        }
        else {
          FUN_004cd1a0(local_110,0x89,(int)(short)(sVar11 + 0x1c));
        }
        FUN_004d6070(local_110,&DAT_0056cc64);
        if (sVar11 < 2) {
          puVar9 = &DAT_0063cccc + (int)local_228 * 0x100;
        }
        else {
          puVar9 = &DAT_0065cccc + (int)local_228 * 0x100;
        }
        FUN_0046eeb0(local_214,puVar9);
        FUN_0046d250(local_214);
        FUN_004d6070(local_110,local_214);
        FUN_004d6070(local_110,&DAT_0056cc64);
        FUN_004cd1a0(local_110,0x7d2,0x6c);
        FUN_0046d380(local_110);
        FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
    }
  }
  FUN_0046ba10();
  DAT_007d17c0 = 0;
  DAT_007d17c0 = FUN_004cf760(0x3f3,FUN_00484d30,&LAB_00484c20);
  if (DAT_007d17c0 == 0) {
    return;
  }
  DAT_007d1804 = FUN_004b9050(0x2143);
  uVar6 = FUN_004d17b0(DAT_007d17c0,DAT_00596d1c);
  FUN_00461bc0(uVar6);
  uVar6 = FUN_004d17b0(DAT_007d17c0);
  FUN_0046e8b0(uVar6);
  FUN_004d17a0(DAT_007d17c0);
  FUN_00484d30();
  FUN_004d17b0(DAT_007d17c0);
  FUN_004d17b0(DAT_007d17c0);
  FUN_004b68d0(0xff7f,0);
  local_228 = &DAT_0072d6cc;
  puVar17 = &DAT_0072d7cc;
  puVar15 = &DAT_0072d8cc;
  do {
    if (DAT_00596d39 != '\0') {
      local_222 = '\x01';
    }
    FUN_00492f10(DAT_007d17c0,&LAB_00484c20,&local_22a,0,puVar15,puVar17);
    if (local_22a == 1) {
      iVar5 = -1;
      local_223 = '\0';
      FUN_00484d30();
      FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
      local_222 = '\x01';
    }
    if ((local_223 != '\0') && (sVar3 = FUN_004683b0(100), sVar3 <= (short)iVar5)) {
      *(undefined4 *)(DAT_005912a0 + 0x54 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
      iVar5 = DAT_005912a0;
      *(undefined4 *)(DAT_005912a0 + 0x58 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
      *(undefined4 *)(DAT_005912a0 + 0x3c + *(short *)(iVar5 + 0x70) * 0xc948) = 0;
      FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_004b8ca0(local_110,0x7d2,0x71);
      FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
      FUN_004d17a0(DAT_007d17c0);
      break;
    }
    local_223 = '\0';
    if (local_22a == 2) {
      FUN_00484d30();
      if (DAT_007d17d0 == -1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        sVar3 = FUN_0046a5d0(DAT_005912a0);
        sVar4 = FUN_00469760();
        if ((int)sVar4 - (int)sVar3 < (int)DAT_007d17d2) {
          sVar3 = FUN_0046a5d0(DAT_005912a0);
          sVar4 = FUN_00469760();
          DAT_007d17d2 = sVar4 - sVar3;
        }
        if (DAT_007d17d2 < 1) {
          FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_004b8ca0(local_110,0x7d2,0x72);
          FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
        }
        else {
          local_110[0] = DAT_0056cc7c;
          FUN_004cd1a0(local_110,0x7d2,0x73);
          FUN_004d6070(local_110,&DAT_0056cc64);
          FUN_004bbce0((int)DAT_007d17d2,local_214);
          FUN_0046d250(local_214);
          FUN_004d6070(local_110,local_214);
          if (DAT_007d17d2 == 1) {
            puVar14 = &DAT_0072d3cc;
          }
          else {
            puVar14 = &DAT_0072d4cc;
          }
          FUN_0046eeb0(local_214,puVar14);
          FUN_0046d250(local_214);
          FUN_004d6070(local_110,local_214);
          FUN_004cd1a0(local_110,0x7d2,0x187);
          FUN_004d6070(local_110,&DAT_0056cc64);
          FUN_0046eeb0(local_214,&DAT_0069d2cc + DAT_007d17d0 * 0x100);
          FUN_0046d250(local_214);
          FUN_004d6070(local_110,local_214);
          FUN_004d6070(local_110,&DAT_0056cc64);
          FUN_004cd1a0(local_110,0x7d2,0x6c);
          FUN_0046d380(local_110);
          FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
          psVar1 = (short *)(DAT_005912a0 + 0x7a + DAT_007d17d0 * 2);
          *psVar1 = *psVar1 + DAT_007d17d2;
          DAT_00596d22 = 1;
          DAT_007d17d2 = 0;
          DAT_007d17d0 = 0xffff;
          FUN_004d17a0(DAT_007d17c0);
          FUN_004cfdb0(DAT_007d17c0);
        }
        DAT_007d17d0 = -1;
        local_220 = (float)(int)(short)iVar5 * (float)_DAT_00575900;
        local_114 = (float)(int)ROUND(local_220);
        local_21c = local_220 - (float)(int)local_114;
        if ((int)local_220 < 0) {
          uVar8 = (uint)(0 < (int)local_21c);
        }
        else {
          uVar8 = -(uint)(0x80000000 < (uint)local_21c);
        }
        iVar5 = (int)local_114 + uVar8;
        local_223 = '\x01';
      }
    }
    if (local_22a == 3) {
      FUN_004d17a0(DAT_007d17c0);
      FUN_00484d30();
      if (DAT_007d17e0 < 1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
        local_110[0] = DAT_0056cc7c;
        FUN_004cd1a0(local_110,0x7d2,0x74);
        FUN_004d6070(local_110,&DAT_0056cc64);
        FUN_004d6070(local_110,&DAT_0072f2ec);
        FUN_004d6070(local_110,&DAT_0056cc64);
        FUN_004cd1a0(local_110,0x7d2,0x6c);
        FUN_0046d380(local_110);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
        *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) + DAT_007d17e0;
        local_220 = (float)(int)(short)iVar5 * (float)_DAT_00575908;
        local_114 = (float)(int)ROUND(local_220);
        local_21c = local_220 - (float)(int)local_114;
        if ((int)local_220 < 0) {
          uVar8 = (uint)(0 < (int)local_21c);
        }
        else {
          uVar8 = -(uint)(0x80000000 < (uint)local_21c);
        }
        iVar5 = (int)local_114 + uVar8;
        local_223 = '\x01';
        DAT_00596d22 = 1;
        FUN_0045d320();
        DAT_007d17e0 = 0;
        FUN_004d17a0(DAT_007d17c0);
        FUN_004cfdb0(DAT_007d17c0);
      }
    }
    if (local_22a == 4) {
      FUN_00484d30();
      FUN_00462ec0();
      sVar3 = -1;
      if (DAT_007d17d4 != -1) {
        sVar4 = 0;
        iVar12 = 0;
        do {
          if ((*(short *)(DAT_005912c8 + 4 + iVar12) == 3) &&
             (sVar3 = sVar4, DAT_007d17d4 == *(short *)(DAT_005912c8 + 0xc + iVar12))) break;
          sVar4 = sVar4 + 1;
          iVar12 = iVar12 + 0x37c;
          sVar3 = -1;
        } while (sVar4 < 0x200);
      }
      if (sVar3 == -1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        local_114 = (float)(int)sVar3;
        sVar4 = 0;
        iVar12 = (int)local_114 * 0x37c;
        while (((iVar16 = FUN_00463470(), *(short *)(iVar12 + 2 + DAT_005912c8) <= iVar16 &&
                (sVar4 < DAT_007d17d6)) && (cVar2 = FUN_004656a0((int)sVar3,0,0), cVar2 == '\0'))) {
          psVar1 = (short *)(DAT_005912a0 + 0xd0 + DAT_007d17d4 * 200);
          *psVar1 = *psVar1 + 1;
          sVar4 = sVar4 + 1;
          FUN_00462ec0();
        }
        if (sVar4 < 1) {
          FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_004b8ca0(local_110,0x7d2,0x75);
          FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
        }
        else {
          local_110[0] = DAT_0056cc7c;
          FUN_004cd1a0(local_110,0x7d2,0x73);
          FUN_004d6070(local_110,&DAT_0056cc64);
          FUN_00465d90((int)sVar4,local_110,0);
          FUN_004d6070(local_110,&DAT_0056cc64);
          if (sVar4 < 2) {
            puVar9 = &DAT_0063cccc + (int)local_114 * 0x100;
          }
          else {
            puVar9 = &DAT_0065cccc + (int)local_114 * 0x100;
          }
          FUN_0046eeb0(local_214,puVar9);
          FUN_0046d250(local_214);
          FUN_004d6070(local_110,local_214);
          FUN_004d6070(local_110,&DAT_0056cc64);
          FUN_004cd1a0(local_110,0x7d2,0x6c);
          FUN_0046d380(local_110);
          FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
        }
        DAT_00596d23 = 1;
        local_220 = (float)(int)(short)iVar5 * (float)_DAT_00575900;
        local_114 = (float)(int)ROUND(local_220);
        local_21c = local_220 - (float)(int)local_114;
        if ((int)local_220 < 0) {
          uVar8 = (uint)(0 < (int)local_21c);
        }
        else {
          uVar8 = -(uint)(0x80000000 < (uint)local_21c);
        }
        iVar5 = (int)local_114 + uVar8;
        local_223 = '\x01';
        DAT_007d17d6 = 0;
        DAT_007d17d4 = -1;
        FUN_004d17a0(DAT_007d17c0);
        FUN_004cfdb0(DAT_007d17c0);
      }
    }
    if (local_22a == 6) {
      FUN_00484d30();
      if (DAT_007d17d8 < 1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
        sVar3 = FUN_00463a20(DAT_005912a0);
        local_220 = (float)(int)sVar3 - *(float *)(DAT_005912a0 + 0x38);
        local_114 = (float)(int)ROUND(local_220);
        local_21c = local_220 - (float)(int)local_114;
        if ((int)local_220 < 0) {
          uVar7 = (ushort)(0 < (int)local_21c);
        }
        else {
          uVar7 = -(ushort)(0x80000000 < (uint)local_21c);
        }
        sVar3 = SUB42(local_114,0) + uVar7;
        if (DAT_007d17d8 < sVar3) {
          sVar3 = DAT_007d17d8;
        }
        FUN_00477c70(DAT_00596d10);
        if (sVar3 < 1) {
          FUN_0047e2d0(puVar15,0xf0,0,0xc,&DAT_00733b44,0,0);
        }
        else {
          local_114 = (float)(int)sVar3;
          *(float *)(DAT_005912a0 + 0x38) = (float)(int)local_114 + *(float *)(DAT_005912a0 + 0x38);
          sVar3 = FUN_00463a20(DAT_005912a0);
          local_114 = (float)(int)sVar3;
          if (*(float *)(DAT_005912a0 + 0x38) < (float)(int)local_114) {
            FUN_0047e2d0(puVar17,0xf0,0,0xc,&DAT_00733b44,0,0);
          }
          else {
            FUN_0047e2d0(local_228,0xf0,0,0xc,&DAT_00733b44,0,0);
          }
        }
        DAT_00596d24 = 1;
        FUN_0045d320();
        local_220 = (float)(int)(short)iVar5 * (float)_DAT_005758e0;
        local_114 = (float)(int)ROUND(local_220);
        local_21c = local_220 - (float)(int)local_114;
        if ((int)local_220 < 0) {
          uVar8 = (uint)(0 < (int)local_21c);
        }
        else {
          uVar8 = -(uint)(0x80000000 < (uint)local_21c);
        }
        iVar5 = (int)local_114 + uVar8;
        local_223 = '\x01';
        DAT_007d17d8 = 0;
        FUN_004d17a0(DAT_007d17c0);
        FUN_004cfdb0(DAT_007d17c0);
      }
    }
    if (local_22a == 7) {
      FUN_00484d30();
      sVar3 = *(short *)(DAT_005912a0 + 0x98 + *(short *)(DAT_005912a0 + 0x70) * 0xc948);
      if ((sVar3 != -1) && ((*(ushort *)(DAT_005912d0 + 0x20 + sVar3 * 0x88) & 0x800) != 0)) {
        DAT_007d17da = -1;
      }
      sVar3 = FUN_004683b0(100);
      if (((DAT_007d17da < sVar3) && (DAT_00596d3a == '\0')) || (DAT_007d17da < 1)) {
        local_222 = '\x01';
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(local_110,0x7d2,0x7d);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
        FUN_004d17a0(DAT_007d17c0);
      }
      else {
        sVar3 = FUN_004683b0(10);
        if (sVar3 == 0) {
          local_222 = '\x01';
          *(undefined4 *)(DAT_005912a0 + 0x54 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
          *(undefined4 *)(DAT_005912a0 + 0x58 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
          *(undefined4 *)(DAT_005912a0 + 0x3c + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
          FUN_004b8ca0(local_110,0x7d2,0x71);
          FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
          FUN_004d17a0(DAT_007d17c0);
        }
        else {
          FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
          cVar2 = FUN_00468920();
          if (cVar2 == '\0') {
            FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
            FUN_004b8ca0(local_110,0x7d2,0x7c);
            FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
            FUN_004d17a0(DAT_007d17c0);
          }
          else {
            if (*(short *)(DAT_005912a4 + 0x9f2 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) < 1) {
              cVar2 = '\0';
            }
            else {
              cVar2 = FUN_00497eb0();
            }
            if (cVar2 == '\0') {
              local_222 = '\x01';
              sVar3 = *(short *)(DAT_005912a0 + 0x76 + *(short *)(DAT_005912a0 + 0x70) * 0xc948);
              iVar12 = sVar3 * 0xabc + DAT_005912a4;
              FUN_00470220("capturing",iVar12 + 0x6c,1,(int)(short)(sVar3 + 0x80),iVar12 + 0x3e9);
              FUN_00448020(*(short *)(DAT_005912a0 + 0x76 + *(short *)(DAT_005912a0 + 0x70) * 0xc948
                                     ) * 0xabc + DAT_005912a4 + 0x3e9);
              *(undefined2 *)(DAT_005912a0 + 0x88 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 6;
              *(undefined2 *)(DAT_005912a0 + 0x9a + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              *(undefined1 *)(DAT_005912a0 + 0xbb + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              fVar13 = (float10)FUN_004637a0(*(short *)(DAT_005912a0 + 0x70) * 0xc948 + DAT_005912a0
                                            );
              local_114 = (float)(fVar13 * (float10)_DAT_005758a0);
              *(float *)(DAT_005912a0 + 0x58 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = local_114
              ;
              *(undefined2 *)(DAT_005912a0 + 0x98 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined2 *)(DAT_005912a0 + 0xc8d0 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined2 *)(DAT_005912a0 + 0x70 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined1 *)(DAT_005912a0 + 0xb9 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 1;
              *(undefined2 *)(DAT_005912a0 + 0xc8d8 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              *(undefined4 *)(DAT_005912a0 + 100 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              *(undefined2 *)(DAT_005912a0 + 0x8c + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined2 *)(DAT_005912a0 + 0x96 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              *(undefined2 *)(DAT_005912a0 + 0x70 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined1 *)(DAT_005912a0 + 0xbe + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              *(undefined1 *)(DAT_005912a0 + 0xbf + *(short *)(DAT_005912a0 + 0x70) * 0xc948) = 0;
              *(undefined2 *)(DAT_005912a0 + 0xc924 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              FUN_00402810(*(short *)(DAT_005912a0 + 0x70) * 0xc948 + DAT_005912a0);
              FUN_00415cb0(*(short *)(DAT_005912a0 + 0x70) * 0xc948 + DAT_005912a0);
              *(undefined2 *)(DAT_005912a0 + 0xc926 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined2 *)(DAT_005912a0 + 0xc928 + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined2 *)(DAT_005912a0 + 0xc92a + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              *(undefined2 *)(DAT_005912a0 + 0xc92c + *(short *)(DAT_005912a0 + 0x70) * 0xc948) =
                   0xffff;
              FUN_004b8ca0(local_110,0x7d2,0x7b);
              FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
              FUN_004d17a0(DAT_007d17c0);
              DAT_00596d22 = 1;
            }
            else {
              local_222 = '\x01';
              FUN_004b8ca0(local_110,0x7d2,0x77);
              FUN_0046eeb0(local_214,
                           *(short *)(DAT_005912a0 + 0x76 + *(short *)(DAT_005912a0 + 0x70) * 0xc948
                                     ) * 0xabc + DAT_005912a4 + 0x6c);
              local_214[0] = local_214[0] + 1;
              local_214[local_214[0]] = 0x20;
              local_214[0] = local_214[0] + 1;
              cVar2 = FUN_004683b0(9);
              local_214[local_214[0]] = cVar2 + 0x31;
              local_214[0] = local_214[0] + 1;
              cVar2 = FUN_004683b0(9);
              local_214[local_214[0]] = cVar2 + 0x31;
              local_214[0] = local_214[0] + 1;
              cVar2 = FUN_004683b0(9);
              local_214[local_214[0]] = cVar2 + 0x31;
              local_214[0] = local_214[0] + 1;
              local_214[local_214[0]] = 0;
              cVar2 = FUN_00497900(local_110,local_214,0x40);
              FUN_004d17a0(DAT_007d17c0);
              if (cVar2 == '\0') {
                FUN_004b8ca0(local_110,0x7d2,0x7a);
                FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
                FUN_004d17a0(DAT_007d17c0);
              }
              else {
                FUN_0046eeb0(&DAT_00599acc,&DAT_007d4c0e);
                FUN_004d17a0(DAT_007d17c0);
                FUN_00423fa0(*(short *)(DAT_005912a0 + 0x70) * 0xc948 + DAT_005912a0,0);
                FUN_004d17a0(DAT_007d17c0);
                FUN_004cda50();
              }
            }
          }
        }
      }
    }
    if (local_222 == '\0') {
      FUN_00484d30();
      FUN_0042f1b0();
      FUN_004d17a0(DAT_007d17c0);
    }
  } while (local_222 == '\0');
  if (DAT_007d1804 != 0) {
    FUN_004b9130(DAT_007d1804);
    DAT_007d1804 = 0;
  }
  FUN_00477c70(DAT_00596d10);
  FUN_0046e8e0(DAT_007d17c0);
  DAT_007d17c0 = 0;
  FUN_00477c70(DAT_00596d10);
  FUN_0046d4b0();
  return;
}

