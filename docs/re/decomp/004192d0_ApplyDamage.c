/* ApplyDamage auto-export 004192d0 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004192d0(int param_1,int param_2,short param_3,short param_4,short param_5,ushort param_6,
                 char param_7,char param_8,char param_9,char param_10,char param_11,short param_12)

{
  short *psVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  char cVar6;
  byte bVar7;
  short sVar8;
  short sVar9;
  uint uVar10;
  float fVar11;
  short sVar12;
  int iVar13;
  int iVar14;
  float10 fVar15;
  float local_134;
  float local_130;
  char local_12a;
  float local_128;
  float local_124;
  char local_11d;
  undefined1 local_11c [256];
  float local_1c;
  undefined8 local_18;
  
  sVar9 = *(short *)(param_1 + 0x86);
  if ((sVar9 < 0) || (0x3f < sVar9)) {
    return;
  }
  if ((*(short *)(param_1 + 0x76) < 0) || (0x2fe < *(short *)(param_1 + 0x76))) {
    return;
  }
  if (*(char *)(param_1 + 0xb8) == '\0') {
    return;
  }
  if (((param_7 != '\0') && (0 < (short)param_6)) && ((short)param_6 < 0x40)) {
    iVar13 = (short)param_6 * 0xc948;
    if (*(short *)(iVar13 + 0xc8d0 + DAT_005912a0) == 0x3ff) {
      if (DAT_0059799e < 0x5b) {
        if (DAT_0059799e < 0x3d) {
          if (0x28 < DAT_0059799e) {
            param_4 = param_4 * 2;
            param_5 = param_5 << 1;
          }
        }
        else {
          param_5 = param_5 * 3;
          param_4 = param_4 * 3;
        }
      }
      else {
        param_5 = param_5 * 5;
        param_4 = param_4 * 5;
      }
    }
    if (sVar9 == *(short *)(iVar13 + 0x70 + DAT_005912a0)) {
      cVar6 = FUN_00415e80(iVar13 + DAT_005912a0);
      if (cVar6 == '\0') {
        sVar9 = *(short *)(iVar13 + 0x9a + DAT_005912a0);
        if (((0 < sVar9) && (sVar9 < 0x40)) &&
           (cVar6 = FUN_00415e80(sVar9 * 0xc948 + DAT_005912a0), cVar6 != '\0')) {
          param_9 = '\x01';
        }
      }
      else {
        param_9 = '\x01';
      }
    }
  }
  local_12a = FUN_004687b0(param_1);
  if ((((param_3 < 0) && (param_7 != '\0')) && ((-1 < (short)param_6 && ((short)param_6 < 0x40))))
     && ((fVar11 = ABS(*(float *)((short)param_6 * 0xc948 + 0x18 + DAT_005912a0) -
                       *(float *)(param_1 + 0x18)),
         (byte)(fVar11 < DAT_0057522c |
               (byte)((ushort)((ushort)(NAN(fVar11) || NAN(DAT_0057522c)) << 10) >> 8)) == 1 ||
         (fVar11 = ABS(*(float *)((short)param_6 * 0xc948 + 0x1c + DAT_005912a0) -
                       *(float *)(param_1 + 0x1c)),
         (byte)(fVar11 < DAT_0057522c |
               (byte)((ushort)((ushort)(NAN(fVar11) || NAN(DAT_0057522c)) << 10) >> 8)) == 1)))) {
    param_3 = 0;
  }
  if (((param_3 != 0) && (*(float *)(param_1 + 0x50) <= _DAT_005751fc)) && (param_2 != 0)) {
    sVar8 = FUN_0043b670(param_2,param_1 + 0x18);
    iVar13 = *(short *)(param_1 + 0x76) * 0xabc;
    sVar9 = *(short *)(iVar13 + 0x9ee + DAT_005912a4);
    if ((0 < sVar9) && ((*(ushort *)(iVar13 + 0x9e8 + DAT_005912a4) & 0x400) == 0)) {
      local_1c = (float)(int)param_3;
      FUN_0043b4e0((int)sVar8,(float)(int)local_1c / (float)(int)sVar9,param_1 + 0x20,
                   *(undefined4 *)(iVar13 + 0x40 + DAT_005912a4));
      if ((*(short *)(param_1 + 0x86) == 0) && ((DAT_007cab1b != '\0' && (DAT_0073548c == '\0')))) {
        fVar15 = (float10)GetMaxSpeed(param_1);
        local_18 = (double)CONCAT44(local_18._4_4_,(float)(fVar15 * (float10)_DAT_00575218));
        FUN_0043b6a0(param_1 + 0x20,(float)(fVar15 * (float10)_DAT_00575218));
      }
      else {
        fVar15 = (float10)GetMaxSpeed(param_1);
        FUN_0043b6a0(param_1 + 0x20,(float)fVar15);
      }
    }
  }
  local_11d = FUN_004688e0(param_1);
  if (param_11 == '\0') {
    if (0 < param_5) {
      local_1c = (float)(int)param_5;
      *(float *)(param_1 + 0x54) = *(float *)(param_1 + 0x54) - (float)(int)local_1c;
    }
    if (*(float *)(param_1 + 0x54) <= _DAT_005751fc) {
      if (0 < param_4) {
        if (((param_9 == '\0') || (*(float *)(param_1 + 0x58) <= _DAT_005751fc)) ||
           (local_1c = (float)(int)param_4,
           _DAT_005751fc < *(float *)(param_1 + 0x58) - (float)(int)local_1c)) {
          local_1c = (float)(int)param_4;
          *(float *)(param_1 + 0x58) = *(float *)(param_1 + 0x58) - (float)(int)local_1c;
        }
        else {
          *(undefined4 *)(param_1 + 0x58) = 0x3f800000;
        }
      }
      fVar15 = (float10)FUN_00463550(param_1);
      fVar15 = -fVar15 * (float10)_DAT_00575208;
      local_18 = (double)fVar15;
      if ((byte)(*(float *)(param_1 + 0x54) < (float)fVar15 |
                (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x54)) || NAN((float)fVar15)) <<
                               10) >> 8)) == 1) {
        local_18._4_4_ = (undefined4)((ulonglong)local_18 >> 0x20);
        local_18 = (double)CONCAT44(local_18._4_4_,(float)fVar15);
        *(float *)(param_1 + 0x54) = (float)fVar15;
      }
    }
  }
  else if (0 < param_4) {
    if (((param_9 == '\0') || (*(float *)(param_1 + 0x58) <= _DAT_005751fc)) ||
       (local_1c = (float)(int)param_4,
       _DAT_005751fc < *(float *)(param_1 + 0x58) - (float)(int)local_1c)) {
      local_1c = (float)(int)param_4;
      *(float *)(param_1 + 0x58) = *(float *)(param_1 + 0x58) - (float)(int)local_1c;
    }
    else {
      *(undefined4 *)(param_1 + 0x58) = 0x3f800000;
    }
  }
  if (((param_10 != '\0') && (cVar6 = FUN_004687b0(param_1), cVar6 != '\0')) && (local_12a == '\0'))
  {
    if ((*(ushort *)(DAT_005912a4 + 0x9e8 + *(short *)(param_1 + 0x76) * 0xabc) & 0x10) == 0) {
      fVar15 = (float10)FUN_004637a0(param_1);
      fVar11 = (float)(fVar15 * (float10)_DAT_00575238 + (float10)_DAT_00575230);
      local_18 = (double)CONCAT44(local_18._4_4_,fVar11);
      *(float *)(param_1 + 0x58) = fVar11;
    }
    else {
      fVar15 = (float10)FUN_004637a0(param_1);
      fVar11 = (float)(fVar15 * (float10)_DAT_00575208 + (float10)_DAT_00575230);
      local_18 = (double)CONCAT44(local_18._4_4_,fVar11);
      *(float *)(param_1 + 0x58) = fVar11;
    }
  }
  bVar5 = false;
  if (param_6 == 0) {
    bVar5 = true;
  }
  else if (((0 < (short)param_6) && ((short)param_6 < 0x40)) &&
          (*(short *)(DAT_005912a0 + 0x9a + (short)param_6 * 0xc948) == 0)) {
    bVar5 = true;
  }
  if (((bVar5) && (*(short *)(param_1 + 0x8c) == -1)) && (*(short *)(param_1 + 0xc8d0) < 0x3ff)) {
    cVar6 = FUN_004687b0(param_1);
    if ((cVar6 != '\0') && (local_12a == '\0')) {
      FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),(int)*(short *)(param_1 + 0x98),1,
                   (int)*(short *)(param_1 + 0xc8d2));
    }
    if (((*(float *)(param_1 + 0x58) <= _DAT_005751fc) && (local_11d == '\0')) &&
       (cVar6 = FUN_0046f100(param_1), cVar6 == '\0')) {
      FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),(int)*(short *)(param_1 + 0x98),3,
                   (int)*(short *)(param_1 + 0xc8d2));
      FUN_0046f1e0((int)*(short *)(DAT_005912a4 + 0xc + *(short *)(param_1 + 0x76) * 0xabc));
    }
  }
  cVar6 = FUN_004687b0(param_1);
  if (cVar6 != '\0') {
    sVar9 = *(short *)(param_1 + 0xc8d2);
    if (((-1 < sVar9) && (sVar9 < 0x10)) &&
       ((*(short *)(param_1 + 0x8c) == -1 && (local_12a == '\0')))) {
      iVar13 = sVar9 * 0x14;
      if (*(char *)(DAT_005914b8 + iVar13) != '\0') {
        if (((*(char *)(iVar13 + 3 + DAT_005914b8) == '\0') &&
            (iVar13 = sVar9 * 0x8e6, *(short *)(iVar13 + 0x2a + DAT_005914b4) == 0)) &&
           ((*(short *)(iVar13 + 10 + DAT_005914b4) == 3 &&
            ((*(ushort *)(iVar13 + 0x55 + DAT_005914b4) & 0x400) == 0)))) {
          FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_004b8ca0(local_11c,0x7d2,0x11c);
          FUN_0047e2d0(local_11c,0xf0,0,0xc,&DAT_00733b44,0,0);
          FUN_00440bf0((int)*(short *)(param_1 + 0xc8d2));
        }
        psVar1 = (short *)(DAT_005914b4 + 0x2a + *(short *)(param_1 + 0xc8d2) * 0x8e6);
        *psVar1 = *psVar1 + 1;
      }
    }
    if ((*(short *)(param_1 + 0x9a) == 0) && (*(short *)(param_1 + 0xc8d2) == -1)) {
      if (*(short *)(param_1 + 0x88) == 5) {
        *(undefined2 *)(param_1 + 0xc8de) = 0;
      }
      else if (*(char *)(param_1 + 0xbb) == '\0') {
        *(undefined2 *)(param_1 + 0xc8de) = 2;
      }
      else {
        *(undefined2 *)(param_1 + 0xc8de) = 1;
      }
      *(undefined2 *)(param_1 + 0x9a) = 0xffff;
      if ((*(short *)(param_1 + 0x88) == 6) &&
         (*(short *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc) < 3)) {
        FUN_00469810((int)*(short *)(param_1 + 0x86));
        DAT_00596d22 = 1;
        FUN_004612c0();
      }
      *(undefined2 *)(param_1 + 0x88) =
           *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc);
    }
    if ((*(short *)(param_1 + 0x86) == 0) && (local_12a == '\0')) {
      FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_004b8ca0(local_11c,0x7d2,0x11f);
      FUN_0047e2d0(local_11c,0xf0,0,0xc,&DAT_00733b44,0,0);
      _DAT_0073549c = 0x43960000;
      local_128 = *(float *)(param_1 + 0x58);
      local_124 = local_128 - (float)(int)ROUND(local_128);
      if ((int)local_128 < 0) {
        uVar10 = (uint)(0 < (int)local_124);
      }
      else {
        uVar10 = -(uint)(0x80000000 < (uint)local_124);
      }
      local_1c = (float)((int)ROUND(local_128) + uVar10);
      sVar9 = 0;
      iVar13 = 0;
      iVar14 = 0;
      *(float *)(param_1 + 0x58) = (float)(int)local_1c;
      do {
        if (((*(char *)(DAT_005914b8 + iVar13) != '\0') &&
            (*(char *)(DAT_005914b8 + 3 + iVar13) == '\0')) &&
           ((*(ushort *)(DAT_005914b4 + 0x57 + iVar14) & 4) != 0)) {
          FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_00440bf0((int)sVar9);
          FUN_004b8ca0(local_11c,0x7d2,0x11c);
          FUN_0047e2d0(local_11c,0xf0,0,0xc,&DAT_00733b44,0,0);
          break;
        }
        sVar9 = sVar9 + 1;
        iVar13 = iVar13 + 0x14;
        iVar14 = iVar14 + 0x8e6;
      } while (sVar9 < 0x10);
    }
  }
  if ((*(short *)(param_1 + 0x86) == 0) &&
     (bVar7 = FUN_004688e0(param_1), (bVar7 & local_11d == '\0') != 0)) {
    FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
    if (((param_7 != '\0') && ((0 < (short)param_6 && ((short)param_6 < 0x40)))) &&
       (*(short *)(DAT_005912a0 + 0xc8d0 + (short)param_6 * 0xc948) == 0x3ff)) {
      sVar9 = FUN_004683b0(6);
      FUN_004b8ca0(local_11c,30000,sVar9 + 8);
      FUN_0047e2d0(local_11c,5000,0,0xc,&DAT_00733b44,0,0);
      DAT_007354aa = '\x01';
    }
    if (DAT_007354aa == '\0') {
      FUN_004b8ca0(local_11c,0x7d2,0x120);
      FUN_0047e2d0(local_11c,0xf0,0,0xc,&DAT_00733b44,0,0);
    }
    sVar9 = 0;
    iVar14 = 0;
    iVar13 = 0;
    do {
      if (((*(char *)(DAT_005914b8 + iVar13) != '\0') &&
          (*(char *)(DAT_005914b8 + 3 + iVar13) == '\0')) &&
         ((*(ushort *)(DAT_005914b4 + 0x57 + iVar14) & 4) != 0)) {
        FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_00440bf0((int)sVar9);
        FUN_004b8ca0(local_11c,0x7d2,0x11c);
        FUN_0047e2d0(local_11c,0xf0,0,0xc,&DAT_00733b44,0,0);
        break;
      }
      sVar9 = sVar9 + 1;
      iVar13 = iVar13 + 0x14;
      iVar14 = iVar14 + 0x8e6;
    } while (sVar9 < 0x10);
  }
  uVar10 = (uint)local_1c >> 8;
  local_1c = (float)((uint)local_1c & 0xffffff00);
  uVar2 = *(ushort *)(param_1 + 0x86);
  fVar11 = (float)(uint)uVar2;
  bVar5 = false;
  if (param_6 == uVar2) {
    if ((*(short *)(param_1 + 0x8c) != -1) ||
       (((-1 < (short)param_6 && ((short)param_6 < 0x40)) &&
        (*(short *)(DAT_005912a0 + 0x8c + (short)param_6 * 0xc948) != -1)))) {
      bVar5 = true;
      local_1c = (float)CONCAT31((int3)uVar10,1);
    }
  }
  else {
    bVar5 = true;
  }
  local_18._0_4_ = fVar11;
  if (((bVar5) && (param_7 != '\0')) &&
     ((0 < *(short *)(param_1 + 0x88) && (*(float *)(param_1 + 0x50) <= _DAT_005751fc)))) {
    bVar5 = false;
    if (local_1c._0_1_ == '\0') {
      if (((-1 < (short)param_6) && ((short)param_6 < 0x40)) &&
         (*(short *)(param_1 + 0x98) != *(short *)(DAT_005912a0 + 0x98 + (short)param_6 * 0xc948)))
      {
        bVar5 = true;
      }
      uVar3 = *(ushort *)(param_1 + 0x9a);
      if ((-1 < (short)uVar3) && ((short)uVar3 < 0x40)) {
        if ((param_6 != uVar3) || (param_6 == 0xffff)) {
          bVar5 = true;
        }
        if (((-1 < (short)param_6) && ((short)param_6 < 0x40)) &&
           ((uVar4 = *(ushort *)(DAT_005912a0 + 0x9a + (short)param_6 * 0xc948), uVar4 != 0xffff &&
            (uVar3 != uVar4)))) {
          bVar5 = true;
        }
      }
      uVar4 = *(ushort *)(param_1 + 0x98);
      local_1c = (float)(uint)uVar4;
      if (((short)uVar4 < 0) || (0xff < (short)uVar4)) {
        if (((-1 < (short)param_6) && ((short)param_6 < 0x40)) &&
           ((param_6 == 0 || (*(short *)(DAT_005912a0 + 0x9a + (short)param_6 * 0xc948) == 0)))) {
          bVar5 = true;
        }
      }
      else {
        sVar9 = *(short *)(DAT_005912b0 + 8 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc);
        if (((((-1 < sVar9) && (sVar9 < 0x100)) && (*(ushort *)(DAT_005912a0 + 0x70) != uVar2)) &&
            (*(short *)(DAT_005912d0 + 0x46 + (short)uVar4 * 0x88) * 2 <=
             (int)(short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)])) &&
           ((param_6 == 0 ||
            (((0 < (short)param_6 && ((short)param_6 < 0x40)) &&
             (*(short *)(DAT_005912a0 + 0x9a + (short)param_6 * 0xc948) == 0)))))) {
          bVar5 = false;
        }
        if (((-1 < (short)param_6) && ((short)param_6 < 0x40)) &&
           (uVar4 == *(ushort *)(DAT_005912a0 + 0x98 + (short)param_6 * 0xc948))) {
          bVar5 = false;
        }
      }
      if (((((-1 < (short)uVar3) && ((short)uVar3 < 0x40)) && (-1 < (short)param_6)) &&
          (((short)param_6 < 0x40 &&
           (uVar3 == *(ushort *)((short)param_6 * 0xc948 + 0x9a + DAT_005912a0))))) &&
         (*(short *)((short)param_6 * 0xc948 + 0x8c + DAT_005912a0) != -1)) {
        bVar5 = false;
      }
      if (((bVar5) && (param_5 < 1)) &&
         ((param_4 < 1 && ((-32000 < param_5 && (-32000 < param_4)))))) {
        bVar5 = false;
      }
      if ((param_8 == '\0') && (bVar5)) {
        if (param_6 == 0) {
          uVar3 = *(ushort *)(DAT_005912a0 + 0x70);
          if ((-1 < (short)uVar3) && ((short)uVar3 < 0x40)) {
            if (uVar2 == uVar3) {
              bVar5 = true;
            }
            else {
              cVar6 = FUN_004101d0(param_1,(short)uVar3 * 0xc948 + DAT_005912a0);
              if (cVar6 != '\0') {
                bVar5 = false;
              }
            }
          }
        }
        else if (((0 < (short)param_6) && ((short)param_6 < 0x40)) &&
                (uVar2 != *(ushort *)(DAT_005912a0 + 0x70 + (short)param_6 * 0xc948))) {
          bVar5 = false;
        }
        if (((bVar5) && (sVar9 = *(short *)(param_1 + 0x98), -1 < sVar9)) &&
           ((sVar9 < 0x100 &&
            (((param_6 == 0 && (*(short *)(DAT_005912d0 + 0x50 + sVar9 * 0x88) < 1)) &&
             (sVar9 = FUN_004683b0(4), sVar9 != 0)))))) {
          bVar5 = false;
        }
        if ((param_6 == 0) &&
           ((byte)(*(float *)(param_1 + 0xc910) < DAT_0057522c |
                  (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0xc910)) || NAN(DAT_0057522c))
                                 << 10) >> 8)) == 1)) {
          bVar5 = false;
        }
      }
      if ((param_6 == 0) && (param_8 == '\0')) {
        local_1c = (float)(int)param_12;
        local_18._0_4_ = (float)(int)local_1c * (float)_DAT_00575240 + *(float *)(param_1 + 0xc910);
        *(float *)(param_1 + 0xc910) = (float)local_18;
      }
      if ((-1 < (short)param_6) && ((short)param_6 < 0x40)) {
        sVar9 = *(short *)((short)param_6 * 0xc948 + 0x9a + DAT_005912a0);
        if ((sVar9 == 0) &&
           ((((*(short *)((short)param_6 * 0xc948 + 0x88 + DAT_005912a0) == 5 &&
              (*(short *)(param_1 + 0x70) == 0)) &&
             (ABS(*(float *)(param_1 + 0x18) - *(float *)(DAT_005912a0 + 0x18)) <= _DAT_00575248))
            && (ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912a0 + 0x1c)) <= _DAT_00575248))
           )) {
          bVar5 = false;
        }
        if ((*(short *)(param_1 + 0x9a) == sVar9) && (*(short *)(param_1 + 0x9a) != -1)) {
          bVar5 = false;
        }
      }
      if (_DAT_005751fc < *(float *)(param_1 + 0x50)) {
        bVar5 = false;
      }
      if (((param_8 == '\0') && (bVar5)) && ((-1 < (short)param_6 && ((short)param_6 < 0x40)))) {
        iVar13 = (short)param_6 * 0xc948;
        sVar9 = *(short *)(iVar13 + 0x98 + DAT_005912a0);
        if ((((-1 < sVar9) && (sVar9 < 0x100)) &&
            (cVar6 = FUN_0046b8d0(DAT_005912a0 + iVar13), cVar6 != '\0')) &&
           (cVar6 = FUN_0046e860((int)*(short *)(iVar13 + 0x98 + DAT_005912a0),0), cVar6 != '\0')) {
          bVar5 = false;
        }
      }
      sVar8 = -1;
      sVar9 = *(short *)(param_1 + 0x9a);
      sVar12 = -1;
      if (((-1 < sVar9) && (sVar9 < 0x40)) &&
         ((sVar9 = *(short *)(DAT_005912a0 + 0x9a + sVar9 * 0xc948), -1 < sVar9 && (sVar9 < 0x40))))
      {
        sVar12 = sVar9;
      }
      if (((0 < (short)param_6) && ((short)param_6 < 0x40)) &&
         ((sVar9 = *(short *)(DAT_005912a0 + 0x9a + (short)param_6 * 0xc948), 0 < sVar9 &&
          (sVar9 < 0x40)))) {
        sVar8 = *(short *)(DAT_005912a0 + 0x9a + sVar9 * 0xc948);
      }
      if ((((sVar12 == sVar8) && (-1 < sVar12)) && (sVar12 < 0x40)) &&
         ((-1 < sVar8 && (sVar8 < 0x40)))) {
        bVar5 = false;
      }
    }
    else if (((short)param_6 < 0) || (0x3f < (short)param_6)) {
      bVar5 = true;
    }
    else if ((*(short *)(param_1 + 0x8c) == -1) ||
            (*(short *)(DAT_005912a0 + 0x8c + (short)param_6 * 0xc948) == -1)) {
      bVar5 = true;
    }
    else {
      bVar5 = false;
    }
    if (_DAT_005751fc < *(float *)(param_1 + 0x50)) {
      bVar5 = false;
    }
    else {
      sVar9 = *(short *)(param_1 + 0x9a);
      if (((0 < sVar9) && (sVar9 < 0x40)) &&
         (_DAT_005751fc < *(float *)(DAT_005912a0 + 0x50 + sVar9 * 0xc948))) {
        bVar5 = false;
      }
    }
    if (((bVar5) && (0 < *(short *)(param_1 + 0x86))) &&
       ((0 < (short)param_6 &&
        (((short)param_6 < 0x40 && (cVar6 = FUN_00412530(param_1), cVar6 != '\0')))))) {
      bVar5 = false;
    }
    if ((((((bVar5) && (-1 < (short)param_6)) && ((short)param_6 < 0x40)) &&
         ((*(short *)(DAT_005912a4 + 0xe +
                     *(short *)(DAT_005912a0 + 0x76 + (short)param_6 * 0xc948) * 0xabc) == 0 &&
          (*(short *)(DAT_005912a4 + 0xe + *(short *)(param_1 + 0x76) * 0xabc) != 0)))) &&
        (*(short *)(param_1 + 0x70) != -1)) && (cVar6 = FUN_00410f00(param_1), cVar6 != '\0')) {
      bVar5 = false;
    }
    if (bVar5) {
      *(undefined4 *)(param_1 + 0xc910) = 0;
      if ((((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc) & 0x4000) != 0)
          && (-1 < (short)param_6)) &&
         (((short)param_6 < 0x40 &&
          ((cVar6 = FUN_00467e80(param_1), cVar6 != '\0' &&
           (cVar6 = FUN_004102b0(param_1,(short)param_6 * 0xc948 + DAT_005912a0), cVar6 == '\0')))))
         ) {
        FUN_00413810(param_1);
        FUN_004680d0(param_1);
      }
      local_11d = '\0';
      if (*(short *)(param_1 + 0x8c) == -1) {
        local_11d = '\x01';
        if ((((*(short *)(param_1 + 0x70) != -1) && (-1 < (short)param_6)) &&
            ((short)param_6 < 0x40)) && (cVar6 = FUN_00410f00(param_1), cVar6 != '\0')) {
          local_128 = *(float *)(param_1 + 0x44);
          local_1c = (float)(int)ROUND(local_128);
          local_124 = local_128 - (float)(int)local_1c;
          if ((int)local_128 < 0) {
            uVar2 = (ushort)(0 < (int)local_124);
          }
          else {
            uVar2 = -(ushort)(0x80000000 < (uint)local_124);
          }
          sVar9 = FUN_0046b210((int)(short)(SUB42(local_1c,0) + uVar2),
                               (int)*(short *)(param_1 + 0x68));
          if (sVar9 < 0x2d) {
            fVar15 = (float10)FUN_0043b710(param_1 + 0x18,
                                           *(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0 + 0x18
                                          );
            local_1c = (float)(fVar15 / (float10)_DAT_00575220);
            fVar15 = (float10)FUN_0043b710(param_1 + 0x18,
                                           (short)param_6 * 0xc948 + DAT_005912a0 + 0x18);
            if ((float10)local_1c < fVar15) {
              local_11d = '\0';
            }
          }
        }
        if ((local_11d != '\0') && (*(short *)(param_1 + 0x86) != 0)) {
          if (0 < param_4) {
            *(short *)(param_1 + 0x96) = *(short *)(param_1 + 0x96) + param_4;
          }
          if (0 < param_5) {
            *(short *)(param_1 + 0x96) = *(short *)(param_1 + 0x96) + param_5;
          }
          if ((-1 < (short)param_6) && ((short)param_6 < 0x40)) {
            *(ushort *)(param_1 + 0x70) = param_6;
          }
          sVar9 = *(short *)(param_1 + 0x9a);
          if (((0 < sVar9) && (sVar9 < 0x40)) &&
             (*(short *)(sVar9 * 0xc948 + 0x8c + DAT_005912a0) == -1)) {
            if (0 < param_4) {
              psVar1 = (short *)(sVar9 * 0xc948 + 0x96 + DAT_005912a0);
              *psVar1 = *psVar1 + param_4;
            }
            if (0 < param_5) {
              psVar1 = (short *)(DAT_005912a0 + 0x96 + *(short *)(param_1 + 0x9a) * 0xc948);
              *psVar1 = *psVar1 + param_5;
            }
            if ((-1 < (short)param_6) && ((short)param_6 < 0x40)) {
              *(ushort *)(DAT_005912a0 + 0x70 + *(short *)(param_1 + 0x9a) * 0xc948) = param_6;
            }
          }
        }
      }
      else if ((-1 < (short)param_6) && ((short)param_6 < 0x40)) {
        local_134 = (float)(int)*(short *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x8c) * 0x498);
        local_1c = (float)(int)*(short *)(DAT_005912a8 + 6 + *(short *)(param_1 + 0x8c) * 0x498);
        local_130 = (float)(int)local_1c;
        fVar15 = (float10)FUN_0043b710(param_1 + 0x18,&local_134);
        local_1c = (float)(fVar15 / (float10)_DAT_005751f8);
        fVar15 = (float10)FUN_0043b710(param_1 + 0x18,(short)param_6 * 0xc948 + DAT_005912a0 + 0x18)
        ;
        if ((byte)(fVar15 < (float10)local_1c |
                  (byte)((ushort)((ushort)(NAN(fVar15) || NAN((float10)local_1c)) << 10) >> 8)) == 1
           ) {
          if (*(short *)(param_1 + 0x86) != 0) {
            if (0 < param_4) {
              *(short *)(param_1 + 0x96) = *(short *)(param_1 + 0x96) + param_4 * 0x1e;
            }
            if (0 < param_5) {
              *(short *)(param_1 + 0x96) = *(short *)(param_1 + 0x96) + param_5 * 0x1e;
            }
            *(ushort *)(param_1 + 0x70) = param_6;
          }
          local_11d = '\x01';
        }
      }
      if (local_11d != '\0') {
        if (param_6 == 0) {
          FUN_00410700(param_1);
        }
        if (_DAT_00575224 < *(float *)(param_1 + 0x4c)) {
          *(undefined4 *)(param_1 + 0x4c) = 0x41a00000;
        }
        if ((param_6 == 0) && (*(short *)(param_1 + 0x8c) == -1)) {
          if ((*(short *)(param_1 + 0xc8d0) != -1) &&
             (iVar13 = *(short *)(param_1 + 0xc8d0) * 0x794,
             (*(ushort *)(iVar13 + 0x14 + DAT_005912d4) & 1) != 0)) {
            *(undefined1 *)(iVar13 + 0x621 + DAT_005912d4) = 1;
          }
          if (*(short *)(param_1 + 0x86) != 0) {
            FUN_004115c0(param_1);
            *(undefined2 *)(param_1 + 0x70) = 0;
          }
        }
      }
      if ((param_8 != '\0') && (param_6 == 0)) {
        FUN_004102e0(param_1,DAT_005912a0);
      }
    }
  }
  if (param_11 == '\0') {
    *(undefined4 *)(param_1 + 0xc8f0) = 0x42000000;
  }
  if (*(short *)(param_1 + 0x86) == 0) {
    DAT_00596d21 = 1;
  }
  if (((param_7 != '\0') && (*(short *)(param_1 + 0xc920) == 1)) &&
     (((byte)((byte)((ushort)((ushort)(NAN(_DAT_00575228) || NAN(*(float *)(param_1 + 100))) << 10)
                    >> 8) |
             (byte)((ushort)((ushort)(_DAT_00575228 == *(float *)(param_1 + 100)) << 0xe) >> 8)) ==
       0x40 || (0 < *(short *)(param_1 + 0xc8d8))))) {
    FUN_00468190(param_1);
  }
  return;
}

