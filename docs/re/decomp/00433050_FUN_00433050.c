/* Auto-exported reference decomp of FUN_00433050 @ 00433050
 * Do NOT paste into novengine.
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00433050(int param_1)

{
  float fVar1;
  short sVar2;
  float fVar3;
  double dVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  short sVar8;
  byte bVar12;
  ushort uVar9;
  uint uVar10;
  undefined4 uVar11;
  int iVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  bool bVar17;
  float10 fVar18;
  undefined1 local_14c [256];
  float local_4c;
  undefined4 local_48;
  undefined4 uStack_44;
  undefined4 local_3c;
  uint local_38;
  undefined4 uStack_34;
  float local_30;
  undefined4 uStack_2c;
  double local_28;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  
  local_3c = 0;
  sVar8 = *(short *)(param_1 + 0x76);
  if ((sVar8 < 0) || (0x2ff < sVar8)) {
    *(undefined1 *)(param_1 + 0xb8) = 0;
    return;
  }
  if (*(short *)(DAT_005912a4 + 10 + sVar8 * 0xabc) == -9999) {
    *(undefined1 *)(param_1 + 0xb8) = 0;
    return;
  }
  if ((sVar8 < 0) || (0x2ff < sVar8)) {
    *(undefined2 *)(param_1 + 0x76) = 0;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" had bad type, setting to 0\n");
  }
  if ((*(short *)(param_1 + 0x98) < -1) || (0xff < *(short *)(param_1 + 0x98))) {
    *(undefined2 *)(param_1 + 0x98) = 0xffff;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" (type ");
    FUN_004701f0(*(short *)(param_1 + 0x76) + 0x80);
    FUN_00470120(") had bad govt, setting to -1\n");
  }
  if ((*(short *)(param_1 + 0x78) < -1) || (0x1ff < *(short *)(param_1 + 0x78))) {
    *(undefined2 *)(param_1 + 0x78) = 0xffff;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" (type ");
    FUN_004701f0(*(short *)(param_1 + 0x76) + 0x80);
    FUN_00470120(") had bad dude class, setting to -1\n");
  }
  if ((*(short *)(param_1 + 0xc8d0) < -1) || (0x3ff < *(short *)(param_1 + 0xc8d0))) {
    *(undefined2 *)(param_1 + 0xc8d0) = 0xffff;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" (type ");
    FUN_004701f0(*(short *)(param_1 + 0x76) + 0x80);
    FUN_00470120(") had bad person class, setting to -1\n");
  }
  if ((*(short *)(param_1 + 0x9a) < -1) || (0x3f < *(short *)(param_1 + 0x9a))) {
    *(undefined2 *)(param_1 + 0x9a) = 0xffff;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" (type ");
    FUN_004701f0(*(short *)(param_1 + 0x76) + 0x80);
    FUN_00470120(") had bad parent, setting to -1\n");
  }
  if ((*(short *)(param_1 + 0x8c) < -1) || (0x7ff < *(short *)(param_1 + 0x8c))) {
    *(undefined2 *)(param_1 + 0x9a) = 0xffff;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" (type ");
    FUN_004701f0(*(short *)(param_1 + 0x76) + 0x80);
    FUN_00470120(") had bad defensive index, setting to -1\n");
  }
  if ((*(short *)(param_1 + 0xc8d2) < -1) || (0xf < *(short *)(param_1 + 0xc8d2))) {
    *(undefined2 *)(param_1 + 0xc8d2) = 0xffff;
    FUN_00470120("warning: ship index ");
    FUN_004701f0((int)*(short *)(param_1 + 0x86));
    FUN_00470120(" (type ");
    FUN_004701f0(*(short *)(param_1 + 0x76) + 0x80);
    FUN_00470120(") was linked to invalid mission index, setting to -1\n");
  }
  if ((*(short *)(param_1 + 0x70) < -1) || (0x3f < *(short *)(param_1 + 0x70))) {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
  }
  fVar18 = (float10)FUN_0046c160(param_1);
  iVar14 = (int)ROUND(fVar18);
  local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
  local_20 = (float)fVar18;
  local_1c = (float)(fVar18 - (float10)iVar14);
  if ((int)local_20 < 0) {
    uVar9 = (ushort)(0 < (int)local_1c);
  }
  else {
    uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
  }
  cVar5 = FUN_004687b0(param_1);
  cVar6 = FUN_0046c7a0(param_1);
  if ((*(short *)(param_1 + 0x70) != -1) &&
     (*(char *)(DAT_005912a0 + 0xb8 + *(short *)(param_1 + 0x70) * 0xc948) == '\0')) {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
  }
  sVar8 = 0;
  iVar15 = 0;
  do {
    if (0 < *(short *)(param_1 + 200 + iVar15)) {
      if (*(float *)(param_1 + 0xf8 + iVar15) <= _DAT_00575310) {
        *(undefined4 *)(param_1 + 0xf8 + iVar15) = 0;
      }
      else {
        local_14 = *(float *)(param_1 + 0xf8 + iVar15) - (float)_DAT_00735448;
        *(float *)(param_1 + 0xf8 + iVar15) = local_14;
      }
      if (((*(ushort *)(DAT_005912b4 + 0x26 + iVar15) & 0x20) != 0) &&
         (0 < (short)((short)iVar14 + uVar9))) {
        *(undefined4 *)(param_1 + 0xf8 + iVar15) = 0x3f800000;
      }
    }
    sVar8 = sVar8 + 1;
    iVar15 = iVar15 + 200;
  } while (sVar8 < 0x100);
  if (*(short *)(param_1 + 0x70) == -1) {
    sVar8 = 0;
    iVar14 = 0;
    do {
      if ((*(short *)(DAT_005912b4 + 6 + iVar14) == 99) && (0 < *(short *)(param_1 + 200 + iVar14)))
      {
        *(undefined4 *)(param_1 + 0xf8 + iVar14) = *(undefined4 *)(DAT_005912b4 + 0x30 + iVar14);
      }
      sVar8 = sVar8 + 1;
      iVar14 = iVar14 + 200;
    } while (sVar8 < 0x100);
  }
  if (cVar5 == '\0') {
    *(undefined2 *)(param_1 + 0xc8de) = 0xffff;
  }
  else {
    *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_00575448;
    *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) * (float)_DAT_00575448;
    local_14 = *(float *)(param_1 + 0x48) * (float)_DAT_00575448;
    *(float *)(param_1 + 0x48) = local_14;
    if (((*(short *)(param_1 + 0xc8d2) == -1) && (*(short *)(param_1 + 0x8c) == -1)) &&
       (*(short *)(param_1 + 0x9a) == 0)) {
      if (*(short *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc) < 3) {
        FUN_00469810((int)*(short *)(param_1 + 0x86));
      }
      *(undefined2 *)(param_1 + 0x9a) = 0xffff;
      *(undefined1 *)(param_1 + 0xbb) = 0;
      *(undefined1 *)(param_1 + 0xb9) = 1;
      *(undefined2 *)(param_1 + 0x88) =
           *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc);
      FUN_00462ec0();
      DAT_00596d22 = 1;
    }
    else {
      cVar7 = FUN_0046e540(param_1);
      if (cVar7 != '\0') {
        if ((*(ushort *)(DAT_005912a4 + 0x9e8 + *(short *)(param_1 + 0x76) * 0xabc) & 0x10) == 0) {
          fVar18 = (float10)FUN_004637a0(param_1);
          local_14 = (float)(fVar18 * (float10)_DAT_00575468 + (float10)_DAT_00575440);
          *(float *)(param_1 + 0x58) = local_14;
        }
        else {
          fVar18 = (float10)FUN_004637a0(param_1);
          local_14 = (float)(fVar18 * (float10)_DAT_00575460 + (float10)_DAT_00575440);
          *(float *)(param_1 + 0x58) = local_14;
        }
        if (*(short *)(DAT_005912a0 + 0x70) == *(short *)(param_1 + 0x86)) {
          DAT_00596d26 = 1;
        }
        if (-1 < *(short *)(param_1 + 0xc8de)) {
          *(undefined2 *)(param_1 + 0x9a) = 0;
          *(undefined4 *)(param_1 + 0x54) = 0;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          if (*(short *)(param_1 + 0xc8de) == 0) {
            *(undefined2 *)(param_1 + 0x88) = 5;
            FUN_004b8ca0(local_14c,0x7d2,0x80);
            FUN_0047e2d0(local_14c,0xfa,0,0xc,&DAT_00733b44,0,0);
            FUN_0046aad0(DAT_00591570,8,(int)DAT_007353f2,(int)DAT_007353f2);
          }
          else {
            if (*(short *)(param_1 + 0xc8de) == 1) {
              *(undefined1 *)(param_1 + 0xbb) = 1;
            }
            else {
              *(undefined1 *)(param_1 + 0xbb) = 0;
            }
            *(undefined2 *)(param_1 + 0x88) = 6;
            FUN_004b8ca0(local_14c,0x7d2,0x7f);
            FUN_0047e2d0(local_14c,0xfa,0,0xc,&DAT_00733b44,0,0);
            FUN_0046aad0(DAT_00591570,8,(int)DAT_007353f2,(int)DAT_007353f2);
          }
        }
      }
    }
  }
  if (*(short *)(param_1 + 0xc8d0) != -1) {
    fVar1 = *(float *)(DAT_005912d4 + 0x61c + *(short *)(param_1 + 0xc8d0) * 0x794);
    if ((byte)(fVar1 < _DAT_00575310 |
              (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575310)) << 10) >> 8)) == 1) {
      fVar18 = (float10)FUN_00463550(param_1);
      *(float *)(param_1 + 0x54) = (float)fVar18;
      fVar18 = (float10)FUN_004637a0(param_1);
      *(float *)(param_1 + 0x58) = (float)fVar18;
    }
    iVar14 = *(short *)(param_1 + 0xc8d0) * 0x794;
    if ((((*(short *)(iVar14 + 0xe + DAT_005912d4) != -1) &&
         (*(char *)(iVar14 + 0x620 + DAT_005912d4) != '\0')) &&
        ((*(float *)(DAT_005912a0 + 0x50) <= _DAT_00575310 &&
         ((cVar7 = FUN_00464a90(DAT_005912a0,param_1), cVar7 != '\0' &&
          (cVar7 = FUN_004688e0(param_1), cVar7 == '\0')))))) &&
       (cVar7 = FUN_00410e80(param_1), cVar7 == '\0')) {
      local_14 = (float)((uint)local_14 & 0xffffff00);
      bVar16 = true;
      cVar7 = FUN_004687b0(param_1);
      if (cVar7 == '\0') {
        uVar9 = *(ushort *)(DAT_005912d4 + 0x14 + *(short *)(param_1 + 0xc8d0) * 0x794);
        if ((uVar9 & 0x20) != 0) goto LAB_004334cf;
      }
      else {
        uVar9 = *(ushort *)(DAT_005912d4 + 0x14 + *(short *)(param_1 + 0xc8d0) * 0x794);
        if ((uVar9 & 0x20) == 0) {
LAB_004334cf:
          bVar16 = false;
        }
      }
      if (((uVar9 & 0x10) != 0) && (cVar7 = FUN_004687b0(param_1), cVar7 == '\0')) {
        if (*(char *)(param_1 + 0xbc) == '\0') {
          cVar7 = FUN_0040f6d0(param_1);
          if (cVar7 == '\0') {
            bVar16 = false;
          }
          else {
            bVar16 = true;
            local_14 = (float)CONCAT31(local_14._1_3_,1);
          }
        }
        else {
          bVar16 = false;
        }
      }
      iVar14 = *(short *)(param_1 + 0xc8d0) * 0x794;
      uVar9 = *(ushort *)(iVar14 + 0x14 + DAT_005912d4);
      if (((uVar9 & 4) != 0) && (*(char *)(iVar14 + 0x621 + DAT_005912d4) == '\0')) {
        bVar16 = false;
      }
      if (((uVar9 & 8) != 0) && (cVar7 = FUN_0040fd20(param_1), cVar7 == '\0')) {
        bVar16 = false;
      }
      iVar14 = *(short *)(param_1 + 0xc8d0) * 0x794;
      if ((*(short *)(iVar14 + 0x10 + DAT_005912d4) != -1) &&
         ((*(ushort *)(iVar14 + 0x14 + DAT_005912d4) & 0x400) != 0)) {
        DAT_00773eea = 1;
        DAT_0077430e = *(undefined2 *)(param_1 + 0x86);
        cVar7 = FUN_00441b40((int)*(short *)(DAT_005912d4 + 0x10 +
                                            *(short *)(param_1 + 0xc8d0) * 0x794),0);
        if (cVar7 == '\0') {
          bVar16 = false;
        }
        DAT_00773eea = 0;
        DAT_0077430e = 0xffff;
      }
      if (((*(ushort *)(DAT_005912d4 + 0x14 + *(short *)(param_1 + 0xc8d0) * 0x794) & 0x800) != 0)
         && (cVar7 = FUN_004112a0(param_1), cVar7 != '\0')) {
        bVar16 = false;
      }
      uVar9 = *(ushort *)(DAT_005912d4 + 0x14 + *(short *)(param_1 + 0xc8d0) * 0x794);
      if (((uVar9 & 0x1000) != 0) &&
         (*(short *)(DAT_005912a4 + 0x12 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) == 1)) {
        bVar16 = false;
      }
      if (((uVar9 & 0x2000) != 0) &&
         (*(short *)(DAT_005912a4 + 0x12 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) == 2)) {
        bVar16 = false;
      }
      if (((uVar9 & 0x4000) != 0) &&
         (2 < *(short *)(DAT_005912a4 + 0x12 + *(short *)(DAT_005912a0 + 0x76) * 0xabc))) {
        bVar16 = false;
      }
      if (((uVar9 & 0x80) != 0) && (*(char *)(param_1 + 0xbc) != '\0')) {
        bVar16 = false;
      }
      if ((bVar16) &&
         ((((sVar8 = FUN_004683b0(0x8c), sVar8 == 0 && (DAT_00597a12 < 1)) &&
           (uVar10 = FUN_004d5e10(), *(int *)(param_1 + 0xac) + 0xa8cU < uVar10)) ||
          (local_14._0_1_ != '\0')))) {
        DAT_0077430e = *(undefined2 *)(param_1 + 0x86);
        FUN_00426d10((int)*(short *)(DAT_005912d4 + 0xe + *(short *)(param_1 + 0xc8d0) * 0x794));
        DAT_0077430e = 0xffff;
        *(undefined1 *)(param_1 + 0xbc) = 1;
        uVar11 = FUN_004d5e10();
        *(undefined4 *)(param_1 + 0xac) = uVar11;
      }
    }
  }
  if (*(short *)(param_1 + 0xc8dc) != -1) {
    fVar18 = (float10)FUN_004640a0(DAT_005912a0);
    local_18 = (float)(fVar18 * (float10)_DAT_00575330);
    if (*(short *)(param_1 + 0xc8dc) == *(short *)(param_1 + 0x86)) {
      local_4c = 0.0;
      local_28._0_4_ = 0.0;
    }
    else {
      iVar14 = *(short *)(param_1 + 0xc8dc) * 0xc948;
      local_4c = *(float *)(iVar14 + 0x20 + DAT_005912a0);
      local_28._0_4_ = *(float *)(iVar14 + 0x24 + DAT_005912a0);
    }
    if ((byte)(local_4c + local_18 < *(float *)(param_1 + 0x20) |
              (byte)((ushort)((ushort)(NAN(local_4c + local_18) || NAN(*(float *)(param_1 + 0x20)))
                             << 10) >> 8)) == 1) {
      *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) - local_18;
    }
    if (*(float *)(param_1 + 0x20) < local_4c - local_18) {
      *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) + local_18;
    }
    if ((byte)(local_28._0_4_ + local_18 < *(float *)(param_1 + 0x24) |
              (byte)((ushort)((ushort)(NAN(local_28._0_4_ + local_18) ||
                                      NAN(*(float *)(param_1 + 0x24))) << 10) >> 8)) == 1) {
      *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) - local_18;
    }
    if (*(float *)(param_1 + 0x24) < local_28._0_4_ - local_18) {
      *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) + local_18;
    }
    fVar1 = ABS(*(float *)(param_1 + 0x20) - local_4c);
    if ((byte)(fVar1 < local_18 | (byte)((ushort)((ushort)(NAN(fVar1) || NAN(local_18)) << 10) >> 8)
              ) == 1) {
      *(float *)(param_1 + 0x20) = local_4c;
    }
    fVar1 = ABS(*(float *)(param_1 + 0x24) - local_28._0_4_);
    local_14 = local_18;
    if ((byte)(fVar1 < local_18 | (byte)((ushort)((ushort)(NAN(fVar1) || NAN(local_18)) << 10) >> 8)
              ) == 1) {
      *(float *)(param_1 + 0x24) = local_28._0_4_;
    }
  }
  if (cVar6 != '\0') {
    cVar6 = FUN_00467e80(param_1);
    if (cVar6 == '\0') {
      FUN_00468190(param_1);
    }
    sVar8 = FUN_00464db0(param_1);
    if (0 < sVar8) {
      local_28 = (double)CONCAT44(local_28._4_4_,(int)sVar8);
      local_14 = *(float *)(param_1 + 0x38) -
                 (float)(int)sVar8 * (float)_DAT_00575470 * (float)_DAT_00735448;
      *(float *)(param_1 + 0x38) = local_14;
      if (*(float *)(param_1 + 0x38) <= _DAT_00575310) {
        *(undefined4 *)(param_1 + 0x38) = 0;
      }
    }
    sVar8 = FUN_00465090(param_1);
    if (0 < sVar8) {
      local_28 = (double)CONCAT44(local_28._4_4_,(int)sVar8);
      if ((float)(int)sVar8 <= *(float *)(param_1 + 0x54)) {
        local_28 = (double)CONCAT44(local_28._4_4_,(int)sVar8);
        local_14 = *(float *)(param_1 + 0x54) -
                   (float)(int)sVar8 * (float)_DAT_00575470 * (float)_DAT_00735448;
        *(float *)(param_1 + 0x54) = local_14;
        if (*(float *)(param_1 + 0x54) <= _DAT_00575310) {
          *(undefined4 *)(param_1 + 0x54) = 0;
        }
      }
    }
  }
  iVar14 = *(short *)(param_1 + 0x76) * 0xabc;
  fVar1 = *(float *)(iVar14 + 0x3c + DAT_005912a4);
  if (((byte)((byte)((ushort)((ushort)NAN(fVar1) << 10) >> 8) |
             (byte)((ushort)((ushort)(fVar1 == 0.0) << 0xe) >> 8)) == 0x40) &&
     (fVar1 = *(float *)(iVar14 + 0x40 + DAT_005912a4),
     (byte)((byte)((ushort)((ushort)NAN(fVar1) << 10) >> 8) |
           (byte)((ushort)((ushort)(fVar1 == 0.0) << 0xe) >> 8)) == 0x40)) {
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0;
  }
  else {
    FUN_004642e0(param_1);
    cVar6 = FUN_0046df70(param_1);
    if (cVar6 != '\0') {
      FUN_0043b020(param_1);
    }
    if (DAT_00596d3b == '\0') {
      *(float *)(param_1 + 0x18) =
           *(float *)(param_1 + 0x20) * (float)_DAT_00735448 + *(float *)(param_1 + 0x18);
      local_14 = *(float *)(param_1 + 0x24) * (float)_DAT_00735448 + *(float *)(param_1 + 0x1c);
      *(float *)(param_1 + 0x1c) = local_14;
    }
  }
  if (_DAT_00575310 < *(float *)(param_1 + 0x5c)) {
    fVar18 = (float10)FUN_0046c080(param_1);
    local_14 = (float)((float10)*(float *)(param_1 + 0x5c) - fVar18 * (float10)_DAT_00735448);
    *(float *)(param_1 + 0x5c) = local_14;
    fVar18 = (float10)FUN_0046c160(param_1);
    local_18 = (float)fVar18;
    if ((float10)_DAT_00575478 < fVar18) {
      local_18 = 0.7;
    }
    fVar18 = (float10)FUN_004642e0(param_1);
    local_18 = (float)(((float10)1 - (float10)local_18) * fVar18);
    if (local_18 < *(float *)(param_1 + 0x20)) {
      local_14 = (float)((float10)*(float *)(param_1 + 0x20) -
                        (float10)_DAT_00735448 * (float10)_DAT_00575480);
      *(float *)(param_1 + 0x20) = local_14;
    }
    if (*(float *)(param_1 + 0x20) < -local_18) {
      local_14 = (float)((float10)_DAT_00735448 * (float10)_DAT_00575480 +
                        (float10)*(float *)(param_1 + 0x20));
      *(float *)(param_1 + 0x20) = local_14;
    }
    if (local_18 < *(float *)(param_1 + 0x24)) {
      local_14 = (float)((float10)*(float *)(param_1 + 0x24) -
                        (float10)_DAT_00735448 * (float10)_DAT_00575480);
      *(float *)(param_1 + 0x24) = local_14;
    }
    if (*(float *)(param_1 + 0x24) < -local_18) {
      local_14 = (float)((float10)_DAT_00735448 * (float10)_DAT_00575480 +
                        (float10)*(float *)(param_1 + 0x24));
      *(float *)(param_1 + 0x24) = local_14;
    }
  }
  else {
    *(undefined4 *)(param_1 + 0x5c) = 0;
  }
  if ((cVar5 == '\0') && (DAT_00596d3b == '\0')) {
    fVar1 = *(float *)(param_1 + 0x4c);
    bVar12 = fVar1 < _DAT_00575310 |
             (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575310)) << 10) >> 8) |
             (byte)((ushort)((ushort)(fVar1 == _DAT_00575310) << 0xe) >> 8);
    if ((bVar12 == 1) || ((bVar12 == 0x40 || (cVar5 = FUN_00416070(param_1), cVar5 != '\0')))) {
      local_20 = *(float *)(param_1 + 0x44);
      local_4c = (float)(int)*(short *)(param_1 + 0x68) - local_20;
      if (_DAT_005753b8 <= local_4c) {
        local_4c = local_4c - _DAT_005753b8;
      }
      if ((byte)(local_4c < _DAT_00575310 |
                (byte)((ushort)((ushort)(NAN(local_4c) || NAN(_DAT_00575310)) << 10) >> 8)) == 1) {
        local_4c = local_4c + _DAT_005753b8;
      }
      local_28._0_4_ = (float)(int)ROUND(local_20);
      local_1c = local_20 - (float)(int)local_28._0_4_;
      if ((int)local_20 < 0) {
        uVar9 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      sVar8 = FUN_0046b210((int)*(short *)(param_1 + 0x68),
                           (int)(short)(SUB42(local_28._0_4_,0) + uVar9));
      uVar10 = (int)sVar8 >> 0x1f;
      iVar14 = ((int)sVar8 ^ uVar10) - uVar10;
      local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
      local_14 = (float)iVar14;
      fVar18 = (float10)FUN_00463e70(param_1);
      if ((float10)local_14 <= fVar18 * (float10)_DAT_00735448) {
        local_28 = (double)CONCAT44(local_28._4_4_,(int)*(short *)(param_1 + 0x68));
        *(float *)(param_1 + 0x44) = (float)(int)*(short *)(param_1 + 0x68);
      }
      else if (local_4c <= _DAT_00575450) {
        fVar18 = (float10)FUN_00463e70(param_1);
        local_14 = (float)(fVar18 * (float10)_DAT_00735448 + (float10)*(float *)(param_1 + 0x44));
        *(float *)(param_1 + 0x44) = local_14;
        local_3c = 1;
      }
      else {
        fVar18 = (float10)FUN_00463e70(param_1);
        local_14 = (float)((float10)*(float *)(param_1 + 0x44) - fVar18 * (float10)_DAT_00735448);
        *(float *)(param_1 + 0x44) = local_14;
        local_3c = 0xffffffff;
      }
    }
    fVar18 = (float10)FUN_00463550(param_1);
    if ((float10)*(float *)(param_1 + 0x54) < fVar18) {
      fVar18 = (float10)FUN_00463680(param_1);
      local_14 = (float)(fVar18 * (float10)_DAT_00735448 + (float10)*(float *)(param_1 + 0x54));
      *(float *)(param_1 + 0x54) = local_14;
    }
    fVar18 = (float10)FUN_004637a0(param_1);
    if ((float10)*(float *)(param_1 + 0x58) < fVar18) {
      fVar18 = (float10)FUN_004638e0(param_1);
      local_14 = (float)(fVar18 * (float10)_DAT_00735448 + (float10)*(float *)(param_1 + 0x58));
      *(float *)(param_1 + 0x58) = local_14;
    }
  }
  if (_DAT_005753b8 <= *(float *)(param_1 + 0x44)) {
    *(float *)(param_1 + 0x44) = *(float *)(param_1 + 0x44) - _DAT_005753b8;
  }
  if ((byte)(*(float *)(param_1 + 0x44) < _DAT_00575310 |
            (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x44)) || NAN(_DAT_00575310)) << 10)
                  >> 8)) == 1) {
    *(float *)(param_1 + 0x44) = *(float *)(param_1 + 0x44) + _DAT_005753b8;
  }
  if (((_DAT_00575310 < *(float *)(param_1 + 0x50)) &&
      (cVar5 = FUN_004687b0(param_1), cVar5 == '\0')) && (DAT_00596d3b == '\0')) {
    fVar18 = (float10)FUN_00463e70(param_1);
    local_14 = (float)fVar18;
    local_20 = *(float *)(param_1 + 0x44);
    iVar14 = (int)ROUND(local_20);
    local_1c = local_20 - (float)iVar14;
    if ((int)local_20 < 0) {
      uVar9 = (ushort)(0 < (int)local_1c);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
    }
    local_28._0_4_ = (float)iVar14;
    sVar8 = FUN_0046b210((int)(short)((short)iVar14 + uVar9),(int)*(short *)(param_1 + 0x68));
    uVar10 = (int)sVar8 >> 0x1f;
    iVar14 = ((int)sVar8 ^ uVar10) - uVar10;
    local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
    fVar1 = (float)iVar14;
    bVar12 = fVar1 < local_14 | (byte)((ushort)((ushort)(NAN(fVar1) || NAN(local_14)) << 10) >> 8) |
             (byte)((ushort)((ushort)(fVar1 == local_14) << 0xe) >> 8);
    if (bVar12 == 1 || bVar12 == 0x40) {
      cVar5 = FUN_00410e80(param_1);
      if (cVar5 == '\0') {
        *(undefined4 *)(param_1 + 0x50) = 0;
      }
      else {
        *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_00575488;
        local_14 = *(float *)(param_1 + 0x24) * (float)_DAT_00575488;
        *(float *)(param_1 + 0x24) = local_14;
        local_18 = 0.0;
        if (*(short *)(param_1 + 0x9a) != -1) {
          *(undefined2 *)(param_1 + 0x68) =
               *(undefined2 *)(DAT_005912a0 + 0x68 + *(short *)(param_1 + 0x9a) * 0xc948);
        }
        if (*(short *)(param_1 + 0x9a) == 0) {
          if (_DAT_00575318 < *(float *)(DAT_005912a0 + 0x50)) {
            sVar8 = FUN_0046efb0();
            local_28 = (double)(int)sVar8 * _DAT_00575368;
            if (DAT_00596d34 == '\0') {
              local_30 = 0.0;
              uStack_2c = 0x3ff00000;
            }
            else {
              local_30 = 9.491957e+20;
              uStack_2c = 0x3fe55810;
            }
            iVar14 = FUN_004d5e10();
            local_38 = iVar14 - *(int *)(DAT_005912a0 + 0xa4);
            uStack_34 = 0;
            local_18 = (float)(((float10)local_38 * (float10)(double)CONCAT44(uStack_2c,local_30) *
                               (float10)*(float *)(DAT_005912a4 + 0x44 +
                                                  *(short *)(DAT_005912a0 + 0x76) * 0xabc)) /
                              (float10)local_28);
            fVar1 = *(float *)(DAT_005912a4 + 0x44 + *(short *)(DAT_005912a0 + 0x76) * 0xabc);
            local_14 = local_18;
            if ((byte)((byte)((ushort)((ushort)NAN(fVar1) << 10) >> 8) |
                      (byte)((ushort)((ushort)(fVar1 == 0.0) << 0xe) >> 8)) != 0x40) {
              local_18 = local_18 - (float)_DAT_00575490 / fVar1;
              local_14 = local_18;
            }
          }
        }
        else {
          sVar8 = FUN_0046efb0();
          local_28 = (double)(int)sVar8 * _DAT_00575368;
          if (DAT_00596d34 == '\0') {
            uStack_44 = 0x3ff00000;
          }
          else {
            uStack_44 = 0x3fe00000;
          }
          local_48 = 0;
          iVar14 = FUN_004d5e10();
          local_38 = iVar14 - *(int *)(param_1 + 0xa4);
          uStack_34 = 0;
          local_18 = (float)(((float10)local_38 * (float10)(double)CONCAT44(uStack_44,local_48) *
                             (float10)*(float *)(DAT_005912a4 + 0x44 +
                                                *(short *)(param_1 + 0x76) * 0xabc)) /
                            (float10)local_28);
          fVar1 = *(float *)(DAT_005912a4 + 0x44 + *(short *)(param_1 + 0x76) * 0xabc);
          local_14 = local_18;
          if ((byte)((byte)((ushort)((ushort)NAN(fVar1) << 10) >> 8) |
                    (byte)((ushort)((ushort)(fVar1 == 0.0) << 0xe) >> 8)) != 0x40) {
            local_18 = local_18 - (float)_DAT_00575498 / fVar1;
            local_14 = local_18;
          }
        }
        if ((float)_DAT_00575388 < local_18) {
          local_18 = 50.0;
        }
        if ((float)_DAT_005753b0 < local_18) {
          local_14 = local_18 * (float)_DAT_00735448;
          local_20 = *(float *)(param_1 + 0x44);
          iVar14 = (int)ROUND(local_20);
          local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
          local_1c = local_20 - (float)iVar14;
          if ((int)local_20 < 0) {
            uVar9 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          FUN_0043b4a0((int)(short)((short)iVar14 + uVar9),local_14,param_1 + 0x18);
          if ((*(short *)(param_1 + 0xc8d4) < 0x20) &&
             (*(short *)(param_1 + 0xc8d4) = *(short *)(param_1 + 0xc8d4) + 3,
             0x20 < *(short *)(param_1 + 0xc8d4))) {
            *(undefined2 *)(param_1 + 0xc8d4) = 0x20;
          }
        }
      }
    }
    else {
      uVar11 = FUN_004d5e10();
      *(undefined4 *)(param_1 + 0xa4) = uVar11;
    }
  }
  fVar1 = *(float *)(param_1 + 0x4c);
  bVar12 = fVar1 < _DAT_00575310 |
           (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575310)) << 10) >> 8) |
           (byte)((ushort)((ushort)(fVar1 == _DAT_00575310) << 0xe) >> 8);
  if (((bVar12 == 1) || (bVar12 == 0x40)) ||
     ((cVar5 = FUN_00416070(param_1), cVar5 != '\0' || (*(short *)(param_1 + 0x76) == 0x2ff)))) {
    if ((byte)((byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x30)) || NAN((float)_DAT_005753b0)
                                       ) << 10) >> 8) |
              (byte)((ushort)((ushort)(*(float *)(param_1 + 0x30) == (float)_DAT_005753b0) << 0xe)
                    >> 8)) != 0x40) {
      local_30 = *(float *)(param_1 + 0x34);
      if ((byte)((byte)((ushort)((ushort)(NAN(local_30) || NAN((float)_DAT_005753b0)) << 10) >> 8) |
                (byte)((ushort)((ushort)(local_30 == (float)_DAT_005753b0) << 0xe) >> 8)) == 0x40) {
        if (*(float *)(param_1 + 0x50) <= _DAT_00575310) {
          fVar18 = (float10)FUN_004642e0(param_1);
          local_4c = (float)fVar18;
          cVar5 = FUN_0046df70(param_1);
          if (cVar5 == '\0') {
            local_14 = *(float *)(param_1 + 0x30) * (float)_DAT_00735448;
            local_20 = *(float *)(param_1 + 0x44);
            iVar14 = (int)ROUND(local_20);
            local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
            local_1c = local_20 - (float)iVar14;
            if ((int)local_20 < 0) {
              uVar9 = (ushort)(0 < (int)local_1c);
            }
            else {
              uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
            }
            FUN_0043b4e0((int)(short)((short)iVar14 + uVar9),local_14,param_1 + 0x20,local_4c);
          }
          else {
            local_14 = *(float *)(param_1 + 0x30) * (float)_DAT_00735448 +
                       *(float *)(param_1 + 0x48);
            *(float *)(param_1 + 0x48) = local_14;
            if (local_4c < *(float *)(param_1 + 0x48)) {
              *(float *)(param_1 + 0x48) = local_4c;
            }
            if ((byte)(*(float *)(param_1 + 0x48) < (float)_DAT_005753b0 |
                      (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x48)) ||
                                              NAN((float)_DAT_005753b0)) << 10) >> 8)) == 1) {
              *(undefined4 *)(param_1 + 0x48) = 0;
            }
          }
        }
      }
      else if (local_30 <= (float)_DAT_005753b0) {
        cVar5 = FUN_0046df70(param_1);
        if (cVar5 == '\0') {
          *(undefined4 *)(param_1 + 0x24) = 0;
          *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x24);
          local_20 = *(float *)(param_1 + 0x44);
          iVar14 = (int)ROUND(local_20);
          local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
          local_1c = local_20 - (float)iVar14;
          if ((int)local_20 < 0) {
            uVar9 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          FUN_0043b4a0((int)(short)((short)iVar14 + uVar9),ABS(*(float *)(param_1 + 0x34)),
                       param_1 + 0x20);
        }
        else {
          *(float *)(param_1 + 0x48) = ABS(*(float *)(param_1 + 0x34));
        }
        *(float *)(param_1 + 0x34) = *(float *)(param_1 + 0x34) + ABS(*(float *)(param_1 + 0x30));
        sVar8 = *(short *)(param_1 + 0x9a);
        if ((sVar8 == -1) || (0x3f < sVar8)) {
          fVar18 = (float10)FUN_004642e0(param_1);
          local_18 = (float)fVar18;
        }
        else {
          fVar18 = (float10)FUN_004642e0(sVar8 * 0xc948 + DAT_005912a0);
          local_4c = (float)fVar18;
          fVar18 = (float10)FUN_004642e0(param_1);
          if ((byte)(fVar18 < (float10)local_4c |
                    (byte)((ushort)((ushort)(NAN(fVar18) || NAN((float10)local_4c)) << 10) >> 8)) ==
              1) {
            fVar18 = (float10)FUN_004642e0(param_1);
            local_18 = (float)fVar18;
          }
          else {
            fVar18 = (float10)FUN_004642e0(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0);
            local_18 = (float)fVar18;
          }
        }
        if ((byte)(local_18 < (float)_DAT_00575458 |
                  (byte)((ushort)((ushort)(NAN(local_18) || NAN((float)_DAT_00575458)) << 10) >> 8))
            == 1) {
          local_18 = -1.0;
        }
        fVar1 = *(float *)(param_1 + 0x34);
        fVar3 = -local_18;
        bVar12 = fVar3 < fVar1 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar1)) << 10) >> 8) |
                 (byte)((ushort)((ushort)(fVar3 == fVar1) << 0xe) >> 8);
        if (((bVar12 == 1) || (bVar12 == 0x40)) || (_DAT_00575310 <= fVar1)) {
          FUN_00410dd0(param_1);
          cVar5 = FUN_0046df70(param_1);
          if (cVar5 != '\0') {
            *(float *)(param_1 + 0x34) = local_18;
            *(undefined4 *)(param_1 + 0x20) = 0;
            *(undefined4 *)(param_1 + 0x24) = 0;
          }
          if ((*(short *)(param_1 + 0x9a) == -1) && (*(short *)(param_1 + 0xc8d0) != 0x3ff)) {
            sVar8 = FUN_004683b0(0x1e);
            local_28 = (double)CONCAT44(local_28._4_4_,sVar8 + 0x1e);
            *(float *)(param_1 + 0x4c) = (float)(sVar8 + 0x1e);
          }
        }
      }
      else {
        cVar5 = FUN_0046df70(param_1);
        if (cVar5 == '\0') {
          local_14 = *(float *)(param_1 + 0x30) * (float)_DAT_00735448;
          local_20 = *(float *)(param_1 + 0x44);
          iVar14 = (int)ROUND(local_20);
          local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
          local_1c = local_20 - (float)iVar14;
          if ((int)local_20 < 0) {
            uVar9 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          FUN_0043b4e0((int)(short)((short)iVar14 + uVar9),local_14,param_1 + 0x20,local_30);
        }
        else {
          local_14 = *(float *)(param_1 + 0x30) * (float)_DAT_00735448 + *(float *)(param_1 + 0x48);
          *(float *)(param_1 + 0x48) = local_14;
          if (local_30 < *(float *)(param_1 + 0x48)) {
            *(float *)(param_1 + 0x48) = local_30;
          }
          if ((byte)(*(float *)(param_1 + 0x48) < (float)_DAT_005753b0 |
                    (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x48)) ||
                                            NAN((float)_DAT_005753b0)) << 10) >> 8)) == 1) {
            *(undefined4 *)(param_1 + 0x48) = 0;
          }
        }
      }
    }
    if ((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)(param_1 + 0x76) * 0xabc) & 1) != 0) {
      if ((short)local_3c == 1) {
        if ((byte)(*(float *)(param_1 + 0xc8e4) < _DAT_005754b4 |
                  (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0xc8e4)) || NAN(_DAT_005754b4))
                                 << 10) >> 8)) == 1) {
          local_14 = *(float *)(param_1 + 0xc8e4) + (float)_DAT_00735448;
          *(float *)(param_1 + 0xc8e4) = local_14;
        }
      }
      else if ((short)local_3c == -1) {
        if (_DAT_005754a8 < *(float *)(param_1 + 0xc8e4)) {
          local_14 = *(float *)(param_1 + 0xc8e4) - (float)_DAT_00735448;
          *(float *)(param_1 + 0xc8e4) = local_14;
        }
      }
      else if ((float)_DAT_00735448 <= *(float *)(param_1 + 0xc8e4)) {
        local_14 = *(float *)(param_1 + 0xc8e4) - (float)_DAT_00735448;
        *(float *)(param_1 + 0xc8e4) = local_14;
      }
      else if (-(float)_DAT_00735448 < *(float *)(param_1 + 0xc8e4)) {
        *(undefined4 *)(param_1 + 0xc8e4) = 0;
      }
      else {
        local_14 = *(float *)(param_1 + 0xc8e4) + (float)_DAT_00735448;
        *(float *)(param_1 + 0xc8e4) = local_14;
      }
      fVar1 = *(float *)(param_1 + 0xc8e4);
      if (_DAT_005754ac < fVar1) {
        *(undefined2 *)(param_1 + 0xc8f8) = 1;
      }
      else if ((byte)(fVar1 < _DAT_005754b0 |
                     (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_005754b0)) << 10) >> 8)) == 1)
      {
        *(undefined2 *)(param_1 + 0xc8f8) = 0xffff;
      }
      else {
        *(undefined2 *)(param_1 + 0xc8f8) = 0;
      }
      if (((*(short *)(param_1 + 0xc8f8) != 0) &&
          ((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)(param_1 + 0x76) * 0xabc) & 2) != 0)) &&
         (*(short *)(param_1 + 0xc8d4) < 0x18)) {
        *(short *)(param_1 + 0xc8d4) = *(short *)(param_1 + 0xc8d4) + 2;
      }
    }
    if (*(float *)(param_1 + 0x30) <= _DAT_00575310) {
LAB_00435197:
      sVar8 = *(short *)(param_1 + 0xc8d4);
      bVar17 = false;
      bVar16 = sVar8 == 0;
LAB_0043519f:
      if (!bVar16 && bVar17 == sVar8 < 0) {
        *(short *)(param_1 + 0xc8d4) = *(short *)(param_1 + 0xc8d4) + -1;
      }
    }
    else {
      fVar1 = *(float *)(param_1 + 0x4c);
      bVar12 = fVar1 < _DAT_00575310 |
               (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575310)) << 10) >> 8) |
               (byte)((ushort)((ushort)(fVar1 == _DAT_00575310) << 0xe) >> 8);
      if (((bVar12 != 1) && (bVar12 != 0x40)) && (cVar5 = FUN_00416070(param_1), cVar5 == '\0'))
      goto LAB_00435197;
      if ((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)(param_1 + 0x76) * 0xabc) & 1) != 0) {
        *(short *)(param_1 + 0xc8f8) = (short)local_3c;
      }
      fVar18 = (float10)FUN_004640a0(param_1);
      if ((float10)*(float *)(param_1 + 0x30) < fVar18 * (float10)DAT_0057531c) {
        sVar2 = *(short *)(param_1 + 0xc8d4);
        if (sVar2 < 0x18) {
          *(short *)(param_1 + 0xc8d4) = *(short *)(param_1 + 0xc8d4) + 1;
          goto LAB_004351a9;
        }
        bVar17 = SBORROW2(sVar2,0x18);
        sVar8 = sVar2 + -0x18;
        bVar16 = sVar2 == 0x18;
        goto LAB_0043519f;
      }
      if (*(short *)(param_1 + 0xc8d4) < 0x20) {
        *(short *)(param_1 + 0xc8d4) = *(short *)(param_1 + 0xc8d4) + 1;
      }
    }
LAB_004351a9:
    if ((*(char *)(param_1 + 0xba) != '\0') && (*(short *)(param_1 + 0x72) != -1)) {
      if ((*(ushort *)(DAT_005912b4 + 0x20 + *(short *)(param_1 + 0x72) * 200) & 2) == 0) {
        FUN_00414550(param_1);
        *(undefined2 *)(param_1 + 0x72) = 0xffff;
        *(undefined1 *)(param_1 + 0xba) = 0;
      }
      else {
        FUN_00414550(param_1);
      }
    }
  }
  if ((_DAT_00575310 < *(float *)(param_1 + 0x4c)) && (*(short *)(param_1 + 0x76) != 0x2ff)) {
    local_14 = *(float *)(param_1 + 0x4c) - (float)_DAT_00735448;
    *(float *)(param_1 + 0x4c) = local_14;
    cVar5 = FUN_00416070(param_1);
    if ((cVar5 == '\0') && (0 < *(short *)(param_1 + 0xc8d4))) {
      *(short *)(param_1 + 0xc8d4) = *(short *)(param_1 + 0xc8d4) + -1;
    }
  }
  if (*(float *)(param_1 + 0x3c) <= _DAT_00575310) goto LAB_00434cbb;
  if (DAT_00596d3b == '\0') {
    *(float *)(param_1 + 0x3c) = *(float *)(param_1 + 0x3c) - _DAT_00575318;
  }
  if (*(short *)(param_1 + 0x9a) == 0) {
    if ((*(short *)(param_1 + 0x88) == 6) &&
       (*(short *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc) < 3)) {
      FUN_00469810((int)*(short *)(param_1 + 0x86));
      DAT_00596d22 = 1;
      FUN_004612c0();
    }
    *(undefined2 *)(param_1 + 0x9a) = 0xffff;
    *(undefined2 *)(param_1 + 0x88) =
         *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc);
  }
  iVar14 = (int)*(short *)(DAT_005912a4 + 0x10 + *(short *)(param_1 + 0x76) * 0xabc);
  local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
  dVar4 = (double)iVar14 * _DAT_005753f8;
  if (((byte)((byte)((ushort)((ushort)(NAN((double)*(float *)(param_1 + 0x3c)) || NAN(dVar4)) << 10)
                    >> 8) |
             (byte)((ushort)((ushort)((double)*(float *)(param_1 + 0x3c) == dVar4) << 0xe) >> 8)) ==
       0x40) && (*(short *)(param_1 + 0xc8d0) != -1)) {
    if ((*(ushort *)(DAT_005912d4 + 0x14 + *(short *)(param_1 + 0xc8d0) * 0x794) & 2) == 0) {
LAB_004353b0:
      bVar16 = false;
    }
    else if (*(short *)(param_1 + 0x98) == -1) {
      bVar16 = true;
    }
    else {
      if ((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88) & 0x100) != 0)
      goto LAB_004353b0;
      bVar16 = true;
    }
    if (bVar16) {
      FUN_00428090(param_1);
      FUN_004692e0(0xffffffff,DAT_00591a80,5,param_1 + 0x18,DAT_005912a0 + 0x18);
    }
  }
  if (0 < *(short *)(param_1 + 0xc908)) {
    iVar14 = *(short *)(param_1 + 0x76) * 0xabc;
    sVar8 = *(short *)(iVar14 + 0x10 + DAT_005912a4);
    local_28 = (double)CONCAT44(local_28._4_4_,(int)sVar8);
    if ((*(float *)(param_1 + 0x3c) <= (float)(int)sVar8 * (float)_DAT_005753f8) &&
       (sVar2 = *(short *)(iVar14 + 0xa20 + DAT_005912a4), 0 < sVar2)) {
      local_20 = (float)((int)sVar8 / (int)sVar2) * (float)_DAT_005754a0;
      iVar14 = (int)ROUND(local_20);
      local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
      local_1c = local_20 - (float)iVar14;
      if ((int)local_20 < 0) {
        uVar9 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      sVar8 = (short)iVar14 + uVar9;
      if (sVar8 < 10) {
        sVar8 = 10;
      }
      if (_DAT_005753b0 < _DAT_00735448) {
        local_20 = (float)(int)sVar8 / (float)_DAT_00735448;
        iVar14 = (int)ROUND(local_20);
        local_28 = (double)CONCAT44(local_28._4_4_,iVar14);
        local_1c = local_20 - (float)iVar14;
        if ((int)local_20 < 0) {
          sVar8 = (short)iVar14 + (ushort)(0 < (int)local_1c);
        }
        else {
          sVar8 = (short)iVar14 - (ushort)(0x80000000 < (uint)local_1c);
        }
      }
      if (((int)DAT_00597992 % (int)sVar8 == 0) || (*(short *)(param_1 + 0xc908) == sVar2)) {
        *(short *)(param_1 + 0xc908) = *(short *)(param_1 + 0xc908) + -1;
        FUN_00428090(param_1);
        FUN_004692e0(0xffffffff,DAT_00591a80,5,param_1 + 0x18,DAT_005912a0 + 0x18);
      }
    }
  }
LAB_00434cbb:
  cVar5 = FUN_00463b30(param_1,&local_18);
  if (cVar5 != '\0') {
    local_14 = local_18 * (float)_DAT_00735448 + *(float *)(param_1 + 0x38);
    *(float *)(param_1 + 0x38) = local_14;
  }
  sVar8 = FUN_00463a20(param_1);
  iVar14 = (int)sVar8;
  if ((float)iVar14 < *(float *)(param_1 + 0x38)) {
    *(float *)(param_1 + 0x38) = (float)iVar14;
  }
  if ((byte)(*(float *)(param_1 + 0x38) < _DAT_00575310 |
            (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x38)) || NAN(_DAT_00575310)) << 10)
                  >> 8)) == 1) {
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  if (_DAT_00575310 < *(float *)(param_1 + 0xc910)) {
    local_14 = (float)((float10)*(float *)(param_1 + 0xc910) -
                      (float10)_DAT_00735448 * (float10)_DAT_005753f8);
    *(float *)(param_1 + 0xc910) = local_14;
    if ((byte)(*(float *)(param_1 + 0xc910) < _DAT_00575310 |
              (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0xc910)) || NAN(_DAT_00575310)) <<
                             10) >> 8)) == 1) {
      *(undefined4 *)(param_1 + 0xc910) = 0;
    }
  }
  sVar8 = *(short *)(param_1 + 0xc8dc);
  local_28._0_4_ = (float)iVar14;
  if (sVar8 != -1) {
    if ((sVar8 != *(short *)(param_1 + 0x86)) &&
       (((*(char *)(sVar8 * 0xc948 + 0xb8 + DAT_005912a0) == '\0' ||
         (cVar5 = FUN_004687b0(DAT_005912a0 + sVar8 * 0xc948), cVar5 != '\0')) ||
        (cVar5 = FUN_004688e0(*(short *)(param_1 + 0xc8dc) * 0xc948 + DAT_005912a0), cVar5 != '\0'))
       )) {
      *(undefined2 *)(param_1 + 0xc8dc) = 0xffff;
      *(undefined4 *)(param_1 + 0xb4) = 0;
    }
    uVar10 = FUN_004d5e10();
    if (*(int *)(param_1 + 0xb4) + 0x1eU <= uVar10) {
      *(undefined2 *)(param_1 + 0xc8dc) = 0xffff;
    }
  }
  cVar5 = FUN_0046f100(param_1);
  if (cVar5 != '\0') {
    *(undefined2 *)(param_1 + 0xc8d4) = 0;
  }
  cVar5 = FUN_004688e0(param_1);
  if (((cVar5 != '\0') && (cVar5 = FUN_00464520(param_1), cVar5 != '\0')) &&
     (local_28._0_4_ =
           (float)(int)*(short *)(DAT_005912a4 + 0x10 + *(short *)(param_1 + 0x76) * 0xabc),
     *(float *)(param_1 + 0x3c) <= (float)(int)local_28._0_4_ * (float)_DAT_005753f8)) {
    sVar8 = FUN_004683b0(3);
    if (sVar8 == 0) {
      sVar8 = FUN_00464600(param_1);
      uVar9 = FUN_0041e640(param_1,(int)sVar8);
      if ((uVar9 & 0xff) != 0xffff) {
        iVar14 = (short)(uVar9 & 0xff) * 0xc948;
        local_20 = *(float *)(iVar14 + 0x54 + DAT_005912a0);
        if (_DAT_00575318 < local_20) {
          iVar15 = (int)ROUND(local_20);
          local_28 = (double)CONCAT44(local_28._4_4_,iVar15);
          local_1c = local_20 - (float)iVar15;
          if ((int)local_20 < 0) {
            uVar9 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar9 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar8 = FUN_004683b0((int)(short)((short)iVar15 + uVar9));
          *(float *)(iVar14 + 0x54 + DAT_005912a0) = (float)(int)sVar8;
        }
        *(float *)(iVar14 + 0x20 + DAT_005912a0) =
             *(float *)(iVar14 + 0x20 + DAT_005912a0) * (float)_DAT_005753f8;
        *(float *)(iVar14 + 0x24 + DAT_005912a0) =
             *(float *)(iVar14 + 0x24 + DAT_005912a0) * (float)_DAT_005753f8;
      }
    }
    sVar8 = 0;
    iVar14 = 0;
    do {
      iVar15 = (short)(sVar8 + 1) * 200;
      *(undefined2 *)(param_1 + 200 + iVar14) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar14) = 0;
      iVar13 = (short)(sVar8 + 2) * 200;
      *(undefined2 *)(param_1 + 200 + iVar15) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar15) = 0;
      iVar15 = (short)(sVar8 + 3) * 200;
      *(undefined2 *)(param_1 + 200 + iVar13) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar13) = 0;
      *(undefined2 *)(param_1 + 200 + iVar15) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar15) = 0;
      iVar13 = (short)(sVar8 + 4) * 200;
      iVar15 = (short)(sVar8 + 5) * 200;
      iVar14 = iVar14 + 0x640;
      *(undefined2 *)(param_1 + 200 + iVar13) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar13) = 0;
      *(undefined2 *)(param_1 + 200 + iVar15) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar15) = 0;
      iVar15 = (short)(sVar8 + 6) * 200;
      iVar13 = (short)(sVar8 + 7) * 200;
      sVar8 = sVar8 + 8;
      *(undefined2 *)(param_1 + 200 + iVar15) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar15) = 0;
      *(undefined2 *)(param_1 + 200 + iVar13) = 0;
      *(undefined2 *)(param_1 + 0xd0 + iVar13) = 0;
    } while (sVar8 < 0x100);
  }
  return;
}

