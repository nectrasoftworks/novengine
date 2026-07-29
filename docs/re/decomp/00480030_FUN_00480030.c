/* FindDialogIds auto-export 00480030 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00480030(void)

{
  short *psVar1;
  ushort uVar2;
  bool bVar3;
  float fVar4;
  char cVar5;
  short sVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  short sVar10;
  undefined1 local_220 [258];
  short local_11e;
  int iStack_11c;
  float local_118;
  float local_114;
  undefined1 local_110 [256];
  
  bVar3 = false;
  if (DAT_007354a8 != '\0') {
    return;
  }
  if (*(short *)(DAT_005912a0 + 0x6c) == -1) {
    return;
  }
  if ((*(uint *)(DAT_005912a8 + 0x30 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) & 0x20) != 0) {
    FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
    return;
  }
  DAT_007d17c8 = FUN_004683b0(5);
  DAT_007d17cc = 0xffff;
  DAT_007d17ca = 0xffff;
  DAT_007d1808 = 0;
  local_118 = (float)*(int *)(DAT_005912a0 + 0xa0) * (float)_DAT_005758d8;
  iStack_11c = (int)ROUND(local_118);
  local_114 = local_118 - (float)iStack_11c;
  if ((int)local_118 < 0) {
    uVar2 = (ushort)(0 < (int)local_114);
  }
  else {
    uVar2 = -(ushort)(0x80000000 < (uint)local_114);
  }
  sVar6 = (short)iStack_11c + uVar2;
  if (sVar6 < 1) {
    sVar6 = 1;
  }
  sVar6 = FUN_004683b0((int)sVar6);
  DAT_007d17e4 = sVar6 * 1000 + 3000;
  sVar6 = *(short *)(DAT_005912a8 + 10 + *(short *)(DAT_005912a0 + 0x6c) * 0x498);
  if ((sVar6 != -1) && ((*(ushort *)(DAT_005912d0 + 0x20 + sVar6 * 0x88) & 0x8000) != 0)) {
    local_118 = (float)DAT_007d17e4 * (float)_DAT_005758e0;
    DAT_007d17e4 = (int)ROUND(local_118);
    local_114 = local_118 - (float)DAT_007d17e4;
    if ((int)local_118 < 0) {
      uVar8 = (uint)(0 < (int)local_114);
    }
    else {
      uVar8 = -(uint)(0x80000000 < (uint)local_114);
    }
    DAT_007d17e4 = DAT_007d17e4 + uVar8;
  }
  fVar4 = (float)*(int *)(DAT_005912a0 + 0xa0) * (float)_DAT_005758b8;
  if (fVar4 < (float)DAT_007d17e4) {
    iStack_11c = (int)ROUND(fVar4);
    local_114 = fVar4 - (float)iStack_11c;
    if ((int)fVar4 < 0) {
      uVar8 = (uint)(0 < (int)local_114);
    }
    else {
      uVar8 = -(uint)(0x80000000 < (uint)local_114);
    }
    DAT_007d17e4 = iStack_11c + uVar8;
    local_118 = fVar4;
  }
  DAT_007d17e4 = (DAT_007d17e4 / 1000) * 1000;
  if (900000 < DAT_007d17e4) {
    DAT_007d17e4 = 900000;
  }
  if (DAT_007d17e4 < 1000) {
    DAT_007d17e4 = 1000;
  }
  DAT_007d17f3 = '\0';
  cVar5 = FUN_004c73b0((int)(short)(*(short *)(DAT_005912a8 + 0xe +
                                              *(short *)(DAT_005912a0 + 0x6c) * 0x498) + 7000),
                       &DAT_007d1a0c);
  if (cVar5 == '\0') {
    FUN_004b8ca0(&DAT_007d1a0c,0x44c,
                 *(short *)(DAT_005912a8 + 0xe + *(short *)(DAT_005912a0 + 0x6c) * 0x498) + 1);
  }
  FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
  FUN_0046ba10();
  DAT_007d17b8 = 0;
  DAT_007d17b8 = FUN_004cf760(0x3f1,FUN_004812c0,&LAB_00481140);
  if (DAT_007d17b8 == 0) {
    return;
  }
  sVar6 = *(short *)(DAT_005912a8 + 0xc + *(short *)(DAT_005912a0 + 0x6c) * 0x498);
  if (sVar6 == 0x7fff) {
    DAT_007d17f0 = '\x01';
  }
  else if (((short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)] < sVar6) && (sVar6 != -0x7fff))
  {
    DAT_007d17f0 = '\x01';
  }
  else {
    DAT_007d17f0 = '\0';
  }
  if ((DAT_007d17f0 != '\0') &&
     (sVar6 = *(short *)(DAT_005912a8 + 10 + *(short *)(DAT_005912a0 + 0x6c) * 0x498), sVar6 != -1))
  {
    cVar5 = FUN_0046e860((int)sVar6,1);
    if (cVar5 == '\0') {
      if (*(char *)(DAT_005912d0 + 0x83 +
                   *(short *)(DAT_005912a8 + 10 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) * 0x88)
          != '\0') {
        DAT_007d17f0 = '\0';
      }
    }
    else {
      DAT_007d17f0 = '\0';
    }
  }
  DAT_007d17f2 = '\0';
  if (DAT_007d17dc < 0) {
    DAT_007d17dc = FUN_004683b0(100);
  }
  if (0x1e < DAT_007d17dc) {
    sVar6 = *(short *)(DAT_005912a8 + 10 + *(short *)(DAT_005912a0 + 0x6c) * 0x498);
    if (sVar6 == -1) {
      DAT_007d17f2 = '\x01';
    }
    else if ((*(ushort *)(DAT_005912d0 + 0x20 + sVar6 * 0x88) & 0x4000) != 0) {
      DAT_007d17f2 = '\x01';
    }
  }
  sVar6 = *(short *)(DAT_005912a8 + 10 + *(short *)(DAT_005912a0 + 0x6c) * 0x498);
  if ((sVar6 != -1) && ((*(ushort *)(DAT_005912d0 + 0x20 + sVar6 * 0x88) & 0x8000) != 0)) {
    DAT_007d17f2 = '\x01';
  }
  iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498;
  if ((*(uint *)(iVar9 + 0x30 + DAT_005912a8) & 0x20) == 0) {
    if ((DAT_007d17f0 == '\0') || (*(char *)(iVar9 + 0x46 + DAT_005912a8) != '\0')) {
      FUN_00482910(0);
      FUN_004d6030(local_110,&DAT_007d180c,0xfe);
      FUN_0046d250(local_110);
      FUN_0046eeb0(local_220,*(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8 + 0x48);
      FUN_0046d250(local_220);
      FUN_004d6070(local_110,local_220);
      FUN_004d6070(local_110,&DAT_0056cc28);
      FUN_0046d380(local_110);
      FUN_004d6030(&DAT_007d180c,local_110,0xfe);
    }
    else {
      FUN_004828c0(2);
    }
  }
  else {
    FUN_004828c0(1);
  }
  _DAT_007d1e0c = 1;
  DAT_007d17fc = FUN_004b9050(0x2140);
  FUN_004b68d0(1,0);
  FUN_004b68d0(2,0);
  FUN_004b68d0(3,0);
  FUN_004b68d0(4,0);
  FUN_004b68d0(5,0);
  uVar7 = FUN_004d17b0(DAT_007d17b8,DAT_00596d1c);
  FUN_00461bc0(uVar7);
  uVar7 = FUN_004d17b0(DAT_007d17b8);
  FUN_0046e8b0(uVar7);
  FUN_004d17a0(DAT_007d17b8);
  FUN_004b68d0(0xff7f,0);
  FUN_004cfdb0(DAT_007d17b8);
  FUN_004812c0();
  FUN_004d17b0(DAT_007d17b8);
  FUN_004d17b0(DAT_007d17b8);
  do {
    if (DAT_00596d39 != '\0') {
      bVar3 = true;
    }
    FUN_00492f10(DAT_007d17b8,&LAB_00481140,&local_11e,0);
    if (local_11e == 1) {
      bVar3 = true;
    }
    if ((ushort)(local_11e - 2U) < 2) {
      FUN_004d17a0(DAT_007d17b8);
      FUN_004a0f90(0xffffffff);
      FUN_004828c0(1);
      FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
      if (local_11e == 2) {
        if ((DAT_007d17f0 == '\0') ||
           (*(char *)(DAT_005912a8 + 0x46 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) != '\0')) {
          if (DAT_007d17f0 == '\0') {
            FUN_004828c0(9);
          }
          else {
            FUN_00482910(4);
          }
          FUN_004cfdb0(DAT_007d17b8);
        }
        else if (DAT_007d17f2 == '\0') {
          FUN_00482910(9);
          FUN_004812c0();
        }
        else {
          FUN_00482910(8);
          FUN_004812c0();
          DAT_007d17e8 = DAT_007d17e4;
          sVar6 = FUN_00482280(0,0x23);
          FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
          if (*(int *)(DAT_005912a0 + 0xa0) < DAT_007d17e8) {
            FUN_00482910(4);
            FUN_004812c0();
          }
          else if (sVar6 == 1) {
            DAT_00597a0e = 0x2ef;
            DAT_00597a10 = *(undefined2 *)(DAT_005912a0 + 0x6c);
            *(undefined4 *)(DAT_005912a0 + 0x4c) = 0;
            FUN_0046eeb0(local_110,&DAT_00599acc);
            FUN_0046d250(local_110);
            FUN_004d6070(local_110,&DAT_0056cc60);
            if ((*(uint *)(DAT_005912a8 + 0x30 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) & 0x10) ==
                0) {
              uVar7 = 0x62;
            }
            else {
              uVar7 = 0x5f;
            }
            FUN_004cd1a0(local_110,0x7d2,uVar7);
            FUN_004d6070(local_110,&DAT_0056cc64);
            FUN_004cd1a0(local_110,0x7d2,100);
            FUN_0046d380(local_110);
            FUN_0047e2d0(local_110,0xfa,0,0xc,&DAT_00733b44,0,0);
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - DAT_007d17e8;
            DAT_00596d22 = 1;
            DAT_007d17f2 = '\0';
            bVar3 = true;
          }
          else {
            DAT_007d17f2 = '\0';
            DAT_007d17dc = 0;
            DAT_007d17e4 = DAT_007d17e4 + 1000;
            FUN_00482910(6);
            FUN_004812c0();
          }
          FUN_004cfdb0(DAT_007d17b8);
        }
      }
      if ((local_11e == 3) &&
         (iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498,
         (*(ushort *)(DAT_005912a8 + 0x34 + iVar9) & 0x20) == 0)) {
        if (*(char *)(DAT_005912a8 + 0x46 + iVar9) == '\0') {
          DAT_007d17f0 = '\x01';
          sVar6 = *(short *)(DAT_005912a8 + 0xc + *(short *)(DAT_005912a0 + 0x6c) * 0x498);
          if (((sVar6 <= (short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)]) &&
              (-0x7fff < sVar6)) && (sVar6 != 0x7fff)) {
            (&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)] = sVar6 + -1;
          }
          FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),
                       (int)*(short *)(DAT_005912a8 + 10 + *(short *)(DAT_005912a0 + 0x6c) * 0x498),
                       3,0xffffffff);
          if ((DAT_00735444 < 0x3200) && (DAT_00596d3a == '\0')) {
            FUN_004d17a0(DAT_007d17b8);
            FUN_00482910(1);
LAB_00480f50:
            FUN_004cfdb0(DAT_007d17b8);
          }
          else {
            if ((DAT_007d17f3 == '\0') &&
               ((iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498,
                *(short *)(DAT_005912a8 + 0x466 + iVar9) < 1 &&
                (*(char *)(DAT_005912a8 + 0x47 + iVar9) == '\0')))) {
              sVar6 = 0;
              do {
                FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),
                             (int)*(short *)(DAT_005912a8 + 10 +
                                            *(short *)(DAT_005912a0 + 0x6c) * 0x498),3,0xffffffff);
                sVar6 = sVar6 + 1;
              } while (sVar6 < 5);
              if ((*(uint *)(DAT_005912a8 + 0x30 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) & 0x10)
                  == 0) {
                uVar7 = 0x1a;
              }
              else {
                uVar7 = 0x1b;
              }
              FUN_004b8ca0(&DAT_007d180c,0xbba,uVar7);
              DAT_00597a0e = 0;
              DAT_00597a10 = 0xffff;
              *(undefined1 *)(DAT_005912d4 + 0x1e46f8) = 1;
              *(undefined1 *)(DAT_005912a8 + 0x46 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) = 1;
              *(undefined2 *)(DAT_005912a8 + 0x2a + *(short *)(DAT_005912a0 + 0x6c) * 0x498) = 0;
              iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8;
              FUN_00470220("dominating stellar",iVar9 + 0x48,1,
                           (int)(short)(*(short *)(DAT_005912a0 + 0x6c) + 0x80),iVar9 + 0x68);
              FUN_00448020(*(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8 + 0x68);
              FUN_004d17a0(DAT_007d17b8);
              goto LAB_00480f50;
            }
            FUN_004d17a0(DAT_007d17b8);
            FUN_00482910(2);
            FUN_004cfdb0(DAT_007d17b8);
            if (*(char *)(DAT_005912a8 + 0x47 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) == '\0') {
              sVar6 = 0;
              do {
                FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),
                             (int)*(short *)(DAT_005912a8 + 10 +
                                            *(short *)(DAT_005912a0 + 0x6c) * 0x498),3,0xffffffff);
                sVar6 = sVar6 + 1;
              } while (sVar6 < 5);
              iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498;
              sVar6 = *(short *)(DAT_005912a8 + 0x468 + iVar9);
              if (sVar6 < 0x3e9) {
                sVar6 = *(short *)(DAT_005912a8 + 0x466 + iVar9);
                *(undefined2 *)(DAT_005912a8 + 0x466 + iVar9) = 0;
              }
              else {
                psVar1 = (short *)(DAT_005912a8 + 0x466 + iVar9);
                *psVar1 = *psVar1 - sVar6 % 10;
                iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498;
                sVar10 = *(short *)(DAT_005912a8 + 0x466 + iVar9);
                sVar6 = *(short *)(DAT_005912a8 + 0x468 + iVar9) % 10;
                if (sVar10 < 0) {
                  sVar6 = sVar6 + sVar10;
                  *(undefined2 *)(DAT_005912a8 + 0x466 + iVar9) = 0;
                }
              }
              sVar10 = 0;
              if (0 < sVar6) {
                do {
                  FUN_00421fd0((int)*(short *)(DAT_005912a0 + 0x6c));
                  sVar10 = sVar10 + 1;
                } while (sVar10 < sVar6);
              }
            }
          }
          DAT_007d17f3 = '\x01';
        }
        else {
          if ((*(uint *)(DAT_005912a8 + 0x30 + iVar9) & 0x10) == 0) {
            uVar7 = 0x24;
          }
          else {
            uVar7 = 0x25;
          }
          FUN_004b8ca0(&DAT_007d180c,0xbba,uVar7);
          DAT_00597a0e = 0;
          DAT_00597a10 = 0xffff;
          *(undefined1 *)(DAT_005912a8 + 0x46 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) = 0;
          iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498;
          sVar6 = *(short *)(DAT_005912a8 + 0x468 + iVar9);
          if (sVar6 < 0x3e9) {
            *(short *)(DAT_005912a8 + 0x466 + iVar9) = sVar6;
          }
          else if (sVar6 < 0x2711) {
            *(short *)(DAT_005912a8 + 0x466 + iVar9) = sVar6 / 10 + -100;
          }
          else {
            *(short *)(DAT_005912a8 + 0x466 + iVar9) = sVar6 / 10 + -1000;
          }
          sVar6 = *(short *)(DAT_005912a8 + 0xc + *(short *)(DAT_005912a0 + 0x6c) * 0x498);
          if (((sVar6 <= (short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)]) &&
              (-0x7fff < sVar6)) && (sVar6 != 0x7fff)) {
            (&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)] = sVar6 + -1;
          }
          iVar9 = *(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8;
          FUN_00470220("releasing stellar",iVar9 + 0x48,1,
                       (int)(short)(*(short *)(DAT_005912a0 + 0x6c) + 0x80),iVar9 + 0x167);
          FUN_00448020(*(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8 + 0x167);
          FUN_004cfdb0(DAT_007d17b8);
        }
      }
      FUN_004d17a0(DAT_007d17b8);
      FUN_004cfc60(DAT_007d17b8,4);
      FUN_004cfc60(DAT_007d17b8,6);
    }
    if (bVar3) {
      if (DAT_007d17fc != 0) {
        FUN_004b9130(DAT_007d17fc);
        DAT_007d17fc = 0;
      }
      FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_004cfd30(DAT_007d17b8);
      FUN_004cfd30(DAT_007d17b8);
      FUN_004cfd30(DAT_007d17b8);
      FUN_004cfd30(DAT_007d17b8);
      FUN_0046e8e0(DAT_007d17b8);
      DAT_007d17b8 = 0;
      _DAT_0073544c = 0;
      _DAT_00735448 = 0;
      FUN_00477c10(DAT_00596d10);
      FUN_0046bbf0();
      FUN_004b6b90(DAT_00596d10 + 0x34);
      FUN_004b6990(PTR_DAT_00575acc);
      FUN_00477c70(DAT_00596d10);
      FUN_0045d0a0(1);
      FUN_0047e430(0);
      return;
    }
  } while( true );
}

