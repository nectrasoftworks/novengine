/* AI movement-state steering executor auto-export 00408150 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00408150(int param_1)

{
  short *psVar1;
  float fVar2;
  float fVar3;
  short sVar4;
  ushort uVar5;
  bool bVar6;
  char cVar7;
  char cVar8;
  undefined2 uVar9;
  short sVar10;
  ushort uVar11;
  byte bVar15;
  short sVar12;
  undefined4 uVar13;
  int iVar14;
  uint uVar16;
  int iVar17;
  float10 fVar18;
  undefined1 local_260 [256];
  undefined8 local_160;
  undefined4 local_158;
  undefined4 uStack_154;
  undefined1 local_150 [256];
  undefined8 local_50;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_1c;
  float local_18;
  float local_14;
  
  *(undefined4 *)(param_1 + 0x30) = 0;
  *(undefined1 *)(param_1 + 0xba) = 0;
  if ((float)_DAT_00575008 <= *(float *)(param_1 + 0x34)) {
    fVar18 = (float10)GetMaxSpeed(param_1);
    *(float *)(param_1 + 0x34) = (float)fVar18;
  }
  cVar7 = FUN_004687b0(param_1);
  local_28 = *(float *)(param_1 + 0x44);
  local_14 = (float)(int)ROUND(local_28);
  local_24 = local_28 - (float)(int)local_14;
  if ((int)local_28 < 0) {
    uVar11 = (ushort)(0 < (int)local_24);
  }
  else {
    uVar11 = -(ushort)(0x80000000 < (uint)local_24);
  }
  *(ushort *)(param_1 + 0x68) = SUB42(local_14,0) + uVar11;
  if (*(short *)(param_1 + 0xc8ca) == 0) {
    FUN_00411540(param_1);
  }
  if ((*(short *)(param_1 + 0xc8ca) == 0x12) && (cVar7 == '\0')) {
    if (*(short *)(param_1 + 0xc906) < 1) {
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
    }
    else {
      iVar14 = *(short *)(param_1 + 0xc906) * 0xc948;
      local_50._0_4_ = *(float *)(iVar14 + 0x18 + DAT_005912a0);
      local_50._4_4_ = *(float *)(iVar14 + 0x1c + DAT_005912a0);
      fVar18 = (float10)GetMaxSpeed(param_1,&local_50);
      local_28 = *(float *)(iVar14 + 0x44 + DAT_005912a0);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar11),(float)(fVar18 * (float10)_DAT_005750d4)
                  );
      uVar9 = FUN_0043b670(param_1 + 0x18,&local_50);
      *(undefined2 *)(param_1 + 0x68) = uVar9;
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 + (float10)_DAT_00575110);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        fVar18 = (float10)GetAccel(param_1);
        *(float *)(param_1 + 0x30) = (float)fVar18;
      }
      if ((*(short *)(param_1 + 0xc8c8) == 4) && (*(short *)(param_1 + 0x70) != -1)) {
        FUN_0040d220(param_1);
      }
    }
  }
  if ((*(short *)(param_1 + 0xc8ca) == 1) && (cVar7 == '\0')) {
    if (((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x20))) ||
       ((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x24)))) {
      cVar8 = IsInertialess(param_1);
      if (cVar8 == '\0') {
        local_50._4_4_ = 0.0;
        local_50._0_4_ = 0.0;
        local_38 = *(float *)(param_1 + 0x20) * (float)_DAT_00575010;
        local_34 = *(float *)(param_1 + 0x24) * (float)_DAT_00575010;
        local_18 = local_34;
        sVar10 = FUN_0043b670(&local_50,&local_38);
        iVar14 = sVar10 + 0xb4;
        *(short *)(param_1 + 0x68) =
             (short)iVar14 +
             ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >> 0x28) - (short)(iVar14 >> 0x1f))
             * -0x168;
        fVar18 = (float10)FUN_00463e70(param_1);
        local_18 = (float)(fVar18 + (float10)_DAT_00575018);
        local_28 = *(float *)(param_1 + 0x44);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),
                              (int)(short)(SUB42(local_14,0) + uVar11));
        uVar16 = (int)sVar10 >> 0x1f;
        local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
        if ((byte)((float)(int)local_14 < local_18 |
                  (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
            == 1) {
          if (((float)_DAT_00575118 <= ABS(*(float *)(param_1 + 0x20))) ||
             ((float)_DAT_00575118 <= ABS(*(float *)(param_1 + 0x24)))) {
            fVar18 = (float10)GetAccel(param_1);
            *(float *)(param_1 + 0x30) = (float)fVar18;
          }
          else {
            fVar18 = (float10)GetAccel(param_1);
            *(float *)(param_1 + 0x30) = (float)(fVar18 * (float10)_DAT_00575038);
            *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_005750f8;
            *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) * (float)_DAT_005750f8;
            local_18 = *(float *)(param_1 + 0x48) * (float)_DAT_005750f8;
            *(float *)(param_1 + 0x48) = local_18;
          }
        }
        else if (*(short *)(param_1 + 0xc8c8) == 9) {
          *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_005750f8;
          *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) * (float)_DAT_005750f8;
          local_18 = *(float *)(param_1 + 0x48) * (float)_DAT_005750f8;
          *(float *)(param_1 + 0x48) = local_18;
        }
      }
      else {
        fVar18 = (float10)GetAccel(param_1);
        local_18 = (float)(-fVar18 * (float10)_DAT_00575038);
        *(float *)(param_1 + 0x30) = local_18;
      }
    }
    else {
      *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_005750f0;
      *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) * (float)_DAT_005750f0;
      local_18 = *(float *)(param_1 + 0x48) * (float)_DAT_005750f0;
      *(float *)(param_1 + 0x48) = local_18;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
    }
    FUN_00411540(param_1);
  }
  local_160 = CONCAT44(local_160._4_4_,(undefined4)local_160);
  local_50 = CONCAT44(local_50._4_4_,(float)local_50);
  if (((*(short *)(param_1 + 0xc8ca) == 2) &&
      (local_160 = CONCAT44(local_160._4_4_,(undefined4)local_160),
      local_50 = CONCAT44(local_50._4_4_,(float)local_50), *(short *)(param_1 + 0x6c) != -1)) &&
     (local_160 = CONCAT44(local_160._4_4_,(undefined4)local_160),
     local_50 = CONCAT44(local_50._4_4_,(float)local_50), cVar7 == '\0')) {
    local_160 = FUN_00463520(*(undefined4 *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x6c) * 0x498))
    ;
    local_50 = local_160;
    uVar9 = FUN_0043b670(param_1 + 0x18,&local_50);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_00575100);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      local_50._0_4_ =
           *(float *)(param_1 + 0x18) -
           (float)(int)*(short *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x6c) * 0x498);
      local_14 = (float)(int)*(short *)(DAT_005912a8 + 6 + *(short *)(param_1 + 0x6c) * 0x498);
      local_50._4_4_ = *(float *)(param_1 + 0x1c) - (float)(int)local_14;
      if (((byte)(ABS((float)local_50) < _DAT_00575104 |
                 (byte)((ushort)((ushort)(NAN(ABS((float)local_50)) || NAN(_DAT_00575104)) << 10) >>
                       8)) == 1) &&
         ((byte)(ABS(local_50._4_4_) < _DAT_00575104 |
                (byte)((ushort)((ushort)(NAN(ABS(local_50._4_4_)) || NAN(_DAT_00575104)) << 10) >> 8
                      )) == 1)) {
        fVar18 = (float10)GetAccel(param_1);
        *(float *)(param_1 + 0x30) = (float)fVar18;
        fVar18 = (float10)GetMaxSpeed(param_1);
        local_18 = (float)(fVar18 * (float10)_DAT_00575108);
        *(float *)(param_1 + 0x34) = local_18;
      }
      else {
        fVar18 = (float10)GetAccel(param_1);
        *(float *)(param_1 + 0x30) = (float)fVar18;
        *(undefined4 *)(param_1 + 0x34) = 0;
      }
    }
  }
  if ((*(short *)(param_1 + 0xc8ca) == 3) && (cVar7 == '\0')) {
    local_50._4_4_ = 0.0;
    local_50._0_4_ = 0.0;
    uVar9 = FUN_0043b670(&local_50,param_1 + 0x18);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_00575120);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      fVar18 = (float10)GetAccel(param_1);
      *(float *)(param_1 + 0x30) = (float)fVar18;
      *(undefined4 *)(param_1 + 0x34) = 0;
    }
  }
  local_158 = CONCAT22(local_158._2_2_,(short)local_158);
  if ((*(short *)(param_1 + 0xc8ca) == 4) &&
     (local_158 = CONCAT22(local_158._2_2_,(short)local_158), cVar7 == '\0')) {
    local_50._4_4_ = 0.0;
    local_50._0_4_ = 0.0;
    uVar9 = FUN_0043b670(&local_50,param_1 + 0x18);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    if (*(float *)(param_1 + 0x50) <= _DAT_00575000) {
      *(undefined4 *)(param_1 + 0x50) = 0x3f800000;
      uVar13 = FUN_004d5e10();
      *(undefined4 *)(param_1 + 0xa4) = uVar13;
    }
    if (_DAT_00575018 < *(float *)(param_1 + 0x50)) {
      uVar16 = FUN_004d5e10();
      if (uVar16 < *(uint *)(param_1 + 0xa4)) {
        uVar13 = FUN_004d5e10();
        *(undefined4 *)(param_1 + 0xa4) = uVar13;
      }
    }
    local_18 = *(float *)(param_1 + 0x50) + (float)_DAT_00735448;
    *(float *)(param_1 + 0x50) = local_18;
    sVar10 = FUN_0046efb0();
    local_14 = (float)(int)sVar10;
    local_18 = (float)(int)local_14 /
               *(float *)(DAT_005912a4 + 0x44 + *(short *)(param_1 + 0x76) * 0xabc);
    iVar14 = FUN_004d5e10();
    local_158 = iVar14 - *(int *)(param_1 + 0xa4);
    uStack_154 = 0;
    local_50 = CONCAT44(local_50._4_4_,(float)local_50);
    if (local_18 <= (float)local_158) {
      if (((*(short *)(param_1 + 0xc8d2) != -1) &&
          (iVar14 = *(short *)(param_1 + 0xc8d2) * 0x8e6,
          *(short *)(iVar14 + 0x10 + DAT_005914b4) != -6)) &&
         (*(short *)(iVar14 + 10 + DAT_005914b4) == 6)) {
        psVar1 = (short *)(iVar14 + 0x2e + DAT_005914b4);
        *psVar1 = *psVar1 + 1;
        iVar14 = *(short *)(param_1 + 0xc8d2) * 0x8e6;
        if (0 < *(short *)(iVar14 + 6 + DAT_005914b4)) {
          psVar1 = (short *)(iVar14 + 6 + DAT_005914b4);
          *psVar1 = *psVar1 + -1;
        }
      }
      *(undefined4 *)(param_1 + 0x50) = 0;
      *(undefined1 *)(param_1 + 0xb8) = 0;
      *(undefined2 *)(param_1 + 0x74) = 0xffff;
      local_50 = CONCAT44(local_50._4_4_,(float)local_50);
    }
  }
  if ((*(short *)(param_1 + 0xc8ca) == 0xd) && (cVar7 == '\0')) {
    local_28 = *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x9a) * 0xc948);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    *(ushort *)(param_1 + 0x68) = SUB42(local_14,0) + uVar11;
    iVar14 = *(short *)(param_1 + 0x9a) * 0xc948;
    if (_DAT_00575018 < *(float *)(iVar14 + 0x50 + DAT_005912a0)) {
      if (_DAT_00575018 < *(float *)(param_1 + 0x50)) {
        uVar16 = FUN_004d5e10();
        if (uVar16 < *(uint *)(param_1 + 0xa4)) {
          uVar13 = FUN_004d5e10();
          *(undefined4 *)(param_1 + 0xa4) = uVar13;
        }
      }
      if ((_DAT_005750c0 < *(float *)(param_1 + 0x50)) && (*(short *)(param_1 + 0x9a) != 0)) {
        *(undefined2 *)(param_1 + 0x68) =
             *(undefined2 *)(DAT_005912a0 + 0x68 + *(short *)(param_1 + 0x9a) * 0xc948);
        *(undefined2 *)(param_1 + 0x9a) = 0xffff;
        *(undefined2 *)(param_1 + 0x88) =
             *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc);
        *(undefined2 *)(param_1 + 0xc8c8) = 2;
        *(undefined2 *)(param_1 + 0xc8ca) = 4;
      }
      iVar14 = *(short *)(param_1 + 0x9a) * 0xc948;
      local_28 = *(float *)(iVar14 + 0x44 + DAT_005912a0);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),
                            (int)*(short *)(iVar14 + 0x68 + DAT_005912a0));
      uVar16 = (int)sVar10 >> 0x1f;
      if ((int)(((int)sVar10 ^ uVar16) - uVar16) < 0xb) {
        *(undefined2 *)(param_1 + 0x6c) =
             *(undefined2 *)(DAT_005912a0 + 0x6c + *(short *)(param_1 + 0x9a) * 0xc948);
        if ((byte)((byte)((ushort)((ushort)NAN(*(float *)(param_1 + 0x50)) << 10) >> 8) |
                  (byte)((ushort)((ushort)(*(float *)(param_1 + 0x50) == 0.0) << 0xe) >> 8)) == 0x40
           ) {
          *(undefined4 *)(param_1 + 0x50) = 0x3f800000;
          uVar13 = FUN_004d5e10();
          *(undefined4 *)(param_1 + 0xa4) = uVar13;
        }
        *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_005750f0;
        local_18 = *(float *)(param_1 + 0x24) * (float)_DAT_005750f0;
        *(float *)(param_1 + 0x24) = local_18;
        *(undefined4 *)(param_1 + 0x30) = 0;
        *(undefined4 *)(param_1 + 0x34) = 0xbf800000;
        *(float *)(param_1 + 0x50) = *(float *)(param_1 + 0x50) + _DAT_00575018;
      }
      else {
        fVar18 = (float10)FUN_00463e70(param_1);
        local_18 = (float)fVar18;
        iVar14 = *(short *)(param_1 + 0x9a) * 0xc948;
        local_28 = *(float *)(iVar14 + 0x44 + DAT_005912a0);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),
                              (int)*(short *)(iVar14 + 0x68 + DAT_005912a0));
        uVar16 = (int)sVar10 >> 0x1f;
        local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
        if ((float)(int)local_14 <= local_18) {
          *(undefined4 *)(param_1 + 0x4c) = 0x43340000;
        }
        else {
          *(undefined2 *)(param_1 + 0x68) =
               *(undefined2 *)(DAT_005912a0 + 0x68 + *(short *)(param_1 + 0x9a) * 0xc948);
          *(undefined4 *)(param_1 + 0x50) = 0xbf800000;
        }
      }
    }
    else {
      iVar14 = DAT_005912a0 + iVar14;
      *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(iVar14 + 0x20);
      *(undefined4 *)(param_1 + 0x24) = *(undefined4 *)(iVar14 + 0x24);
      FUN_00414390(param_1,0);
      *(undefined2 *)(param_1 + 0xc8d4) =
           *(undefined2 *)(DAT_005912a0 + 0xc8d4 + *(short *)(param_1 + 0x9a) * 0xc948);
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 5) && (*(short *)(param_1 + 0x70) != -1)) && (cVar7 == '\0')
     ) {
    sVar10 = *(short *)(param_1 + 0xc906);
    if (0 < sVar10) {
      FUN_00414390(param_1,0);
      *(undefined2 *)(param_1 + 0xc8d4) = *(undefined2 *)(DAT_005912a0 + 0xc8d4 + sVar10 * 0xc948);
    }
    uVar9 = FUN_0043b670(*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0 + 0x18,param_1 + 0x18);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_00575110);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      fVar18 = (float10)GetAccel(param_1);
      *(float *)(param_1 + 0x30) = (float)fVar18;
      *(undefined4 *)(param_1 + 0x34) = 0;
    }
    if ((int)*(short *)(param_1 + 0xc8c8) - 3U < 2) {
      FUN_0040ce00(param_1);
    }
    if ((*(char *)(param_1 + 0xbd) != '\0') &&
       ((iVar14 = *(short *)(param_1 + 0x70) * 0xc948,
        fVar2 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0)),
        (byte)(fVar2 < _DAT_005750b0 |
              (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1 ||
        (fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)),
        (byte)(fVar2 < _DAT_005750b0 |
              (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1)))) {
      *(undefined2 *)(param_1 + 0xc8ca) = 0x11;
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 6) && (sVar10 = *(short *)(param_1 + 0x70), sVar10 != -1))
     && (cVar7 == '\0')) {
    sVar12 = *(short *)(param_1 + 0x72);
    if (sVar12 == -1) {
      if (*(short *)(param_1 + 0xc8da) == -1) {
        uVar9 = FUN_0043b670(param_1 + 0x18,sVar10 * 0xc948 + DAT_005912a0 + 0x18);
        *(undefined2 *)(param_1 + 0x68) = uVar9;
      }
      else {
        uVar9 = FUN_0043b740(param_1,sVar10 * 0xc948 + DAT_005912a0,
                             (int)*(short *)(param_1 + 0xc8da),param_1 + 0x18);
        *(undefined2 *)(param_1 + 0x68) = uVar9;
      }
    }
    else {
      sVar4 = *(short *)(DAT_005912b4 + 6 + sVar12 * 200);
      if ((sVar4 == -1) || (sVar4 == 6)) {
        uVar9 = FUN_0043b740(param_1,sVar10 * 0xc948 + DAT_005912a0,(int)sVar12,param_1 + 0x18);
        *(undefined2 *)(param_1 + 0x68) = uVar9;
      }
      else {
        uVar9 = FUN_0043b670(param_1 + 0x18,sVar10 * 0xc948 + DAT_005912a0 + 0x18);
        *(undefined2 *)(param_1 + 0x68) = uVar9;
      }
    }
    FUN_0040ce00(param_1);
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_005750d4);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      fVar18 = (float10)GetAccel(param_1);
      *(float *)(param_1 + 0x30) = (float)fVar18;
      *(undefined4 *)(param_1 + 0x34) = 0;
    }
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 * (float10)_DAT_00575120);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      FUN_0040d470(param_1,0);
      cVar8 = IsInertialess(param_1);
      if ((((cVar8 != '\0') &&
           (iVar14 = *(short *)(param_1 + 0x70) * 0xc948,
           fVar2 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0)),
           (byte)(fVar2 < _DAT_0057501c |
                 (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_0057501c)) << 10) >> 8)) == 1)) &&
          (fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)),
          (byte)(fVar2 < _DAT_0057501c |
                (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_0057501c)) << 10) >> 8)) == 1)) &&
         (fVar2 = *(float *)(iVar14 + 0x48 + DAT_005912a0), fVar2 < *(float *)(param_1 + 0x48))) {
        *(float *)(param_1 + 0x34) = fVar2;
      }
    }
    iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
    fVar2 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0));
    if (((byte)(fVar2 < _DAT_005750b0 |
               (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1) ||
       (fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)),
       (byte)(fVar2 < _DAT_005750b0 |
             (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1)) {
LAB_00409362:
      if (*(short *)(param_1 + 0x70) == 0) {
LAB_0040936d:
        cVar8 = FUN_0046b330(param_1);
        if (cVar8 == '\0') goto LAB_00409441;
      }
      else {
        sVar10 = FUN_004683b0(2);
        if (sVar10 != 0) goto LAB_0040936d;
      }
      local_1c = 1.7236e-43;
      iVar14 = *(short *)(param_1 + 0x76) * 0xabc;
      if ((2 < *(short *)(iVar14 + 0x12 + DAT_005912a4)) &&
         (sVar10 = *(short *)(iVar14 + 0x9ee + DAT_005912a4), sVar10 < 200)) {
        sVar12 = *(short *)(param_1 + 0x70);
        iVar14 = sVar12 * 0xc948;
        fVar2 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0));
        if ((((byte)(fVar2 < _DAT_00575124 |
                    (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_00575124)) << 10) >> 8)) == 1)
            && (fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)),
               (byte)(fVar2 < _DAT_00575124 |
                     (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_00575124)) << 10) >> 8)) == 1))
           && ((sVar12 < *(short *)(param_1 + 0x86) ||
               ((*(short *)(param_1 + 0x86) < sVar12 &&
                (sVar10 < *(short *)(DAT_005912a4 + 0x9ee +
                                    *(short *)(iVar14 + 0x76 + DAT_005912a0) * 0xabc))))))) {
          sVar10 = FUN_0043b670(param_1 + 0x18,DAT_005912a0 + iVar14 + 0x18);
          local_28 = *(float *)(param_1 + 0x44);
          local_14 = (float)(int)ROUND(local_28);
          local_24 = local_28 - (float)(int)local_14;
          if ((int)local_28 < 0) {
            uVar11 = (ushort)(0 < (int)local_24);
          }
          else {
            uVar11 = -(ushort)(0x80000000 < (uint)local_24);
          }
          sVar12 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),(int)sVar10);
          if (sVar12 < 0x1f) {
            iVar14 = sVar10 + 0xb4;
            local_28 = *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x70) * 0xc948);
            local_14 = (float)(int)ROUND(local_28);
            local_24 = local_28 - (float)(int)local_14;
            if ((int)local_28 < 0) {
              uVar11 = (ushort)(0 < (int)local_24);
            }
            else {
              uVar11 = -(ushort)(0x80000000 < (uint)local_24);
            }
            sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),
                                  (int)(short)((short)iVar14 +
                                              ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >>
                                                      0x28) - (short)(iVar14 >> 0x1f)) * -0x168));
            if (sVar10 < 0x1f) {
              *(undefined2 *)(param_1 + 0xc8ca) = 0x10;
              uVar11 = (short)*(ushort *)(param_1 + 0x86) >> 0x1f;
              if ((*(ushort *)(param_1 + 0x86) & 1 ^ uVar11) == uVar11) {
                local_28 = *(float *)(param_1 + 0x44) + _DAT_00575138;
                local_14 = (float)(int)ROUND(local_28);
                local_24 = local_28 - (float)(int)local_14;
                if ((int)local_28 < 0) {
                  uVar11 = (ushort)(0 < (int)local_24);
                }
                else {
                  uVar11 = -(ushort)(0x80000000 < (uint)local_24);
                }
                *(ushort *)(param_1 + 0x8e) = SUB42(local_14,0) + uVar11;
              }
              else {
                local_28 = *(float *)(param_1 + 0x44) - _DAT_00575138;
                local_14 = (float)(int)ROUND(local_28);
                local_24 = local_28 - (float)(int)local_14;
                if ((int)local_28 < 0) {
                  uVar11 = (ushort)(0 < (int)local_24);
                }
                else {
                  uVar11 = -(ushort)(0x80000000 < (uint)local_24);
                }
                *(ushort *)(param_1 + 0x8e) = SUB42(local_14,0) + uVar11;
              }
              if (*(short *)(param_1 + 0x8e) < 0) {
                *(short *)(param_1 + 0x8e) = *(short *)(param_1 + 0x8e) + 0x168;
              }
              if (0x167 < *(short *)(param_1 + 0x8e)) {
                *(short *)(param_1 + 0x8e) = *(short *)(param_1 + 0x8e) + -0x168;
              }
              if (*(short *)(param_1 + 0x68) < 0) {
                *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + 0x168;
              }
              if (0x167 < *(short *)(param_1 + 0x68)) {
                *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + -0x168;
              }
            }
          }
        }
      }
    }
    else {
      cVar8 = IsInertialess(param_1);
      if (cVar8 == '\0') goto LAB_00409362;
    }
LAB_00409441:
    if (*(char *)(param_1 + 0xbd) != '\0') {
      local_1c = 1.14906e-43;
      iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
      if ((_DAT_00575128 <
           ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0))) &&
         (_DAT_00575128 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0))
         )) {
        sVar10 = FUN_0043b670(param_1 + 0x18,DAT_005912a0 + iVar14 + 0x18);
        local_28 = *(float *)(param_1 + 0x44);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),(int)sVar10);
        if (sVar10 < 0x1f) {
          *(undefined2 *)(param_1 + 0xc8ca) = 0x11;
        }
      }
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 0x10) && (*(short *)(param_1 + 0x70) != -1)) &&
     (cVar7 == '\0')) {
    *(undefined2 *)(param_1 + 0x68) = *(undefined2 *)(param_1 + 0x8e);
    fVar18 = (float10)GetAccel(param_1);
    local_18 = (float)(fVar18 * (float10)_DAT_00575130);
    *(float *)(param_1 + 0x30) = local_18;
    *(undefined4 *)(param_1 + 0x34) = 0;
    iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
    fVar2 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0));
    if (((byte)(fVar2 < _DAT_005750b0 |
               (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1) &&
       (fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)),
       (byte)(fVar2 < _DAT_005750b0 |
             (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1)) {
      FUN_0040ce00(param_1);
    }
    cVar8 = IsInertialess(param_1);
    if (cVar8 == '\0') {
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 * (float10)_DAT_00575120);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),(int)*(short *)(param_1 + 0x8e)
                           );
      local_14 = (float)(int)sVar10;
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        *(undefined2 *)(param_1 + 0xc8ca) = 6;
      }
    }
    else {
      iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
      if ((_DAT_005750b0 <
           ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0))) ||
         (_DAT_005750b0 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0))
         )) {
        *(undefined2 *)(param_1 + 0xc8ca) = 6;
      }
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 0x11) && (*(short *)(param_1 + 0x70) != -1)) &&
     (cVar7 == '\0')) {
    fVar18 = (float10)GetAccel(param_1);
    local_18 = (float)(fVar18 * (float10)_DAT_00575140);
    *(float *)(param_1 + 0x30) = local_18;
    fVar18 = (float10)GetMaxSpeed(param_1);
    local_18 = (float)(fVar18 * (float10)_DAT_00575148);
    *(float *)(param_1 + 0x34) = local_18;
    uVar9 = FUN_0043b670(param_1 + 0x18,*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0 + 0x18);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    sVar10 = *(short *)(param_1 + 0xc906);
    if (0 < sVar10) {
      FUN_00414390(param_1,0);
      *(undefined2 *)(param_1 + 0xc8d4) = *(undefined2 *)(DAT_005912a0 + 0xc8d4 + sVar10 * 0xc948);
    }
    iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
    fVar2 = ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0));
    if (((byte)(fVar2 < _DAT_005750b0 |
               (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1) &&
       (fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)),
       (byte)(fVar2 < _DAT_005750b0 |
             (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8)) == 1)) {
      FUN_0040ce00(param_1);
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 * (float10)_DAT_00575120);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        FUN_0040d470(param_1,0);
      }
    }
    else {
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 * (float10)_DAT_00575120);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        FUN_0040d220(param_1);
      }
    }
    iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
    if (_DAT_005750b0 < ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0)))
    {
LAB_00409d01:
      sVar10 = FUN_004683b0(100);
      if (sVar10 != 0) goto LAB_00409d19;
    }
    else {
      fVar2 = ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0));
      bVar15 = fVar2 < _DAT_005750b0 |
               (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_005750b0)) << 10) >> 8) |
               (byte)((ushort)((ushort)(fVar2 == _DAT_005750b0) << 0xe) >> 8);
      if ((bVar15 != 1) && (bVar15 != 0x40)) goto LAB_00409d01;
    }
    *(undefined2 *)(param_1 + 0xc8ca) = 6;
  }
LAB_00409d19:
  if (((*(short *)(param_1 + 0xc8ca) == 7) && (*(short *)(param_1 + 0x70) != -1)) && (cVar7 == '\0')
     ) {
    sVar10 = *(short *)(param_1 + 0xc906);
    if (0 < sVar10) {
      FUN_00414390(param_1,0);
      *(undefined2 *)(param_1 + 0xc8d4) = *(undefined2 *)(DAT_005912a0 + 0xc8d4 + sVar10 * 0xc948);
    }
    if (*(short *)(param_1 + 0xc8da) == -1) {
      uVar9 = FUN_0043b670(param_1 + 0x18,*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0 + 0x18)
      ;
    }
    else {
      uVar9 = FUN_0043b740(param_1,*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0,
                           (int)*(short *)(param_1 + 0x72),param_1 + 0x18);
    }
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 * (float10)_DAT_00575120);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      FUN_0040d470(param_1,0);
      FUN_0040ce00(param_1);
    }
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 * (float10)_DAT_00575150);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      fVar18 = (float10)GetAccel(param_1);
      *(float *)(param_1 + 0x30) = (float)fVar18;
      *(undefined4 *)(param_1 + 0x34) = 0;
      FUN_0040d220(param_1);
    }
    if (*(char *)(param_1 + 0xbd) != '\0') {
      local_1c = 1.14906e-43;
      iVar14 = *(short *)(param_1 + 0x70) * 0xc948;
      if ((_DAT_00575128 <
           ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0))) &&
         (_DAT_00575128 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0))
         )) {
        sVar10 = FUN_0043b670(param_1 + 0x18,DAT_005912a0 + iVar14 + 0x18);
        local_28 = *(float *)(param_1 + 0x44);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar11),(int)sVar10);
        if (sVar10 < 0x1f) {
          *(undefined2 *)(param_1 + 0xc8ca) = 0x11;
        }
      }
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 0xf) && (*(short *)(param_1 + 0x6c) != -1)) &&
     (cVar7 == '\0')) {
    local_30 = *(float *)(param_1 + 0x20) -
               *(float *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
    local_2c = *(float *)(param_1 + 0x24) -
               *(float *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
    if (((float)_DAT_00575158 <= ABS(local_30)) || ((float)_DAT_00575158 <= ABS(local_2c))) {
      cVar8 = IsInertialess(param_1);
      if (cVar8 == '\0') {
        local_50._4_4_ = 0.0;
        local_50._0_4_ = 0.0;
        local_38 = local_30 * (float)_DAT_00575010;
        local_34 = local_2c * (float)_DAT_00575010;
        local_18 = local_34;
        sVar10 = FUN_0043b670(&local_50,&local_38);
        iVar14 = sVar10 + 0xb4;
        *(short *)(param_1 + 0x68) =
             (short)iVar14 +
             ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >> 0x28) - (short)(iVar14 >> 0x1f))
             * -0x168;
        fVar18 = (float10)FUN_00463e70(param_1);
        local_18 = (float)(fVar18 + (float10)_DAT_00575018);
        local_28 = *(float *)(param_1 + 0x44);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),
                              (int)(short)(SUB42(local_14,0) + uVar11));
        uVar16 = (int)sVar10 >> 0x1f;
        local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
        if ((byte)((float)(int)local_14 < local_18 |
                  (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
            == 1) {
          fVar18 = (float10)GetAccel(param_1);
          *(float *)(param_1 + 0x30) = (float)fVar18;
          *(undefined4 *)(param_1 + 0x34) = 0;
        }
        fVar2 = ABS(local_30);
        fVar3 = (float)_DAT_00575118;
        bVar15 = fVar2 < fVar3 | (byte)((ushort)((ushort)(NAN(fVar2) || NAN(fVar3)) << 10) >> 8) |
                 (byte)((ushort)((ushort)(fVar2 == fVar3) << 0xe) >> 8);
        if (((bVar15 == 1) || (bVar15 == 0x40)) || (ABS(local_2c) <= (float)_DAT_00575118)) {
          local_30 = local_30 * (float)_DAT_005750f0;
          local_2c = local_2c * (float)_DAT_005750f0;
          *(float *)(param_1 + 0x20) =
               local_30 + *(float *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
          *(float *)(param_1 + 0x24) =
               local_2c + *(float *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
          local_18 = local_2c;
          local_50 = CONCAT44(local_50._4_4_,(float)local_50);
        }
      }
      else {
        *(undefined4 *)(param_1 + 0x30) = 0;
        *(undefined4 *)(param_1 + 0x34) = 0;
        if ((float)_DAT_00575008 < *(float *)(param_1 + 0x48)) {
          fVar18 = (float10)GetAccel(param_1);
          local_18 = (float)((float10)*(float *)(param_1 + 0x48) - fVar18 * (float10)_DAT_00735448);
          *(float *)(param_1 + 0x48) = local_18;
          if ((byte)(*(float *)(param_1 + 0x48) < (float)_DAT_00575008 |
                    (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x48)) ||
                                            NAN((float)_DAT_00575008)) << 10) >> 8)) == 1) {
            *(undefined4 *)(param_1 + 0x48) = 0;
          }
        }
      }
    }
    else {
      local_28 = *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x6c) * 0xc948);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      *(ushort *)(param_1 + 0x68) = SUB42(local_14,0) + uVar11;
      *(undefined4 *)(param_1 + 0x20) =
           *(undefined4 *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
      *(undefined4 *)(param_1 + 0x24) =
           *(undefined4 *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
      local_50._0_4_ =
           ABS(*(float *)(param_1 + 0x18) -
               *(float *)(DAT_005912a0 + 0x18 + *(short *)(param_1 + 0x6c) * 0xc948));
      local_50._4_4_ =
           ABS(*(float *)(param_1 + 0x1c) -
               *(float *)(DAT_005912a0 + 0x1c + *(short *)(param_1 + 0x6c) * 0xc948));
      if ((_DAT_00575120 < (float)local_50) || (_DAT_00575120 < local_50._4_4_)) {
        *(undefined4 *)(param_1 + 0x20) =
             *(undefined4 *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
        *(undefined4 *)(param_1 + 0x24) =
             *(undefined4 *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
        *(undefined4 *)(param_1 + 0x48) = 0;
        local_50._0_4_ = *(float *)(param_1 + 0x18);
        local_50._4_4_ = *(float *)(param_1 + 0x1c);
        local_18 = (float)_DAT_00735448;
        local_38 = *(float *)(DAT_005912a0 + 0x18 + *(short *)(param_1 + 0x6c) * 0xc948);
        local_34 = *(float *)(DAT_005912a0 + 0x1c + *(short *)(param_1 + 0x6c) * 0xc948);
        sVar10 = FUN_0043b670(&local_50,&local_38,local_18,param_1 + 0x18);
        FUN_0043b4a0((int)sVar10);
        local_50 = CONCAT44(local_50._4_4_,(float)local_50);
      }
      else {
        fVar2 = *(float *)(param_1 + 0x4c);
        if ((_DAT_0057501c < fVar2) || (fVar2 <= _DAT_00575000)) {
          local_50 = CONCAT44(local_50._4_4_,(float)local_50);
          if ((fVar2 <= _DAT_00575000) &&
             (local_50 = CONCAT44(local_50._4_4_,(float)local_50),
             *(short *)(param_1 + 0xc8c8) != 0xe)) {
            *(undefined1 *)(DAT_005912a0 + 0xb9 + *(short *)(param_1 + 0x6c) * 0xc948) = 1;
            sVar10 = FUN_004683b0(0x50);
            local_14 = (float)(sVar10 + 100);
            *(float *)(param_1 + 0x4c) = (float)(int)local_14;
            *(undefined4 *)(param_1 + 0x20) =
                 *(undefined4 *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
            *(undefined4 *)(param_1 + 0x24) =
                 *(undefined4 *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
            local_50 = CONCAT44(local_50._4_4_,(float)local_50);
          }
        }
        else if (*(short *)(param_1 + 0xc8c8) == 0xf) {
          *(undefined1 *)(DAT_005912a0 + 0xb9 + *(short *)(param_1 + 0x6c) * 0xc948) = 0;
          cVar8 = FUN_004687b0(*(short *)(param_1 + 0x6c) * 0xc948 + DAT_005912a0);
          while (cVar8 != '\0') {
            *(float *)(DAT_005912a0 + 0x58 + *(short *)(param_1 + 0x6c) * 0xc948) =
                 *(float *)(DAT_005912a0 + 0x58 + *(short *)(param_1 + 0x6c) * 0xc948) +
                 _DAT_00575018;
            cVar8 = FUN_004687b0(*(short *)(param_1 + 0x6c) * 0xc948 + DAT_005912a0);
          }
          if (*(short *)(param_1 + 0x6c) == 0) {
            FUN_004d64f0(DAT_00591564,1,DAT_007353f2);
            FUN_004d6030(local_150,*(short *)(param_1 + 0x76) * 0xabc + DAT_005912a4 + 0x6c,0x3e);
            FUN_0046d250(local_150);
            FUN_004d6070(local_150,&DAT_0056b000);
            FUN_004cd1a0(local_150,0x7d2,0x180);
            FUN_004d6070(local_150,&DAT_0056b004);
            FUN_004d6030(local_260,&DAT_00599acc,0x3e);
            FUN_0046d250(local_260);
            FUN_004d6070(local_150,local_260);
            FUN_004d6070(local_150,&DAT_0056b00c);
            FUN_0046d380(local_150);
            FUN_0047e2d0(local_150,0xf0,0,0xc,&DAT_00733b44,0,0);
            DAT_00596d21 = 1;
            DAT_00596d24 = 1;
          }
          *(undefined4 *)(param_1 + 0x4c) = 0x42c80000;
          *(undefined2 *)(param_1 + 0xc8c8) = 0xe;
          *(undefined2 *)(param_1 + 0x8c) = 0xffff;
          *(undefined2 *)(param_1 + 0xc8ca) = 0;
          *(undefined2 *)(param_1 + 0x70) = 0xffff;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          local_50 = CONCAT44(local_50._4_4_,(float)local_50);
        }
        else {
          local_50 = CONCAT44(local_50._4_4_,(float)local_50);
          if (*(short *)(param_1 + 0xc8c8) == 0xd) {
            *(undefined4 *)(param_1 + 0x4c) = 0x42c80000;
            *(undefined2 *)(param_1 + 0xc8c8) = 0xe;
            *(undefined2 *)(param_1 + 0xc8ca) = 0;
            *(undefined2 *)(param_1 + 0x8c) = 0xffff;
            FUN_00412550(param_1,*(short *)(param_1 + 0x6c) * 0xc948 + DAT_005912a0);
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            *(undefined2 *)(param_1 + 0x6c) = 0xffff;
            local_50 = CONCAT44(local_50._4_4_,(float)local_50);
          }
        }
      }
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 0xe) && (*(short *)(param_1 + 0x70) != -1)) &&
     (cVar7 == '\0')) {
    if (((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x20))) ||
       ((float)_DAT_00575080 <= ABS(*(float *)(param_1 + 0x24)))) {
      cVar8 = IsInertialess(param_1);
      if (cVar8 == '\0') {
        local_50._4_4_ = 0.0;
        local_50._0_4_ = 0.0;
        local_38 = *(float *)(param_1 + 0x20) * (float)_DAT_00575010;
        local_34 = *(float *)(param_1 + 0x24) * (float)_DAT_00575010;
        local_18 = local_34;
        if (*(short *)(param_1 + 0xc8da) == -1) {
          sVar10 = FUN_0043b670(&local_50,&local_38);
          iVar14 = sVar10 + 0xb4;
          *(short *)(param_1 + 0x68) =
               (short)iVar14 +
               ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >> 0x28) -
               (short)(iVar14 >> 0x1f)) * -0x168;
        }
        else {
          uVar9 = FUN_0043b740(param_1,*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0,
                               (int)*(short *)(param_1 + 0xc8da),param_1 + 0x18);
          *(undefined2 *)(param_1 + 0x68) = uVar9;
        }
        fVar18 = (float10)FUN_00463e70(param_1);
        local_18 = (float)(fVar18 + (float10)_DAT_00575018);
        local_28 = *(float *)(param_1 + 0x44);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),
                              (int)(short)(SUB42(local_14,0) + uVar11));
        uVar16 = (int)sVar10 >> 0x1f;
        local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
        if ((byte)((float)(int)local_14 < local_18 |
                  (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
            == 1) {
          fVar18 = (float10)GetAccel(param_1);
          *(float *)(param_1 + 0x30) = (float)fVar18;
        }
      }
      else {
        fVar18 = (float10)GetAccel(param_1);
        *(float *)(param_1 + 0x30) = (float)-fVar18;
      }
    }
    else {
      *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) * (float)_DAT_005750f0;
      local_18 = *(float *)(param_1 + 0x24) * (float)_DAT_005750f0;
      *(float *)(param_1 + 0x24) = local_18;
      uVar9 = FUN_0043b670(param_1 + 0x18,*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0 + 0x18)
      ;
      *(undefined2 *)(param_1 + 0x68) = uVar9;
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 * (float10)_DAT_00575120);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        FUN_0040d470(param_1,0);
        FUN_0040d220(param_1);
      }
      FUN_0040ce00(param_1);
    }
    FUN_0040d9a0(param_1);
  }
  if (((*(short *)(param_1 + 0xc8ca) == 0xb) &&
      ((*(short *)(param_1 + 0x70) != -1 || (*(short *)(param_1 + 0x6c) != -1)))) && (cVar7 == '\0')
     ) {
    sVar10 = *(short *)(param_1 + 0xc906);
    if (0 < sVar10) {
      FUN_00414390(param_1,0);
      *(undefined2 *)(param_1 + 0xc8d4) = *(undefined2 *)(DAT_005912a0 + 0xc8d4 + sVar10 * 0xc948);
    }
    fVar2 = (float)(uint)*(ushort *)(param_1 + 0x70);
    if (((short)*(ushort *)(param_1 + 0x70) < 0) &&
       (fVar2 = local_1c, -1 < (short)*(ushort *)(param_1 + 0x6c))) {
      fVar2 = (float)(uint)*(ushort *)(param_1 + 0x6c);
    }
    local_1c = fVar2;
    iVar14 = local_1c._0_2_ * 0xc948;
    sVar10 = FUN_0043b670(param_1 + 0x18,DAT_005912a0 + iVar14 + 0x18);
    if ((_DAT_00575160 < ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0)))
       || (_DAT_00575160 <
           ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0)))) {
      *(short *)(param_1 + 0x68) = sVar10;
    }
    else {
      local_50._4_4_ = 0.0;
      local_50._0_4_ = 0.0;
      local_38 = *(float *)(param_1 + 0x20) * (float)_DAT_00575010;
      local_34 = *(float *)(param_1 + 0x24) * (float)_DAT_00575010;
      local_18 = local_34;
      sVar12 = FUN_0043b670(&local_50,&local_38);
      uVar16 = (int)sVar12 - (int)sVar10 >> 0x1f;
      if (0xf < (int)(((int)sVar12 - (int)sVar10 ^ uVar16) - uVar16)) {
        local_44 = 0.0;
        local_48 = 0.0;
        fVar18 = (float10)GetMaxSpeed(param_1,&local_48);
        FUN_0043b4a0((int)sVar10,(float)fVar18);
        local_30 = local_48 - *(float *)(param_1 + 0x20);
        local_2c = local_44 - *(float *)(param_1 + 0x24);
        if (((float)_DAT_00575080 < ABS(local_30)) || ((float)_DAT_00575080 < ABS(local_2c))) {
          uVar9 = FUN_0043b670(&local_50,&local_30);
          *(undefined2 *)(param_1 + 0x68) = uVar9;
        }
      }
    }
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_00575018);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      fVar18 = (float10)GetAccel(param_1);
      *(float *)(param_1 + 0x30) = (float)fVar18;
      if ((_DAT_0057501c <
           ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0))) ||
         (_DAT_0057501c < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0))
         )) {
        *(undefined4 *)(param_1 + 0x34) = 0;
      }
      else {
        fVar18 = (float10)GetMaxSpeed(param_1);
        local_18 = (float)(fVar18 * (float10)_DAT_00575038);
        *(float *)(param_1 + 0x34) = local_18;
      }
    }
    FUN_00411540(param_1);
  }
  if (*(short *)(param_1 + 0xc8ca) == 9) {
    uVar11 = *(ushort *)(param_1 + 0x70);
    if (((uVar11 != 0xffff) || (*(short *)(param_1 + 0x6c) != -1)) && (cVar7 == '\0')) {
      fVar2 = (float)(uint)uVar11;
      if (((short)uVar11 < 0) && (fVar2 = local_1c, -1 < (short)*(ushort *)(param_1 + 0x6c))) {
        fVar2 = (float)(uint)*(ushort *)(param_1 + 0x6c);
      }
      local_1c = fVar2;
      iVar14 = local_1c._0_2_ * 0xc948;
      sVar10 = FUN_0043b670(param_1 + 0x18,DAT_005912a0 + iVar14 + 0x18);
      if ((_DAT_00575160 <
           ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar14 + 0x18 + DAT_005912a0))) ||
         (_DAT_00575160 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar14 + 0x1c + DAT_005912a0))
         )) {
        *(short *)(param_1 + 0x68) = sVar10;
      }
      else {
        local_50._4_4_ = 0.0;
        local_50._0_4_ = 0.0;
        local_38 = *(float *)(param_1 + 0x20) * (float)_DAT_00575010;
        local_34 = *(float *)(param_1 + 0x24) * (float)_DAT_00575010;
        local_18 = local_34;
        sVar12 = FUN_0043b670(&local_50,&local_38);
        uVar16 = (int)sVar12 - (int)sVar10 >> 0x1f;
        if (0xf < (int)(((int)sVar12 - (int)sVar10 ^ uVar16) - uVar16)) {
          local_44 = 0.0;
          local_48 = 0.0;
          fVar18 = (float10)GetMaxSpeed(param_1,&local_48);
          FUN_0043b4a0((int)sVar10,(float)fVar18);
          local_30 = local_48 - *(float *)(param_1 + 0x20);
          local_2c = local_44 - *(float *)(param_1 + 0x24);
          if (((float)_DAT_00575080 < ABS(local_30)) || ((float)_DAT_00575080 < ABS(local_2c))) {
            uVar9 = FUN_0043b670(&local_50,&local_30);
            *(undefined2 *)(param_1 + 0x68) = uVar9;
          }
        }
      }
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 + (float10)_DAT_00575018);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        fVar18 = (float10)GetAccel(param_1);
        *(float *)(param_1 + 0x30) = (float)fVar18;
        *(undefined4 *)(param_1 + 0x34) = 0;
      }
      FUN_00411540(param_1);
    }
  }
  if (((*(short *)(param_1 + 0xc8ca) == 0xc) && (*(short *)(param_1 + 0x6c) != -1)) &&
     (cVar7 == '\0')) {
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
    local_30 = *(float *)(param_1 + 0x20) -
               *(float *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
    local_2c = *(float *)(param_1 + 0x24) -
               *(float *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
    cVar8 = IsInertialess(param_1);
    if ((cVar8 != '\0') ||
       ((ABS(local_30) < (float)_DAT_00575158 && (ABS(local_2c) < (float)_DAT_00575158)))) {
      *(undefined4 *)(param_1 + 0x20) =
           *(undefined4 *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
      *(undefined4 *)(param_1 + 0x24) =
           *(undefined4 *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
      fVar2 = *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x6c) * 0xc948);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar11 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar5 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar5),
                            (int)(short)((short)(int)ROUND(fVar2) + uVar11));
      uVar16 = (int)sVar10 >> 0x1f;
      local_1c = (float)(((int)sVar10 ^ uVar16) - uVar16);
      sVar10 = 0x19;
      if (_DAT_00575000 < *(float *)(param_1 + 0x40)) {
        fVar2 = 25.0 / *(float *)(param_1 + 0x40);
        fVar3 = fVar2 - (float)(int)ROUND(fVar2);
        sVar10 = (short)(int)ROUND(fVar2);
        if ((int)fVar2 < 0) {
          sVar10 = sVar10 + (ushort)(0 < (int)fVar3);
        }
        else {
          sVar10 = sVar10 - (ushort)(0x80000000 < (uint)fVar3);
        }
      }
      if ((local_1c._0_2_ < 1) || (sVar10 <= local_1c._0_2_)) {
        local_28 = *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x6c) * 0xc948);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        *(ushort *)(param_1 + 0x68) = SUB42(local_14,0) + uVar11;
      }
      else {
        fVar2 = *(float *)(param_1 + 0x44);
        fVar3 = fVar2 - (float)(int)ROUND(fVar2);
        if ((int)fVar2 < 0) {
          uVar11 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        *(ushort *)(param_1 + 0x68) = (short)(int)ROUND(fVar2) + uVar11;
        local_28 = *(float *)(param_1 + 0x44) -
                   *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x6c) * 0xc948);
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = SUB42(local_14,0) + uVar11;
        if (0x167 < sVar10) {
          sVar10 = sVar10 + -0x168;
        }
        if (sVar10 < 0) {
          sVar10 = sVar10 + 0x168;
        }
        if (sVar10 < 0xb5) {
          *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + -1;
        }
        else {
          *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + 1;
        }
        if (0x167 < *(short *)(param_1 + 0x68)) {
          *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + -0x168;
        }
        if (*(short *)(param_1 + 0x68) < 0) {
          *(short *)(param_1 + 0x68) = *(short *)(param_1 + 0x68) + 0x168;
        }
      }
      if ((*(short *)(param_1 + 0xc8c8) == 7) && (*(short *)(param_1 + 0x6c) != -1)) {
        fVar18 = (float10)GetAccel(param_1);
        local_18 = (float)(fVar18 * (float10)_DAT_00575170 * (float10)_DAT_00735448);
        iVar14 = *(short *)(param_1 + 0x6c) * 0xc948 + DAT_005912a0;
        local_40 = *(float *)(iVar14 + 0x18);
        local_3c = *(float *)(iVar14 + 0x1c);
        local_28 = *(float *)(DAT_005912a0 + 0x44 + *(short *)(param_1 + 0x6c) * 0xc948) +
                   _DAT_00575138;
        local_14 = (float)(int)ROUND(local_28);
        local_24 = local_28 - (float)(int)local_14;
        if ((int)local_28 < 0) {
          uVar11 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar11 = -(ushort)(0x80000000 < (uint)local_24);
        }
        sVar10 = SUB42(local_14,0) + uVar11;
        FUN_0043b4a0((int)(short)(sVar10 + ((short)((ulonglong)((longlong)(int)sVar10 * 0xb60b60b7)
                                                   >> 0x28) - (sVar10 >> 0xf)) * -0x168),
                     DAT_00575178,&local_40);
        if (*(float *)(param_1 + 0x18) <= local_40 - local_18) {
          *(float *)(param_1 + 0x18) = *(float *)(param_1 + 0x18) + local_18;
        }
        else if (local_40 + local_18 <= *(float *)(param_1 + 0x18)) {
          *(float *)(param_1 + 0x18) = *(float *)(param_1 + 0x18) - local_18;
        }
        if (*(float *)(param_1 + 0x1c) <= local_3c - local_18) {
          *(float *)(param_1 + 0x1c) = *(float *)(param_1 + 0x1c) + local_18;
        }
        else if (local_3c + local_18 <= *(float *)(param_1 + 0x1c)) {
          *(float *)(param_1 + 0x1c) = *(float *)(param_1 + 0x1c) - local_18;
        }
      }
      else {
        FUN_00414390(param_1,0);
      }
      *(undefined2 *)(param_1 + 0xc8d4) =
           *(undefined2 *)(DAT_005912a0 + 0xc8d4 + *(short *)(param_1 + 0x6c) * 0xc948);
    }
    else {
      local_50._4_4_ = 0.0;
      local_50._0_4_ = 0.0;
      local_38 = local_30 * (float)_DAT_00575010;
      local_34 = local_2c * (float)_DAT_00575010;
      local_18 = local_34;
      sVar10 = FUN_0043b670(&local_50,&local_38);
      iVar14 = sVar10 + 0xb4;
      *(short *)(param_1 + 0x68) =
           (short)iVar14 +
           ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >> 0x28) - (short)(iVar14 >> 0x1f)) *
           -0x168;
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 + (float10)_DAT_00575018);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        fVar18 = (float10)GetAccel(param_1);
        local_18 = (float)(fVar18 * (float10)_DAT_00575168);
        *(float *)(param_1 + 0x30) = local_18;
        *(undefined4 *)(param_1 + 0x34) = 0;
      }
      fVar2 = ABS(local_30);
      fVar3 = (float)_DAT_00575118;
      bVar15 = fVar2 < fVar3 | (byte)((ushort)((ushort)(NAN(fVar2) || NAN(fVar3)) << 10) >> 8) |
               (byte)((ushort)((ushort)(fVar2 == fVar3) << 0xe) >> 8);
      if (((bVar15 == 1) || (bVar15 == 0x40)) || (ABS(local_2c) <= (float)_DAT_00575118)) {
        local_30 = local_30 * (float)_DAT_005750f0;
        local_2c = local_2c * (float)_DAT_005750f0;
        *(float *)(param_1 + 0x20) =
             local_30 + *(float *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x6c) * 0xc948);
        *(float *)(param_1 + 0x24) =
             local_2c + *(float *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x6c) * 0xc948);
        local_18 = local_2c;
        local_50 = CONCAT44(local_50._4_4_,(float)local_50);
      }
    }
    *(undefined2 *)(param_1 + 0xc8ca) = 0xc;
    FUN_00411540(param_1);
  }
  if (*(short *)(param_1 + 0xc8ca) == 8) {
    if (*(short *)(param_1 + 0x6c) != -1) {
      cVar8 = FUN_004688e0(param_1);
      if (cVar8 == '\0') {
        cVar8 = FUN_004687b0(param_1);
        if (cVar8 == '\0') {
          iVar14 = *(short *)(param_1 + 0x6c) * 0xc948;
          if ((*(char *)(iVar14 + 0xb8 + DAT_005912a0) == '\0') ||
             (*(short *)(param_1 + 0x74) != *(short *)(iVar14 + 0x74 + DAT_005912a0))) {
            *(undefined2 *)(param_1 + 0x88) =
                 *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc);
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
          }
          else {
            if (cVar7 == '\0') {
              uVar9 = FUN_0043b670(param_1 + 0x18,DAT_005912a0 + iVar14 + 0x18);
              *(undefined2 *)(param_1 + 0x68) = uVar9;
              fVar18 = (float10)FUN_00463e70(param_1);
              local_18 = (float)(fVar18 + (float10)_DAT_00575018);
              local_28 = *(float *)(param_1 + 0x44);
              local_14 = (float)(int)ROUND(local_28);
              local_24 = local_28 - (float)(int)local_14;
              if ((int)local_28 < 0) {
                uVar11 = (ushort)(0 < (int)local_24);
              }
              else {
                uVar11 = -(ushort)(0x80000000 < (uint)local_24);
              }
              sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),
                                    (int)(short)(SUB42(local_14,0) + uVar11));
              uVar16 = (int)sVar10 >> 0x1f;
              local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
              if ((byte)((float)(int)local_14 < local_18 |
                        (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10)
                              >> 8)) == 1) {
                fVar18 = (float10)GetAccel(param_1);
                *(float *)(param_1 + 0x30) = (float)fVar18;
                *(undefined4 *)(param_1 + 0x34) = 0;
              }
            }
            sVar10 = FUN_004624c0((int)*(short *)(DAT_005912a0 + 0x76 +
                                                 *(short *)(param_1 + 0x6c) * 0xc948));
            iVar14 = *(short *)(param_1 + 0x6c) * 0xc948;
            if (((float)(int)sVar10 <
                 ABS(*(float *)(iVar14 + 0x18 + DAT_005912a0) - *(float *)(param_1 + 0x18))) ||
               (local_14 = (float)(int)sVar10,
               (float)(int)local_14 <
               ABS(*(float *)(iVar14 + 0x1c + DAT_005912a0) - *(float *)(param_1 + 0x1c)))) {
              local_14 = (float)(int)sVar10;
              fVar18 = (float10)GetAccel(param_1);
              local_14 = (float)(fVar18 * (float10)_DAT_00575170 * (float10)_DAT_00735448);
              iVar14 = *(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0;
              local_40 = *(float *)(iVar14 + 0x18);
              local_3c = *(float *)(iVar14 + 0x1c);
              local_18 = *(float *)(param_1 + 0x18);
              if (local_18 <= local_40 - local_14) {
                *(float *)(param_1 + 0x18) = *(float *)(param_1 + 0x18) + local_14;
              }
              else if (local_40 + local_14 <= local_18) {
                *(float *)(param_1 + 0x18) = *(float *)(param_1 + 0x18) - local_14;
              }
              if (*(float *)(param_1 + 0x1c) <= local_3c - local_14) {
                *(float *)(param_1 + 0x1c) = *(float *)(param_1 + 0x1c) + local_14;
              }
              else if (local_3c + local_14 <= *(float *)(param_1 + 0x1c)) {
                *(float *)(param_1 + 0x1c) = *(float *)(param_1 + 0x1c) - local_14;
              }
              *(float *)(param_1 + 0x34) = *(float *)(param_1 + 0x34) - local_14;
            }
            else {
              if (*(short *)(param_1 + 0x86) == 0) {
                cVar7 = FUN_004694a0((int)*(short *)(param_1 + 0x76),0xffffffff,0xffffffff);
                if (cVar7 == '\0') {
                  bVar6 = false;
                }
                else {
                  bVar6 = true;
                }
              }
              else {
                bVar6 = true;
              }
              if (bVar6) {
                FUN_00415ea0(param_1);
              }
              else {
                *(undefined2 *)(param_1 + 0xc8c8) = 0xc;
                *(undefined2 *)(param_1 + 0xc8ca) = 0;
                *(undefined2 *)(param_1 + 0x70) = 0xffff;
                *(undefined2 *)(param_1 + 0x6c) = 0xffff;
              }
            }
          }
          goto LAB_0040bdeb;
        }
      }
    }
    *(undefined2 *)(param_1 + 0xc8c8) = 0;
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
  }
LAB_0040bdeb:
  if (*(short *)(param_1 + 0xc8ca) == 10) {
    if ((float)_DAT_00575008 <= *(float *)(param_1 + 0x34)) {
      *(undefined4 *)(param_1 + 0x34) = 0xc2480000;
    }
    *(undefined4 *)(param_1 + 0x30) = 0xbf951eb8;
  }
  if (*(short *)(param_1 + 0xc8ca) == 0x13) {
    uVar9 = FUN_0043b670(param_1 + 0x18,DAT_005912d8 + 4);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_005750d4);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      fVar18 = (float10)GetAccel(param_1);
      *(float *)(param_1 + 0x30) = (float)fVar18;
    }
  }
  if (*(short *)(param_1 + 0xc8ca) != 0x14) goto LAB_0040be2c;
  fVar18 = (float10)GetAccel(param_1);
  local_1c = (float)(fVar18 * (float10)_DAT_00575130 * (float10)_DAT_00735448);
  local_14 = *(float *)(DAT_005912d8 + 0xc);
  local_18 = *(float *)(param_1 + 0x20);
  if (local_18 < local_14 + local_1c) {
    if (local_14 - local_1c < local_18) {
      *(float *)(param_1 + 0x20) = local_14;
    }
    else {
      *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) + local_1c;
    }
  }
  else {
    *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) - local_1c;
  }
  fVar2 = *(float *)(DAT_005912d8 + 0x10);
  if (*(float *)(param_1 + 0x24) < fVar2 + local_1c) {
    if (fVar2 - local_1c < *(float *)(param_1 + 0x24)) {
      *(float *)(param_1 + 0x24) = fVar2;
    }
    else {
      *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) + local_1c;
    }
  }
  else {
    *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) - local_1c;
  }
  fVar2 = *(float *)(param_1 + 0x18);
  fVar3 = *(float *)(DAT_005912d8 + 4) + _DAT_0057517c;
  if ((byte)(fVar3 < fVar2 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) == 1)
  {
    *(float *)(param_1 + 0x18) = *(float *)(param_1 + 0x18) - local_1c;
  }
  else if (fVar2 < *(float *)(DAT_005912d8 + 4) - _DAT_0057517c) {
    *(float *)(param_1 + 0x18) = *(float *)(param_1 + 0x18) + local_1c;
  }
  fVar2 = *(float *)(param_1 + 0x1c);
  fVar3 = *(float *)(DAT_005912d8 + 8) + _DAT_0057517c;
  if ((byte)(fVar3 < fVar2 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) == 1)
  {
    *(float *)(param_1 + 0x1c) = *(float *)(param_1 + 0x1c) - local_1c;
  }
  else if (fVar2 < *(float *)(DAT_005912d8 + 8) - _DAT_0057517c) {
    *(float *)(param_1 + 0x1c) = *(float *)(param_1 + 0x1c) + local_1c;
  }
  fVar2 = *(float *)(DAT_005912d8 + 4);
  fVar3 = *(float *)(param_1 + 0x18);
  if ((fVar3 <= fVar2) || (fVar2 + _DAT_00575180 <= fVar3)) {
    if (((byte)(fVar3 < fVar2 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) ==
         1) && ((byte)(fVar2 - _DAT_00575180 < fVar3 |
                      (byte)((ushort)((ushort)(NAN(fVar2 - _DAT_00575180) || NAN(fVar3)) << 10) >> 8
                            )) == 1)) {
      fVar2 = *(float *)(param_1 + 0x18) - local_1c;
      goto LAB_0040c1c3;
    }
  }
  else {
    fVar2 = *(float *)(param_1 + 0x18) + local_1c;
LAB_0040c1c3:
    *(float *)(param_1 + 0x18) = fVar2;
  }
  fVar2 = *(float *)(DAT_005912d8 + 8);
  fVar3 = *(float *)(param_1 + 0x1c);
  if ((fVar3 <= fVar2) || (fVar2 + _DAT_00575180 <= fVar3)) {
    if (((byte)(fVar3 < fVar2 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) ==
         1) && ((byte)(fVar2 - _DAT_00575180 < fVar3 |
                      (byte)((ushort)((ushort)(NAN(fVar2 - _DAT_00575180) || NAN(fVar3)) << 10) >> 8
                            )) == 1)) {
      fVar2 = *(float *)(param_1 + 0x1c) - local_1c;
      goto LAB_0040c22c;
    }
  }
  else {
    fVar2 = *(float *)(param_1 + 0x1c) + local_1c;
LAB_0040c22c:
    *(float *)(param_1 + 0x1c) = fVar2;
  }
  uVar9 = FUN_0043b8c0(param_1,DAT_005912d8 + 4,DAT_005912d8 + 0xc,(int)*(short *)(param_1 + 0x72),
                       param_1 + 0x18);
  *(undefined2 *)(param_1 + 0x68) = uVar9;
  fVar18 = (float10)FUN_00463e70(param_1);
  local_18 = (float)(fVar18 + (float10)_DAT_005750a0);
  local_28 = *(float *)(param_1 + 0x44);
  local_14 = (float)(int)ROUND(local_28);
  local_24 = local_28 - (float)(int)local_14;
  if ((int)local_28 < 0) {
    uVar11 = (ushort)(0 < (int)local_24);
  }
  else {
    uVar11 = -(ushort)(0x80000000 < (uint)local_24);
  }
  sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
  uVar16 = (int)sVar10 >> 0x1f;
  local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
  if ((byte)((float)(int)local_14 < local_18 |
            (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) == 1)
  {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    FUN_0040d7e0(param_1);
  }
LAB_0040be2c:
  if (*(short *)(param_1 + 0xc8ca) == 0x15) {
    iVar14 = 0;
    local_158._0_2_ = -1;
    local_158._2_2_ = 0xffff;
    local_18 = 0.0;
    iVar17 = 0;
    do {
      if ((_DAT_00575000 < *(float *)(DAT_005914a8 + 0x14 + iVar17)) &&
         (*(char *)(DAT_005914a8 + 0x24 + iVar17) != '\0')) {
        fVar18 = (float10)FUN_0043b710(param_1 + 0x18,iVar17 + 4 + DAT_005914a8);
        local_14 = (float)(int)ROUND(fVar18);
        local_28 = (float)fVar18;
        local_24 = (float)(fVar18 - (float10)(int)local_14);
        if ((int)local_28 < 0) {
          uVar16 = (uint)(0 < (int)local_24);
        }
        else {
          uVar16 = -(uint)(0x80000000 < (uint)local_24);
        }
        if (((int)((int)local_14 + uVar16) < (int)local_18) || ((short)local_158 == -1)) {
          local_158._0_2_ = (short)iVar14;
          local_158._2_2_ = (undefined2)((uint)iVar14 >> 0x10);
          local_18 = (float)((int)local_14 + uVar16);
        }
      }
      iVar14 = iVar14 + 1;
      iVar17 = iVar17 + 0x28;
    } while ((short)iVar14 < 0x40);
    if ((short)local_158 == -1) {
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
    }
    else {
      uVar9 = FUN_0043b670(param_1 + 0x18,(short)local_158 * 0x28 + DAT_005914a8 + 4);
      *(undefined2 *)(param_1 + 0x68) = uVar9;
      fVar18 = (float10)FUN_00463e70(param_1);
      local_18 = (float)(fVar18 + (float10)_DAT_005750d4);
      local_28 = *(float *)(param_1 + 0x44);
      local_14 = (float)(int)ROUND(local_28);
      local_24 = local_28 - (float)(int)local_14;
      if ((int)local_28 < 0) {
        uVar11 = (ushort)(0 < (int)local_24);
      }
      else {
        uVar11 = -(ushort)(0x80000000 < (uint)local_24);
      }
      sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11)
                           );
      uVar16 = (int)sVar10 >> 0x1f;
      local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
      if ((byte)((float)(int)local_14 < local_18 |
                (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8))
          == 1) {
        fVar18 = (float10)GetAccel(param_1);
        *(float *)(param_1 + 0x30) = (float)fVar18;
      }
      else {
        fVar18 = (float10)GetAccel(param_1);
        local_1c = (float)(fVar18 * (float10)_DAT_00575118 * (float10)_DAT_00735448);
        if (local_1c <= *(float *)(param_1 + 0x20)) {
          *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) - local_1c;
        }
        else if (-local_1c < *(float *)(param_1 + 0x20)) {
          *(undefined4 *)(param_1 + 0x20) = 0;
        }
        else {
          *(float *)(param_1 + 0x20) = *(float *)(param_1 + 0x20) + local_1c;
        }
        local_18 = local_1c;
        if (local_1c <= *(float *)(param_1 + 0x24)) {
          *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) - local_1c;
        }
        else if (-local_1c < *(float *)(param_1 + 0x24)) {
          *(undefined4 *)(param_1 + 0x24) = 0;
        }
        else {
          *(float *)(param_1 + 0x24) = *(float *)(param_1 + 0x24) + local_1c;
        }
      }
    }
  }
  if (*(short *)(param_1 + 0xc8ca) == 0x16) {
    local_50._0_4_ = (float)(int)*(short *)(DAT_005912a8 + 4 + *(short *)(param_1 + 0x6c) * 0x498);
    local_14 = (float)(int)*(short *)(DAT_005912a8 + 6 + *(short *)(param_1 + 0x6c) * 0x498);
    local_50._4_4_ = (float)(int)local_14;
    uVar9 = FUN_0043b670(param_1 + 0x18,&local_50);
    *(undefined2 *)(param_1 + 0x68) = uVar9;
    fVar18 = (float10)FUN_00463e70(param_1);
    local_18 = (float)(fVar18 + (float10)_DAT_005750d4);
    local_28 = *(float *)(param_1 + 0x44);
    local_14 = (float)(int)ROUND(local_28);
    local_24 = local_28 - (float)(int)local_14;
    if ((int)local_28 < 0) {
      uVar11 = (ushort)(0 < (int)local_24);
    }
    else {
      uVar11 = -(ushort)(0x80000000 < (uint)local_24);
    }
    sVar10 = FUN_0046b210((int)*(short *)(param_1 + 0x68),(int)(short)(SUB42(local_14,0) + uVar11));
    uVar16 = (int)sVar10 >> 0x1f;
    local_14 = (float)(((int)sVar10 ^ uVar16) - uVar16);
    if ((byte)((float)(int)local_14 < local_18 |
              (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_18)) << 10) >> 8)) ==
        1) {
      FUN_0040d910(param_1);
    }
  }
  return;
}

