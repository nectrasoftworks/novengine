/* AI movement executor? auto-export 00405590 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00405590(int param_1)

{
  float fVar1;
  short sVar2;
  short sVar3;
  float fVar4;
  ushort uVar5;
  ushort uVar6;
  char cVar7;
  short sVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  int iVar12;
  float10 fVar13;
  undefined1 local_230 [256];
  double local_130;
  undefined1 local_128 [256];
  float local_28;
  float local_24;
  int local_20;
  float local_1c;
  float local_18;
  float local_14;
  
  if (*(short *)(param_1 + 0xc8c8) == 0x16) {
    if (*(float *)(param_1 + 0x4c) <= _DAT_00575000) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
    }
    else {
      *(undefined1 *)(param_1 + 0xba) = 0;
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      *(undefined2 *)(param_1 + 0xc8ca) = 1;
    }
  }
  if (((_DAT_00575000 < *(float *)(param_1 + 0x4c)) && (*(short *)(param_1 + 0xc8c8) != 10)) &&
     (*(short *)(param_1 + 0xc8c8) != 0xe)) {
    return;
  }
  if ((*(short *)(param_1 + 0x70) != -1) &&
     (*(char *)(DAT_005912a0 + 0xb8 + *(short *)(param_1 + 0x70) * 0xc948) == '\0')) {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
  }
  sVar8 = *(short *)(param_1 + 0xc8c8);
  if (((sVar8 != 0xb) && (sVar8 != 2)) && (sVar8 != 3)) {
    *(undefined4 *)(param_1 + 0x50) = 0;
  }
  if (_DAT_00575000 < *(float *)(param_1 + 0x50)) {
    if (*(short *)(param_1 + 0x9a) == 0) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0xb;
    }
    else if (*(short *)(param_1 + 0x70) == -1) {
      *(undefined2 *)(param_1 + 0xc8c8) = 2;
    }
    else {
      *(undefined2 *)(param_1 + 0xc8c8) = 3;
    }
  }
  if (((*(short *)(param_1 + 0x88) == 5) && (*(short *)(param_1 + 0xc8c8) == 0xb)) &&
     (cVar7 = FUN_00415b80(param_1), cVar7 == '\0')) {
    *(undefined2 *)(param_1 + 0xc8c8) = 5;
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    *(undefined2 *)(param_1 + 0x6c) = *(undefined2 *)(param_1 + 0x9a);
  }
  if (((*(short *)(param_1 + 0xc8d2) != -1) && (sVar8 = *(short *)(param_1 + 0xc8c8), sVar8 != 0xb))
     && ((sVar8 != 8 &&
         ((sVar8 != 0x15 &&
          (*(short *)(DAT_005914b4 + 0xc + *(short *)(param_1 + 0xc8d2) * 0x8e6) == 0)))))) {
    cVar7 = FUN_004687b0(DAT_005912a0);
    if ((cVar7 == '\0') || (cVar7 = FUN_00415c10(param_1), cVar7 != '\0')) {
      cVar7 = FUN_00464a90(DAT_005912a0,param_1);
      if (cVar7 != '\0') {
        FUN_00410700(param_1);
      }
    }
    else {
      FUN_00410670(param_1);
    }
  }
  if ((*(short *)(param_1 + 0x70) != -1) &&
     ((*(short *)(param_1 + 0xc8c8) == 4 || (*(short *)(param_1 + 0xc8c8) == 0xd)))) {
    cVar7 = FUN_00464a90(*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0,param_1);
    if (cVar7 == '\0') {
      if (2 < *(short *)(param_1 + 0x88)) {
        *(undefined2 *)(param_1 + 0xc8ca) = 1;
        *(undefined4 *)(param_1 + 0x50) = 0;
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
        if ((byte)(*(float *)(param_1 + 0xc90c) < _DAT_00575000 |
                  (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0xc90c)) || NAN(_DAT_00575000))
                                 << 10) >> 8)) == 1) {
          sVar8 = FUN_004683b0(100);
          *(float *)(param_1 + 0xc90c) = (float)(sVar8 + 100);
        }
        else {
          *(float *)(param_1 + 0xc90c) = *(float *)(param_1 + 0xc90c) - (float)_DAT_00735448;
          if (*(float *)(param_1 + 0xc90c) <= _DAT_00575000) {
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined4 *)(param_1 + 0xc90c) = 0xbf800000;
          }
        }
        return;
      }
      cVar7 = FUN_00415b80(param_1);
      if (cVar7 == '\0') {
        *(undefined2 *)(param_1 + 0xc8c8) = 6;
      }
      else {
        FUN_00410670(param_1);
      }
    }
    else {
      *(undefined4 *)(param_1 + 0xc90c) = 0xbf800000;
    }
  }
  if ((*(short *)(param_1 + 0xc8c8) == 1) && (*(short *)(param_1 + 0x6c) != -1)) {
    if ((*(ushort *)(DAT_005912a8 + 0x34 + *(short *)(param_1 + 0x6c) * 0x498) & 0x3000) == 0) {
      *(undefined4 *)(param_1 + 0x50) = 0;
      fVar1 = (float)(int)*(short *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x6c) * 0x498) -
              *(float *)(param_1 + 0x18);
      fVar4 = fVar1 - (float)(int)ROUND(fVar1);
      if ((int)fVar1 < 0) {
        uVar9 = (ushort)(0 < (int)fVar4);
      }
      else {
        uVar9 = -(ushort)(0x80000000 < (uint)fVar4);
      }
      local_28 = (float)(int)(short)((short)(int)ROUND(fVar1) + uVar9);
      local_18 = (float)(int)*(short *)(DAT_005912a8 + 6 + *(short *)(param_1 + 0x6c) * 0x498) -
                 *(float *)(param_1 + 0x1c);
      local_14 = local_18 - (float)(int)ROUND(local_18);
      if ((int)local_18 < 0) {
        uVar9 = (ushort)(0 < (int)local_14);
      }
      else {
        uVar9 = -(ushort)(0x80000000 < (uint)local_14);
      }
      local_20 = (int)(short)((short)(int)ROUND(local_18) + uVar9);
      local_24 = (float)local_20;
      fVar13 = (float10)FUN_00463e70(param_1);
      if ((byte)(fVar13 < (float10)_DAT_00575068 |
                (byte)((ushort)((ushort)(NAN(fVar13) || NAN((float10)_DAT_00575068)) << 10) >> 8))
          == 1) {
        fVar13 = (float10)FUN_00463e70(param_1);
        local_130 = (double)fVar13;
      }
      else {
        local_130 = 8.0;
      }
      fVar13 = ((float10)_DAT_00575070 - (float10)local_130) * (float10)_DAT_00575068 +
               (float10)_DAT_00575078;
      local_18 = (float)fVar13;
      local_14 = (float)(fVar13 - (float10)(int)ROUND(fVar13));
      if ((int)local_18 < 0) {
        uVar9 = (ushort)(0 < (int)local_14);
      }
      else {
        uVar9 = -(ushort)(0x80000000 < (uint)local_14);
      }
      sVar8 = (short)(int)ROUND(fVar13) + uVar9;
      if (((byte)((float)(int)sVar8 < ABS(local_28) |
                 (byte)((ushort)((ushort)(NAN((float)(int)sVar8) || NAN(ABS(local_28))) << 10) >> 8)
                 ) == 1) ||
         (local_20 = (int)sVar8,
         (byte)((float)local_20 < ABS(local_24) |
               (byte)((ushort)((ushort)(NAN((float)local_20) || NAN(ABS(local_24))) << 10) >> 8)) ==
         1)) {
        local_20 = (int)sVar8;
        *(undefined2 *)(param_1 + 0xc8ca) = 2;
      }
      else {
        if (((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)(param_1 + 0x76) * 0xabc) & 2) != 0) &&
           (0 < *(short *)(param_1 + 0xc8fc))) {
          *(undefined2 *)(param_1 + 0xc8fa) = 0xffff;
        }
        if (((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x20))) ||
           ((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x24)))) {
          *(undefined2 *)(param_1 + 0xc8ca) = 1;
          *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_00575088;
          *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) * (float)_DAT_00575088;
          local_1c = *(float *)(param_1 + 0x48) * (float)_DAT_00575088;
          *(float *)(param_1 + 0x48) = local_1c;
        }
        else {
          *(undefined4 *)(param_1 + 0x24) = 0;
          *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x24);
          *(undefined4 *)(param_1 + 0x48) = 0;
          *(undefined2 *)(param_1 + 0x92) = *(undefined2 *)(param_1 + 0x6c);
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          if ((*(ushort *)(DAT_005912a4 + 0x9ec + *(short *)(param_1 + 0x76) * 0xabc) & 2) == 0) {
            sVar8 = FUN_004683b0(200);
            local_20 = sVar8 + 300;
          }
          else {
            sVar8 = FUN_004683b0(0x4b);
            local_20 = sVar8 + 100;
          }
          *(float *)(param_1 + 0x4c) = (float)local_20;
        }
      }
    }
    else {
      *(undefined2 *)(param_1 + 0xc8c8) = 0x14;
    }
  }
  if (((*(short *)(param_1 + 0xc8c8) == 0x14) && (-1 < *(short *)(param_1 + 0x6c))) &&
     (*(short *)(param_1 + 0x6c) < 0x800)) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    fVar1 = (float)(int)*(short *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x6c) * 0x498) -
            *(float *)(param_1 + 0x18);
    fVar4 = fVar1 - (float)(int)ROUND(fVar1);
    if ((int)fVar1 < 0) {
      uVar9 = (ushort)(0 < (int)fVar4);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)fVar4);
    }
    local_28 = (float)(int)(short)((short)(int)ROUND(fVar1) + uVar9);
    local_18 = (float)(int)*(short *)(DAT_005912a8 + 6 + *(short *)(param_1 + 0x6c) * 0x498) -
               *(float *)(param_1 + 0x1c);
    local_14 = local_18 - (float)(int)ROUND(local_18);
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    local_20 = (int)(short)((short)(int)ROUND(local_18) + uVar9);
    local_24 = (float)local_20;
    sVar8 = FUN_00462410((int)*(short *)(param_1 + 0x6c));
    sVar8 = (short)((int)((int)sVar8 + ((int)sVar8 >> 0x1f & 3U)) >> 2);
    if (((byte)((float)(int)sVar8 < ABS(local_28) |
               (byte)((ushort)((ushort)(NAN((float)(int)sVar8) || NAN(ABS(local_28))) << 10) >> 8))
         == 1) ||
       (local_20 = (int)sVar8,
       (byte)((float)local_20 < ABS(local_24) |
             (byte)((ushort)((ushort)(NAN((float)local_20) || NAN(ABS(local_24))) << 10) >> 8)) == 1
       )) {
      local_20 = (int)sVar8;
      *(undefined2 *)(param_1 + 0xc8ca) = 2;
      *(undefined4 *)(param_1 + 0x4c) = 0xbf800000;
    }
    else {
      *(undefined4 *)(param_1 + 0x20) = 0;
      *(undefined4 *)(param_1 + 0x24) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0x17;
      fVar1 = *(float *)(param_1 + 0x4c);
      if (((byte)(fVar1 < _DAT_00575000 |
                 (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575000)) << 10) >> 8)) == 1) ||
         (_DAT_00575090 < fVar1)) {
        *(undefined4 *)(param_1 + 0x4c) = 0x41800000;
      }
      sVar8 = 1;
      iVar12 = 0xc948;
      do {
        if (((sVar8 != *(short *)(param_1 + 0x86)) &&
            (*(char *)(DAT_005912a0 + 0xb8 + iVar12) != '\0')) &&
           (*(short *)(param_1 + 0x86) == *(short *)(DAT_005912a0 + 0x9a + iVar12))) {
          *(undefined2 *)(DAT_005912a0 + 0x9a + iVar12) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x88 + iVar12) = *(undefined2 *)(param_1 + 0x88);
          if (3 < *(short *)(DAT_005912a0 + 0x88 + iVar12)) {
            *(undefined2 *)(DAT_005912a0 + 0x88 + iVar12) = 3;
          }
          *(undefined2 *)(DAT_005912a0 + 0x8c + iVar12) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x96 + iVar12) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x70 + iVar12) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x6c + iVar12) = *(undefined2 *)(param_1 + 0x6c);
          *(undefined2 *)(DAT_005912a0 + 0xc8c8 + iVar12) = 0x14;
          *(undefined2 *)(DAT_005912a0 + 0xc8ca + iVar12) = 0;
        }
        sVar8 = sVar8 + 1;
        iVar12 = iVar12 + 0xc948;
      } while (sVar8 < 0x40);
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0x15) {
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    if (*(float *)(param_1 + 0x4c) <= _DAT_00575000) {
      *(undefined4 *)(param_1 + 0x4c) = 0xbf800000;
      *(undefined2 *)(param_1 + 0xc8c8) = 8;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 2) {
    local_24 = 0.0;
    local_28 = 0.0;
    fVar13 = (float10)FUN_0043b710(&local_28,param_1 + 0x18);
    if (ABS(fVar13) <= (float10)_DAT_00575098) {
      *(undefined2 *)(param_1 + 0xc8ca) = 3;
    }
    else {
      cVar7 = FUN_0046d080(param_1);
      if ((cVar7 != '\0') ||
         ((ABS(*(float *)(param_1 + 0x20)) < (float)_DAT_00575080 &&
          (ABS(*(float *)(param_1 + 0x24)) < (float)_DAT_00575080)))) {
        *(undefined2 *)(param_1 + 0xc8ca) = 4;
      }
      else {
        *(undefined2 *)(param_1 + 0xc8ca) = 1;
      }
    }
  }
  iVar12 = DAT_005912a0;
  if (*(short *)(param_1 + 0xc8c8) == 0xb) {
    sVar8 = *(short *)(param_1 + 0x9a);
    if (sVar8 == -1) {
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      *(undefined2 *)(param_1 + 0xc8c8) = 2;
      *(undefined2 *)(param_1 + 0xc8ca) = 4;
    }
    else if (sVar8 == 0) {
      if (*(float *)(DAT_005912a0 + 0x50) <= _DAT_00575000) {
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
        *(undefined2 *)(param_1 + 0xc8ca) = 0;
      }
      else {
        *(undefined2 *)(param_1 + 0x6c) = *(undefined2 *)(DAT_005912a0 + 0x6c);
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0xc8ca) = 0xd;
      }
    }
    else {
      *(undefined2 *)(DAT_005912a0 + 0xc8c8 + sVar8 * 0xc948) = 2;
      if (*(short *)(iVar12 + 0xc8c8 + sVar8 * 0xc948) != 0) {
        iVar12 = *(short *)(param_1 + 0x9a) * 0xc948;
        sVar8 = *(short *)(iVar12 + 0xc8ca + DAT_005912a0);
        if ((sVar8 == 1) || (sVar8 == 4)) {
          *(undefined2 *)(param_1 + 0x6c) = *(undefined2 *)(iVar12 + 0x6c + DAT_005912a0);
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          *(undefined2 *)(param_1 + 0xc8ca) = 0xd;
          goto LAB_00406484;
        }
      }
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
    }
  }
LAB_00406484:
  if (*(short *)(param_1 + 0xc8c8) == 3) {
    if (_DAT_00575000 < *(float *)(param_1 + 0x50)) {
      local_24 = 0.0;
      local_28 = 0.0;
      fVar13 = (float10)FUN_0043b710(&local_28,param_1 + 0x18);
      if (ABS(fVar13) <= (float10)_DAT_00575098) {
        *(undefined4 *)(param_1 + 0x50) = 0;
        *(undefined2 *)(param_1 + 0xc8ca) = 3;
      }
      else {
        *(undefined2 *)(param_1 + 0xc8ca) = 4;
      }
    }
    else if (*(short *)(param_1 + 0x70) == -1) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
      *(undefined2 *)(param_1 + 0x96) = 0;
    }
    else {
      iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
      fVar1 = *(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0);
      fVar4 = fVar1 - (float)(int)ROUND(fVar1);
      if ((int)fVar1 < 0) {
        uVar9 = (ushort)(0 < (int)fVar4);
      }
      else {
        uVar9 = -(ushort)(0x80000000 < (uint)fVar4);
      }
      uVar9 = (short)(int)ROUND(fVar1) + uVar9;
      uVar6 = (short)uVar9 >> 0xf;
      local_18 = *(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0);
      local_20 = (int)ROUND(local_18);
      local_14 = local_18 - (float)local_20;
      if ((int)local_18 < 0) {
        uVar10 = (ushort)(0 < (int)local_14);
      }
      else {
        uVar10 = -(ushort)(0x80000000 < (uint)local_14);
      }
      uVar10 = (short)local_20 + uVar10;
      uVar5 = (short)uVar10 >> 0xf;
      if ((((short)((uVar9 ^ uVar6) - uVar6) < 0xfb) && ((short)((uVar10 ^ uVar5) - uVar5) < 0xfb))
         && (*(short *)(param_1 + 0xc8ca) != 4)) {
        if (*(float *)(param_1 + 0x50) <= _DAT_00575000) {
          *(undefined2 *)(param_1 + 0xc8ca) = 5;
          if ((((*(short *)(param_1 + 0x98) != -1) && (*(short *)(param_1 + 0x9a) != 0)) &&
              (cVar7 = FUN_0046bc90((int)*(short *)(param_1 + 0x98),
                                    (int)*(short *)(DAT_005912a0 + 0x98 +
                                                   *(short *)(param_1 + 0x70) * 0xc948)),
              cVar7 != '\0')) &&
             (*(short *)(DAT_005912a0 + 0x9a + *(short *)(param_1 + 0x70) * 0xc948) != 0)) {
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            return;
          }
        }
        FUN_00413610(param_1,0);
      }
      else {
        local_24 = 0.0;
        local_28 = 0.0;
        fVar13 = (float10)FUN_0043b710(&local_28,param_1 + 0x18);
        if ((ABS(fVar13) <= (float10)_DAT_00575098) ||
           (cVar7 = FUN_00415b80(param_1), cVar7 == '\0')) {
          *(undefined2 *)(param_1 + 0xc8ca) = 3;
        }
        else {
          cVar7 = FUN_0046d080(param_1);
          if ((cVar7 != '\0') ||
             ((ABS(*(float *)(param_1 + 0x20)) < (float)_DAT_00575080 &&
              (ABS(*(float *)(param_1 + 0x24)) < (float)_DAT_00575080)))) {
            *(undefined2 *)(param_1 + 0xc8ca) = 4;
          }
          else {
            *(undefined2 *)(param_1 + 0xc8ca) = 1;
          }
        }
      }
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 4) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    if ((*(short *)(param_1 + 0x70) == -1) || (_DAT_00575000 < *(float *)(param_1 + 0x4c))) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
    }
    else {
      if (((*(short *)(param_1 + 0x98) != -1) && (*(short *)(param_1 + 0x9a) != 0)) &&
         ((cVar7 = FUN_0046bc90((int)*(short *)(param_1 + 0x98),
                                (int)*(short *)(DAT_005912a0 + 0x98 +
                                               *(short *)(param_1 + 0x70) * 0xc948)), cVar7 != '\0'
          && (*(short *)(DAT_005912a0 + 0x9a + *(short *)(param_1 + 0x70) * 0xc948) != 0)))) {
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
        *(undefined2 *)(param_1 + 0xc8ca) = 0;
        return;
      }
      sVar8 = *(short *)(param_1 + 0x9a);
      if (sVar8 != -1) {
        sVar3 = *(short *)(param_1 + 0x70);
        if (sVar3 == sVar8) {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          return;
        }
        sVar11 = *(short *)(DAT_005912a0 + 0x9a + sVar3 * 0xc948);
        if (sVar8 == sVar11) {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          return;
        }
        if ((sVar11 != -1) &&
           (sVar11 = *(short *)(DAT_005912a0 + 0x9a + sVar11 * 0xc948), sVar11 != -1)) {
          if (*(short *)(DAT_005912a0 + 0x9a + sVar3 * 0xc948) == sVar11) {
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            return;
          }
          sVar3 = *(short *)(DAT_005912a0 + 0x9a + sVar8 * 0xc948);
          if ((sVar3 != -1) && (*(short *)(DAT_005912a0 + 0x9a + sVar3 * 0xc948) == sVar11)) {
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            return;
          }
        }
      }
      if ((sVar8 == *(short *)(param_1 + 0x70)) && (*(short *)(param_1 + 0x8c) == -1)) {
        *(undefined2 *)(param_1 + 0x96) = 0;
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
      }
      iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
      if ((*(char *)(iVar12 + 0xb8 + DAT_005912a0) == '\0') ||
         (cVar7 = FUN_004688e0(DAT_005912a0 + iVar12), cVar7 != '\0')) {
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0x96) = 0;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
      }
      else {
        iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
        if ((_DAT_005750b0 <
             ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0))) ||
           (_DAT_005750b0 <
            ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
          if ((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc) & 2) == 0) {
            cVar7 = FUN_00410f20(param_1);
            if (cVar7 == '\0') {
              cVar7 = FUN_00411ae0(param_1);
              if ((cVar7 == '\0') && (*(short *)(param_1 + 0xc8ca) != 0x11)) {
                *(undefined2 *)(param_1 + 0xc8ca) = 7;
              }
            }
            else if (*(short *)(param_1 + 0x88) < 3) {
              *(undefined2 *)(param_1 + 0xc8c8) = 3;
              *(undefined2 *)(param_1 + 0xc8ca) = 5;
            }
            else {
              *(undefined2 *)(param_1 + 0xc8ca) = 0xe;
            }
          }
          else {
            sVar8 = FUN_0046cec0(param_1);
            local_18 = (float)(int)sVar8 * (float)_DAT_005750b8;
            local_20 = (int)ROUND(local_18);
            local_14 = local_18 - (float)local_20;
            if ((int)local_18 < 0) {
              uVar9 = (ushort)(0 < (int)local_14);
            }
            else {
              uVar9 = -(ushort)(0x80000000 < (uint)local_14);
            }
            sVar8 = (short)local_20 + uVar9;
            cVar7 = FUN_004687b0(*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0);
            if (cVar7 != '\0') {
              local_18 = (float)(int)sVar8 * (float)_DAT_00575038;
              local_14 = local_18 - (float)(int)ROUND(local_18);
              sVar8 = (short)(int)ROUND(local_18);
              if ((int)local_18 < 0) {
                sVar8 = sVar8 + (ushort)(0 < (int)local_14);
              }
              else {
                sVar8 = sVar8 - (ushort)(0x80000000 < (uint)local_14);
              }
            }
            iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
            fVar1 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0));
            if ((byte)((float)(int)sVar8 < fVar1 |
                      (byte)((ushort)((ushort)(NAN((float)(int)sVar8) || NAN(fVar1)) << 10) >> 8))
                != 1) {
              local_20 = (int)sVar8;
              fVar4 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0));
              if ((byte)((float)local_20 < fVar4 |
                        (byte)((ushort)((ushort)(NAN((float)local_20) || NAN(fVar4)) << 10) >> 8))
                  != 1) {
                if ((_DAT_005750b0 < fVar1) || (_DAT_005750b0 < fVar4)) {
                  *(undefined2 *)(param_1 + 0xc8ca) = 0xe;
                }
                else {
                  *(undefined2 *)(param_1 + 0xc8ca) = 5;
                }
                goto LAB_00406bc2;
              }
            }
            local_20 = (int)sVar8;
            *(undefined2 *)(param_1 + 0xc8ca) = 7;
          }
        }
        else if ((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc) & 2) == 0)
        {
          if (*(short *)(param_1 + 0xc8ca) != 0x10) {
            *(undefined2 *)(param_1 + 0xc8ca) = 6;
          }
        }
        else {
          *(undefined2 *)(param_1 + 0xc8ca) = 5;
        }
LAB_00406bc2:
        cVar7 = FUN_004687b0(param_1);
        if (cVar7 == '\0') {
          FUN_0040d9a0(param_1);
          FUN_00413610(param_1,0);
        }
      }
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0xd) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    sVar8 = *(short *)(param_1 + 0x70);
    if ((sVar8 == -1) || (_DAT_00575000 < *(float *)(param_1 + 0x4c))) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
    }
    else {
      sVar3 = *(short *)(param_1 + 0x9a);
      if (sVar3 != -1) {
        if (sVar8 == sVar3) {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          return;
        }
        sVar11 = *(short *)(DAT_005912a0 + 0x9a + sVar8 * 0xc948);
        if (sVar3 == sVar11) {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          return;
        }
        if ((sVar11 != -1) &&
           (sVar11 = *(short *)(DAT_005912a0 + 0x9a + sVar11 * 0xc948), sVar11 != -1)) {
          if (*(short *)(DAT_005912a0 + 0x9a + sVar8 * 0xc948) == sVar11) {
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            return;
          }
          sVar2 = *(short *)(DAT_005912a0 + 0x9a + sVar3 * 0xc948);
          if ((sVar2 != -1) && (*(short *)(DAT_005912a0 + 0x9a + sVar2 * 0xc948) == sVar11)) {
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            return;
          }
        }
      }
      if ((sVar3 == sVar8) && (*(short *)(param_1 + 0x8c) == -1)) {
        *(undefined2 *)(param_1 + 0x96) = 0;
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
      }
      iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
      if (*(char *)(iVar12 + 0xb8 + DAT_005912a0) == '\0') {
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
        *(undefined2 *)(param_1 + 0x96) = 0;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
      }
      else {
        cVar7 = FUN_004687b0(DAT_005912a0 + iVar12);
        if (cVar7 == '\0') {
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
          if ((_DAT_005750b0 <
               ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0))) ||
             (_DAT_005750b0 <
              ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
            cVar7 = FUN_00410f20(param_1);
            if (cVar7 == '\0') {
              if (*(short *)(param_1 + 0xc8ca) != 0x11) {
                *(undefined2 *)(param_1 + 0xc8ca) = 7;
              }
            }
            else if (*(short *)(param_1 + 0x88) < 3) {
              *(undefined2 *)(param_1 + 0xc8c8) = 3;
              *(undefined2 *)(param_1 + 0xc8ca) = 5;
            }
            else {
              *(undefined2 *)(param_1 + 0xc8ca) = 0xe;
            }
          }
          else if ((*(short *)(param_1 + 0xc8ca) != 0x10) && (*(short *)(param_1 + 0xc8ca) != 0x11))
          {
            *(undefined2 *)(param_1 + 0xc8ca) = 6;
          }
        }
        else if ((*(char *)(DAT_005912a0 + 0xb9 + *(short *)(param_1 + 0x70) * 0xc948) == '\0') ||
                (_DAT_00575000 < *(float *)(param_1 + 0x4c))) {
          *(short *)(param_1 + 0x6c) = *(short *)(param_1 + 0x70);
          local_18 = (_DAT_005750a0 -
                     *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)) *
                     _DAT_005750c0;
          local_20 = (int)ROUND(local_18);
          local_14 = local_18 - (float)local_20;
          if ((int)local_18 < 0) {
            uVar9 = (ushort)(0 < (int)local_14);
          }
          else {
            uVar9 = -(ushort)(0x80000000 < (uint)local_14);
          }
          sVar8 = (short)local_20 + uVar9;
          cVar7 = IsInertialess(param_1);
          if (cVar7 != '\0') {
            sVar8 = sVar8 * 4;
          }
          iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
          fVar1 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0));
          if (((float)(int)sVar8 < fVar1) ||
             (local_20 = (int)sVar8,
             (float)local_20 <
             ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
            local_20 = sVar8 * 2;
            if (((float)local_20 < fVar1) ||
               ((float)local_20 <
                ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
              *(undefined2 *)(param_1 + 0xc8ca) = 9;
            }
            else {
              *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
            }
          }
          else {
            *(undefined2 *)(param_1 + 0xc8ca) = 0xf;
          }
        }
        else {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
        }
      }
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0xe) {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    *(undefined2 *)(param_1 + 0x6c) = 0xffff;
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
    local_1c = (float)((float10)_DAT_00735448 * (float10)_DAT_005750c8);
    local_18 = *(float *)(param_1 + 0x44);
    local_20 = (int)ROUND(local_18);
    local_14 = local_18 - (float)local_20;
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    FUN_0043b4a0((int)(short)((short)local_20 + uVar9),local_1c,param_1 + 0x18);
    if (*(float *)(param_1 + 0x4c) <= _DAT_00575000) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
    }
  }
  if (((*(short *)(param_1 + 0xc8c8) == 5) && (*(short *)(param_1 + 0x9a) != -1)) &&
     (*(short *)(param_1 + 0x8c) == -1)) {
    *(short *)(param_1 + 0x6c) = *(short *)(param_1 + 0x9a);
    local_18 = (_DAT_005750a0 - *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)
               ) * _DAT_005750a4;
    local_14 = local_18 - (float)(int)ROUND(local_18);
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    sVar8 = (short)(int)ROUND(local_18) + uVar9;
    if (sVar8 < 100) {
      sVar8 = 100;
    }
    iVar12 = *(short *)(param_1 + 0x9a) * 0xc948;
    if (((float)(int)sVar8 <
         ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0))) ||
       ((float)(int)sVar8 <
        ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
      *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
    }
    else {
      *(undefined2 *)(param_1 + 0xc8ca) = 8;
    }
    local_20 = (int)sVar8;
    cVar7 = FUN_00464a90(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0,param_1);
    if (cVar7 == '\0') {
      *(undefined2 *)(param_1 + 0xc8ca) = 1;
    }
  }
  if (((*(short *)(param_1 + 0xc8c8) == 10) && (*(short *)(param_1 + 0x9a) != -1)) &&
     (*(short *)(param_1 + 0x8c) == -1)) {
    *(short *)(param_1 + 0x6c) = *(short *)(param_1 + 0x9a);
    cVar7 = FUN_00464a90(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0,param_1);
    if (cVar7 == '\0') {
      iVar12 = *(short *)(param_1 + 0x9a) * 0xc948;
      if ((_DAT_005750a8 <
           ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0))) ||
         (_DAT_005750a8 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0))
         )) {
        *(undefined2 *)(param_1 + 0xc8ca) = 9;
      }
      else {
        *(undefined2 *)(param_1 + 0xc8ca) = 1;
      }
    }
    else {
      iVar12 = *(short *)(param_1 + 0x9a) * 0xc948;
      fVar1 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0));
      if ((_DAT_005750a8 < fVar1) ||
         (_DAT_005750a8 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0))
         )) {
        if ((_DAT_005750ac < fVar1) ||
           (_DAT_005750ac <
            ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
          *(undefined2 *)(param_1 + 0xc8ca) = 9;
        }
        else {
          *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
        }
      }
      else {
        *(undefined2 *)(param_1 + 0xc8ca) = 0xc;
      }
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0xc) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    *(undefined2 *)(param_1 + 0x6c) = 0;
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    local_18 = (_DAT_005750a0 - *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)
               ) * _DAT_005750c0;
    local_20 = (int)ROUND(local_18);
    local_14 = local_18 - (float)local_20;
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    sVar8 = (short)local_20 + uVar9;
    if (*(float *)(DAT_005912a0 + 0x50) <= _DAT_00575000) {
      cVar7 = FUN_00464a90(DAT_005912a0,param_1);
      if (cVar7 == '\0') {
        *(undefined2 *)(param_1 + 0xc8ca) = 1;
      }
      else {
        fVar1 = ABS(*(float *)(param_1 + 0x18) - *(float *)(DAT_005912a0 + 0x18));
        if (((float)(int)sVar8 < fVar1) ||
           (local_20 = (int)sVar8,
           (float)local_20 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912a0 + 0x1c)))) {
          local_18 = (_DAT_005750a0 -
                     *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)) *
                     _DAT_005750d0;
          local_14 = local_18 - (float)(int)ROUND(local_18);
          if ((int)local_18 < 0) {
            uVar9 = (ushort)(0 < (int)local_14);
          }
          else {
            uVar9 = -(ushort)(0x80000000 < (uint)local_14);
          }
          sVar8 = (short)(int)ROUND(local_18) + uVar9;
          if (((float)(int)sVar8 < fVar1) ||
             (local_20 = (int)sVar8,
             (float)local_20 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912a0 + 0x1c)))) {
            local_20 = (int)sVar8;
            *(undefined2 *)(param_1 + 0xc8ca) = 9;
          }
          else {
            *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
          }
        }
        else {
          *(undefined2 *)(param_1 + 0xc8ca) = 0xc;
        }
      }
    }
    else {
      *(undefined2 *)(param_1 + 0xc8c8) = 0xb;
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 6) {
    *(undefined4 *)(param_1 + 0x50) = 0;
    *(undefined2 *)(param_1 + 0xc8ca) = 1;
  }
  if (*(short *)(param_1 + 0xc8c8) == 7) {
    sVar8 = *(short *)(param_1 + 0x70);
    if ((sVar8 != -1) && (*(float *)(param_1 + 0x4c) <= _DAT_00575000)) {
      if (*(char *)(DAT_005912a0 + 0xb8 + sVar8 * 0xc948) != '\0') {
        if (sVar8 == 0) {
          DAT_00591100 = 1;
        }
        iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
        if ((_DAT_0057501c <
             ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0))) ||
           (_DAT_0057501c <
            ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
          *(undefined2 *)(param_1 + 0xc8ca) = 9;
        }
        else if (*(short *)(param_1 + 0x70) == 0) {
          local_28 = *(float *)(param_1 + 0x20) - *(float *)(DAT_005912a0 + 0x20);
          local_24 = *(float *)(param_1 + 0x24) - *(float *)(DAT_005912a0 + 0x24);
          if (*(short *)(param_1 + 0xc8d0) == 0x3ff) {
            local_24 = 0.0;
            local_28 = 0.0;
          }
          if (*(short *)(param_1 + 0xc8d0) == 0x3ff) {
            *(undefined2 *)(param_1 + 0x90) = 0;
            if ((int)((uint)(*(short *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) == 0) *
                     (int)DAT_0059799e) < 0x1f) {
              FUN_004d64f0(DAT_00591570,1,DAT_007353f2);
              sVar8 = FUN_004683b0(3);
              FUN_004b8ca0(local_128,30000,sVar8 + 2);
              FUN_0047e2d0(local_128,0x168,0,0xc,&DAT_00733b44,0,0);
              FUN_00410670(param_1);
            }
            else {
              *(undefined2 *)(param_1 + 0xc8c8) = 4;
              *(undefined2 *)(param_1 + 0x70) = 0;
              *(undefined2 *)(param_1 + 0x6c) = 0xffff;
              *(undefined2 *)(param_1 + 0x96) = 1;
            }
          }
          else {
            *(undefined2 *)(param_1 + 0x6c) = 0xffff;
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            FUN_00401800(param_1);
          }
        }
        else {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
        }
        goto LAB_0040782f;
      }
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
    }
    *(undefined2 *)(param_1 + 0xc8c8) = 0;
  }
LAB_0040782f:
  if (*(short *)(param_1 + 0xc8c8) == 8) {
    *(undefined4 *)(param_1 + 0x50) = 0xc479c000;
    *(undefined2 *)(param_1 + 0xc8ca) = 10;
  }
  if ((*(short *)(param_1 + 0xc8c8) == 9) && (*(short *)(param_1 + 0x70) != -1)) {
    *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
    local_18 = (_DAT_005750a0 - *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)
               ) * _DAT_005750d4;
    local_14 = local_18 - (float)(int)ROUND(local_18);
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    sVar8 = (short)(int)ROUND(local_18) + uVar9;
    iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
    fVar1 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0));
    if (((byte)((float)(int)sVar8 < fVar1 |
               (byte)((ushort)((ushort)(NAN((float)(int)sVar8) || NAN(fVar1)) << 10) >> 8)) == 1) ||
       (local_20 = (int)sVar8,
       fVar1 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)),
       (byte)((float)local_20 < fVar1 |
             (byte)((ushort)((ushort)(NAN((float)local_20) || NAN(fVar1)) << 10) >> 8)) == 1)) {
      local_20 = (int)sVar8;
      *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
    }
    else if (((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x20))) ||
            ((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x24)))) {
      *(undefined2 *)(param_1 + 0xc8ca) = 1;
    }
    else {
      *(undefined4 *)(param_1 + 0x24) = 0;
      *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_1 + 0x24);
      iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
      if ((float)_DAT_00575010 < *(float *)(iVar12 + 0x38 + DAT_005912a0)) {
        if (*(short *)(param_1 + 0x70) == 0) {
          FUN_004d64f0(DAT_00591564,1,DAT_007353f2);
          FUN_004d6030(local_128,*(short *)(param_1 + 0x76) * 0xabc + DAT_005912a4 + 0x6c,0x3e);
          FUN_0046d250(local_128);
          FUN_004d6070(local_128,&DAT_0056b000);
          FUN_0046eeb0(local_230,&DAT_0072d5cc);
          FUN_0046d250(local_230);
          FUN_004d6070(local_128,local_230);
          FUN_004d6070(local_128,&DAT_0056b004);
          FUN_004d6030(local_230,&DAT_00599acc,0x3e);
          FUN_0046d250(local_230);
          FUN_004d6070(local_128,local_230);
          FUN_004d6070(local_128,&DAT_0056b00c);
          FUN_0046d380(local_128);
          FUN_0047e2d0(local_128,0xf0,0,0xc,&DAT_00733b44,0,0);
          DAT_00596d21 = 1;
          DAT_00596d24 = 1;
        }
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
        *(undefined2 *)(param_1 + 0xc8ca) = 0;
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      }
      else {
        local_1c = *(float *)(iVar12 + 0x38 + DAT_005912a0) + (float)_DAT_005750d8;
        *(float *)(iVar12 + 0x38 + DAT_005912a0) = local_1c;
        if (*(short *)(param_1 + 0x70) == 0) {
          DAT_00596d24 = 1;
        }
      }
    }
  }
  if ((*(short *)(param_1 + 0xc8c8) == 0xf) && (*(short *)(param_1 + 0x70) != -1)) {
    iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
    if ((*(char *)(iVar12 + 0xb8 + DAT_005912a0) == '\0') ||
       (cVar7 = FUN_004687b0(DAT_005912a0 + iVar12), cVar7 == '\0')) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      return;
    }
    *(undefined2 *)(param_1 + 0x6c) = *(undefined2 *)(param_1 + 0x70);
    local_18 = (_DAT_005750a0 - *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)
               ) * _DAT_005750c0 + _DAT_005750a4;
    local_20 = (int)ROUND(local_18);
    local_14 = local_18 - (float)local_20;
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    sVar8 = (short)local_20 + uVar9;
    cVar7 = IsInertialess(param_1);
    if (cVar7 != '\0') {
      sVar8 = sVar8 * 4;
    }
    iVar12 = *(short *)(param_1 + 0x70) * 0xc948;
    if (((float)(int)sVar8 <
         ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar12 + 0x18 + DAT_005912a0))) ||
       ((float)(int)sVar8 <
        ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar12 + 0x1c + DAT_005912a0)))) {
      *(undefined2 *)(param_1 + 0xc8ca) = 0xb;
    }
    else {
      *(undefined2 *)(param_1 + 0xc8ca) = 0xf;
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0x10) {
    local_18 = (_DAT_005750a0 - *(float *)(DAT_005912a4 + 0x38 + *(short *)(param_1 + 0x76) * 0xabc)
               ) * _DAT_005750d4;
    local_14 = local_18 - (float)(int)ROUND(local_18);
    if ((int)local_18 < 0) {
      uVar9 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar9 = -(ushort)(0x80000000 < (uint)local_14);
    }
    sVar8 = (short)(int)ROUND(local_18) + uVar9;
    if (*(char *)(DAT_005912d8 + 0x20) == '\0') {
      *(undefined2 *)(param_1 + 0xc8ca) = 1;
    }
    else if (((float)(int)sVar8 < ABS(*(float *)(param_1 + 0x18) - *(float *)(DAT_005912d8 + 4))) ||
            ((float)(int)sVar8 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912d8 + 8)))) {
      *(undefined2 *)(param_1 + 0xc8ca) = 0x13;
    }
    else {
      *(undefined2 *)(param_1 + 0xc8ca) = 0x14;
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0x12) {
    local_28 = (float)(int)*(short *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x6c) * 0x498);
    sVar8 = 0;
    local_20 = (int)*(short *)(DAT_005912a8 + 6 + *(short *)(param_1 + 0x6c) * 0x498);
    local_24 = (float)local_20;
    iVar12 = 0;
    do {
      if (((((*(ushort *)(DAT_005912b4 + 0x22 + iVar12) & 0x400) != 0) &&
           (0 < *(short *)(DAT_005912a4 + 0x5e8 +
                          (*(short *)(param_1 + 0x76) * 0x55e + (int)sVar8) * 2))) &&
          (cVar7 = FUN_00468990(param_1,(int)sVar8), cVar7 != '\0')) &&
         (((sVar3 = *(short *)(DAT_005912b4 + 6 + iVar12), sVar3 != 0 && (sVar3 != 3)) &&
          (sVar11 = sVar8, sVar3 < 8)))) break;
      sVar8 = sVar8 + 1;
      iVar12 = iVar12 + 200;
      sVar11 = -1;
    } while (sVar8 < 0x100);
    fVar13 = (float10)FUN_0043b710(param_1 + 0x18,&local_28);
    fVar1 = (float)fVar13;
    if (sVar11 == -1) {
      local_1c = 1.0;
    }
    else {
      local_1c = *(float *)(sVar11 * 200 + 0x5c + DAT_005912b4);
      local_1c = local_1c * local_1c;
    }
    if (local_1c * (float)_DAT_005750e0 < fVar1) {
      *(undefined2 *)(param_1 + 0xc8ca) = 2;
    }
    else if ((byte)(fVar1 < local_1c * (float)_DAT_005750e8 |
                   (byte)((ushort)((ushort)(NAN(fVar1) || NAN(local_1c * (float)_DAT_005750e8)) <<
                                  10) >> 8)) == 1) {
      *(undefined2 *)(param_1 + 0xc8ca) = 3;
    }
    else {
      if (((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x20))) ||
         ((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x24)))) {
        *(undefined2 *)(param_1 + 0xc8ca) = 1;
      }
      else {
        *(undefined2 *)(param_1 + 0xc8ca) = 0x16;
      }
      *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_00575088;
      *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) * (float)_DAT_00575088;
      *(float *)(param_1 + 0x48) = *(float *)(param_1 + 0x48) * (float)_DAT_00575088;
    }
  }
  if (*(short *)(param_1 + 0xc8c8) == 0x11) {
    *(undefined2 *)(param_1 + 0xc8ca) = 0x15;
  }
  if (*(short *)(param_1 + 0xc8c8) == 0) {
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
  }
  return;
}

