/* ship comm dialog auto-export 0047e470 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047e470(short param_1)

{
  short sVar1;
  ushort uVar2;
  bool bVar3;
  float fVar4;
  char cVar5;
  short sVar6;
  uint uVar7;
  undefined4 uVar8;
  int iVar9;
  bool bVar10;
  undefined1 local_124 [258];
  short local_22;
  char local_20;
  char local_1e;
  bool local_1d;
  float local_1c;
  float local_18;
  bool local_11;
  float local_10;
  
  bVar3 = false;
  if (DAT_007354a8 != '\0') {
    return;
  }
  if ((param_1 < 0) || (0x3f < param_1)) {
    return;
  }
  if (*(char *)(param_1 * 0xc948 + 0xb8 + DAT_005912a0) == '\0') {
    return;
  }
  DAT_007d1808 = DAT_005912a0 + param_1 * 0xc948;
  if (((*(short *)(DAT_007d1808 + 0x88) == 6) && (*(short *)(DAT_007d1808 + 0x9a) == 0)) &&
     (*(short *)(DAT_007d1808 + 0xc8d2) == -1)) {
    FUN_004853a0(DAT_007d1808);
    return;
  }
  DAT_007d17f2 = '\0';
  DAT_007d17f3 = 0;
  DAT_007d17f5 = '\0';
  local_11 = false;
  local_1d = false;
  local_1e = '\0';
  if (*(short *)(DAT_007d1808 + 0x98) == -1) {
    DAT_007d17f2 = '\x01';
  }
  else {
    if ((*(short *)(DAT_007d1808 + 0x88) < 3) &&
       ((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(DAT_007d1808 + 0x98) * 0x88) & 0x2000) != 0))
    {
      DAT_007d17f2 = '\x01';
    }
    if ((2 < *(short *)(DAT_007d1808 + 0x88)) &&
       ((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(DAT_007d1808 + 0x98) * 0x88) & 0x200) != 0)) {
      DAT_007d17f2 = '\x01';
    }
    iVar9 = *(short *)(DAT_007d1808 + 0x98) * 0x88;
    uVar2 = *(ushort *)(iVar9 + 0x22 + DAT_005912d0);
    local_11 = (uVar2 & 1) != 0;
    local_1d = (uVar2 & 8) != 0;
    sVar6 = *(short *)(DAT_005912a4 + 0x9f6 + *(short *)(DAT_007d1808 + 0x76) * 0xabc);
    if ((sVar6 != -1) && ((*(ushort *)(DAT_005912d0 + 0x22 + sVar6 * 0x88) & 8) != 0)) {
      local_1d = true;
    }
    if ((2 < *(short *)(DAT_007d1808 + 0x88)) &&
       ((*(ushort *)(iVar9 + 0x20 + DAT_005912d0) & 0x1000) != 0)) {
      local_1e = '\x01';
    }
  }
  DAT_007d17c8 = FUN_004683b0(5);
  sVar6 = FUN_004683b0(0x29);
  _DAT_007d17ec = (float)(sVar6 + 0x50) * (float)_DAT_00575898;
  local_10 = _DAT_007d17ec;
  sVar6 = FUN_004683b0(5);
  if (sVar6 == 0) {
    _DAT_007d17ec = _DAT_007d17ec - (float)_DAT_005758a0;
  }
  else {
    sVar6 = FUN_004683b0(5);
    if (sVar6 == 0) {
      _DAT_007d17ec = _DAT_007d17ec + (float)_DAT_005758a0;
    }
  }
  local_1c = (float)*(int *)(DAT_005912a0 + 0xa0) * (float)_DAT_005758a8;
  local_10 = (float)(int)ROUND(local_1c);
  local_18 = local_1c - (float)(int)local_10;
  if ((int)local_1c < 0) {
    uVar2 = (ushort)(0 < (int)local_18);
  }
  else {
    uVar2 = -(ushort)(0x80000000 < (uint)local_18);
  }
  sVar6 = SUB42(local_10,0) + uVar2;
  if (sVar6 < 1) {
    sVar6 = 1;
  }
  sVar6 = FUN_004683b0((int)sVar6);
  local_1c = (float)(sVar6 * 1000 + 3000) * _DAT_007d17ec;
  local_10 = (float)(int)ROUND(local_1c);
  local_18 = local_1c - (float)(int)local_10;
  if ((int)local_1c < 0) {
    uVar7 = (uint)(0 < (int)local_18);
  }
  else {
    uVar7 = -(uint)(0x80000000 < (uint)local_18);
  }
  DAT_007d17e4 = (int)local_10 + uVar7;
  if ((*(short *)(DAT_007d1808 + 0x98) != -1) &&
     ((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(DAT_007d1808 + 0x98) * 0x88) & 0x8000) != 0)) {
    local_1c = (float)*(int *)(DAT_005912a0 + 0xa0) * (float)_DAT_005758b0;
    local_10 = (float)(int)ROUND(local_1c);
    local_18 = local_1c - (float)(int)local_10;
    if ((int)local_1c < 0) {
      uVar2 = (ushort)(0 < (int)local_18);
    }
    else {
      uVar2 = -(ushort)(0x80000000 < (uint)local_18);
    }
    sVar6 = SUB42(local_10,0) + uVar2;
    if (sVar6 < 1) {
      sVar6 = 1;
    }
    sVar6 = FUN_004683b0((int)sVar6);
    local_1c = (float)(sVar6 * 1000 + 10000) * _DAT_007d17ec;
    local_10 = (float)(int)ROUND(local_1c);
    local_18 = local_1c - (float)(int)local_10;
    if ((int)local_1c < 0) {
      uVar7 = (uint)(0 < (int)local_18);
    }
    else {
      uVar7 = -(uint)(0x80000000 < (uint)local_18);
    }
    DAT_007d17e4 = (int)local_10 + uVar7;
  }
  fVar4 = (float)*(int *)(DAT_005912a0 + 0xa0) * (float)_DAT_005758b8;
  if (fVar4 < (float)DAT_007d17e4) {
    local_10 = (float)(int)ROUND(fVar4);
    local_18 = fVar4 - (float)(int)local_10;
    if ((int)fVar4 < 0) {
      uVar7 = (uint)(0 < (int)local_18);
    }
    else {
      uVar7 = -(uint)(0x80000000 < (uint)local_18);
    }
    DAT_007d17e4 = (int)local_10 + uVar7;
    local_1c = fVar4;
  }
  DAT_007d17e4 = (DAT_007d17e4 / 1000) * 1000;
  if (20000 < DAT_007d17e4) {
    DAT_007d17e4 = 20000;
  }
  if (DAT_007d17e4 < 1000) {
    DAT_007d17e4 = 1000;
  }
  DAT_007d17f4 = '\0';
  if ((*(short *)(DAT_007d1808 + 0x98) != -1) &&
     ((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(DAT_007d1808 + 0x98) * 0x88) & 1) != 0)) {
    DAT_007d17f4 = '\x01';
  }
  sVar6 = *(short *)(DAT_005912a4 + 0xa0a + *(short *)(DAT_007d1808 + 0x76) * 0xabc);
  if ((*(short *)(DAT_007d1808 + 0xc8d0) != -1) &&
     (sVar1 = *(short *)(DAT_005912d4 + 0x12 + *(short *)(DAT_007d1808 + 0xc8d0) * 0x794),
     0x7f < sVar1)) {
    sVar6 = sVar1;
  }
  DAT_007d17f8 = FUN_004b9050((int)sVar6);
  if (*(short *)(DAT_007d1808 + 0x98) == -1) {
    FUN_0046eeb0(&DAT_007d1d0c,&DAT_0056cc2c);
  }
  else {
    FUN_0046eeb0(&DAT_007d1d0c,&DAT_006ad2cc + *(short *)(DAT_007d1808 + 0x98) * 0x100);
  }
  FUN_0046eeb0(&DAT_007d1b0c,&DAT_006bd2cc + *(short *)(DAT_007d1808 + 0x76) * 0x100);
  FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
  FUN_0046ba10();
  local_20 = '\0';
  sVar6 = *(short *)(DAT_007d1808 + 0xc8d2);
  if (((sVar6 != -1) && (*(char *)(DAT_005914b8 + sVar6 * 0x14) != '\0')) &&
     (*(short *)(DAT_005914b4 + 0xc + sVar6 * 0x8e6) == 1)) {
    local_20 = '\x01';
  }
  FUN_004819d0();
  FUN_004828c0(0);
  if (((*(short *)(DAT_007d1808 + 0xc8d2) == -1) ||
      (cVar5 = FUN_004687b0(DAT_007d1808), cVar5 != '\0')) || (local_11 != false)) {
    cVar5 = FUN_004687b0(DAT_007d1808);
    if ((cVar5 != '\0') || (local_11 != false)) goto LAB_0047ec2e;
    cVar5 = FUN_0040f780(DAT_007d1808);
    if (cVar5 != '\0') {
      FUN_004828c0(2);
      goto LAB_0047ec2e;
    }
    if (*(short *)(DAT_007d1808 + 0x9a) != 0) {
      cVar5 = FUN_0040fd20(DAT_007d1808);
      if (cVar5 == '\0') {
        FUN_004828c0(2);
      }
      else {
        FUN_004828c0(0);
      }
      goto LAB_0047ec2e;
    }
    if (*(short *)(DAT_007d1808 + 0x88) == 5) {
      FUN_004828c0(5);
    }
    bVar10 = *(short *)(DAT_007d1808 + 0x88) == 6;
  }
  else {
    if (*(char *)(DAT_005914b8 + *(short *)(DAT_007d1808 + 0xc8d2) * 0x14) == '\0')
    goto LAB_0047ec2e;
    sVar6 = *(short *)(DAT_005914b4 + 10 + *(short *)(DAT_007d1808 + 0xc8d2) * 0x8e6);
    if (sVar6 == 0) {
      FUN_004828c0(2);
    }
    else if (sVar6 == 3) {
      FUN_004828c0(8);
      FUN_0046d250(&DAT_007d180c);
      FUN_0046eeb0(local_124,&DAT_00599acc);
      FUN_0046d250(local_124);
      FUN_004d6070(&DAT_007d180c,local_124);
      FUN_004d6070(&DAT_007d180c,&DAT_0056cc28);
      FUN_0046d380(&DAT_007d180c);
    }
    if (*(short *)(DAT_005914b4 + 0xc + *(short *)(DAT_007d1808 + 0xc8d2) * 0x8e6) == 0) {
      FUN_004828c0(2);
    }
    bVar10 = *(short *)(DAT_005914b4 + 0xc + *(short *)(DAT_007d1808 + 0xc8d2) * 0x8e6) == 1;
  }
  if (bVar10) {
    FUN_004828c0(4);
  }
LAB_0047ec2e:
  DAT_007d17b8 = 0;
  DAT_007d17b8 = FUN_004cf760(0x3ef,FUN_0047fb70,FUN_0047fa40);
  if (DAT_007d17b8 == 0) {
    return;
  }
  sVar6 = 0;
  local_1c = (float)((uint)local_1c & 0xffffff00);
  local_10 = (float)((uint)local_10 & 0xffffff00);
  iVar9 = 0;
  do {
    if (((*(char *)(DAT_005914c4 + iVar9) != '\0') && (*(char *)(DAT_005914c4 + 1 + iVar9) != '\0'))
       && (cVar5 = FUN_0046bc90((int)*(short *)(DAT_007d1808 + 0x98),
                                (int)*(short *)(DAT_005914c4 + 6 + iVar9)), cVar5 != '\0')) {
      uVar2 = *(ushort *)(DAT_005914c4 + 0x1c + iVar9);
      if ((uVar2 & 0x400) != 0) {
        local_1c = (float)CONCAT31(local_1c._1_3_,1);
      }
      if ((uVar2 & 0x800) != 0) {
        local_10 = (float)CONCAT31(local_10._1_3_,1);
      }
    }
    sVar6 = sVar6 + 1;
    iVar9 = iVar9 + 0x120;
  } while (sVar6 < 0x80);
  if ((*(short *)(DAT_007d1808 + 0x98) != -1) &&
     ((*(ushort *)(DAT_005912d0 + 0x22 + *(short *)(DAT_007d1808 + 0x98) * 0x88) & 0x10) != 0)) {
    local_10 = (float)CONCAT31(local_10._1_3_,1);
  }
  _DAT_007d1e0c = 0;
  DAT_007d17fc = FUN_004b9050(0x213f);
  FUN_004b68d0(1,0);
  FUN_004b68d0(2,0);
  FUN_004b68d0(3,0);
  FUN_004b68d0(4,0);
  FUN_004b68d0(5,0);
  uVar8 = FUN_004d17b0(DAT_007d17b8,DAT_00596d1c);
  FUN_00461bc0(uVar8);
  uVar8 = FUN_004d17b0(DAT_007d17b8);
  FUN_0046e8b0(uVar8);
  FUN_004d17a0(DAT_007d17b8);
  FUN_004b68d0(0xff7f,0);
  FUN_004cfdb0(DAT_007d17b8);
  FUN_0047fb70();
  FUN_004d17b0(DAT_007d17b8);
  FUN_004d17b0(DAT_007d17b8);
  do {
    if (DAT_00596d39 != '\0') {
      bVar3 = true;
    }
    FUN_00492f10(DAT_007d17b8,FUN_0047fa40,&local_22,0);
    if (local_22 == 1) {
      FUN_004a0bc0(0xffffffff);
      bVar3 = true;
    }
    if (local_22 == 2) {
      FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
      cVar5 = FUN_004687b0(DAT_007d1808);
      if (cVar5 == '\0') {
        if (((*(short *)(DAT_007d1808 + 0x9a) == 0) && (*(short *)(DAT_007d1808 + 0x88) == 6)) &&
           (local_20 == '\0')) {
          DAT_007d17f5 = '\x01';
          FUN_004828c0(0x26);
          FUN_004cfc60(DAT_007d17b8,0xc);
          FUN_004a0bc0(0xffffffff);
        }
        else if (local_1d == false) {
          FUN_004a0bc0(0xffffffff);
          cVar5 = FUN_0040f780(DAT_007d1808);
          if (cVar5 == '\0') {
            cVar5 = FUN_0040fd20(DAT_007d1808);
            if (((cVar5 == '\0') || (DAT_007d17f4 != '\0')) || (local_1e != '\0')) {
              FUN_004828c0(0x13);
            }
            else {
              cVar5 = FUN_0040fc00(DAT_007d1808);
              if ((cVar5 == '\0') && (cVar5 = FUN_00411270(DAT_007d1808), cVar5 == '\0')) {
                cVar5 = FUN_00410060();
                if (cVar5 == '\0') {
                  if ((((byte)(*(float *)(DAT_005912a0 + 0x38) < _DAT_005758d0 |
                              (byte)((ushort)((ushort)(NAN(*(float *)(DAT_005912a0 + 0x38)) ||
                                                      NAN(_DAT_005758d0)) << 10) >> 8)) == 1) &&
                      (sVar6 = GetMaxFuel(DAT_005912a0), 0 < sVar6)) ||
                     (cVar5 = FUN_004687b0(DAT_005912a0), cVar5 != '\0')) {
                    if (DAT_007d17f4 == '\0') {
                      if (*(short *)(DAT_007d1808 + 0x88) < 5) {
                        if ((byte)(_DAT_007d17ec < (float)_DAT_005758c0 |
                                  (byte)((ushort)((ushort)(NAN(_DAT_007d17ec) ||
                                                          NAN((float)_DAT_005758c0)) << 10) >> 8))
                            == 1) {
                          FUN_004828c0(0x17);
                        }
                        else if (_DAT_007d17ec <= (float)_DAT_005758c8) {
                          FUN_004828c0(0x1c);
                        }
                        else {
                          FUN_004828c0(0x18);
                        }
                        FUN_0047fb70();
                        sVar6 = 1;
                        if (local_10._0_1_ == '\0') {
                          sVar6 = FUN_0047f9c0();
                          FUN_004d17a0(DAT_007d17b8);
                        }
                        if (sVar6 == 1) {
                          FUN_004828c0(0x1d);
                          cVar5 = FUN_004687b0(DAT_005912a0);
                          if (cVar5 == '\0') {
                            FUN_00410c30(DAT_007d1808);
                          }
                          else {
                            FUN_00410c70(DAT_007d1808);
                          }
                        }
                        else if (sVar6 == 0) {
                          FUN_004828c0(0x1f);
                        }
                        else if (sVar6 == -1) {
                          FUN_004828c0(0xc);
                        }
                      }
                      else {
                        FUN_004828c0(0x19);
                      }
                    }
                    else {
                      FUN_004828c0(0x13);
                    }
                  }
                  else {
                    FUN_004828c0(0xe);
                  }
                }
                else {
                  cVar5 = FUN_004100a0(DAT_007d1808);
                  if (cVar5 == '\0') {
                    FUN_004828c0(0x13);
                  }
                  else if (local_1c._0_1_ == '\0') {
                    if (DAT_007d17f4 == '\0') {
                      sVar6 = *(short *)(DAT_007d1808 + 0x88);
                      if (sVar6 == 1) {
                        FUN_004828c0(0x11);
                      }
                      else if (sVar6 == 2) {
                        if (((int)*(short *)(DAT_007d1808 + 0x86) ==
                             ((int)*(short *)(DAT_007d1808 + 0x86) / 3) * 3) &&
                           (*(short *)(DAT_007d1808 + 0x98) == -1)) {
                          if ((byte)(_DAT_007d17ec < (float)_DAT_005758c0 |
                                    (byte)((ushort)((ushort)(NAN(_DAT_007d17ec) ||
                                                            NAN((float)_DAT_005758c0)) << 10) >> 8))
                              == 1) {
                            FUN_004828c0(0x17);
                          }
                          else if (_DAT_007d17ec <= (float)_DAT_005758c8) {
                            FUN_004828c0(0x12);
                          }
                          else {
                            FUN_004828c0(0x18);
                          }
                          FUN_0047fb70();
                          sVar6 = FUN_0047f9c0();
                          FUN_004d17a0(DAT_007d17b8);
                          if (sVar6 == 1) {
                            FUN_004828c0(0x1d);
                            FUN_00410b00(DAT_007d1808);
                          }
                          else if (sVar6 == 0) {
                            FUN_004828c0(0x1f);
                          }
                          else if (sVar6 == -1) {
                            FUN_004828c0(0xc);
                          }
                        }
                        else {
                          FUN_004828c0(0x11);
                        }
                      }
                      else if ((ushort)(sVar6 - 3U) < 2) {
                        if ((byte)(_DAT_007d17ec < (float)_DAT_005758c0 |
                                  (byte)((ushort)((ushort)(NAN(_DAT_007d17ec) ||
                                                          NAN((float)_DAT_005758c0)) << 10) >> 8))
                            == 1) {
                          FUN_004828c0(0x17);
                        }
                        else if (_DAT_007d17ec <= (float)_DAT_005758c8) {
                          FUN_004828c0(0x12);
                        }
                        else {
                          FUN_004828c0(0x18);
                        }
                        FUN_0047fb70();
                        sVar6 = FUN_0047f9c0();
                        FUN_004d17a0(DAT_007d17b8);
                        if (sVar6 == 1) {
                          FUN_004828c0(0x1d);
                          FUN_00410b00(DAT_007d1808);
                        }
                        else if (sVar6 == 0) {
                          FUN_004828c0(0x1f);
                        }
                        else if (sVar6 == -1) {
                          FUN_004828c0(0xc);
                        }
                      }
                      else {
                        FUN_004828c0(0x1d);
                        FUN_004107e0(DAT_007d1808);
                      }
                    }
                    else {
                      FUN_004828c0(0x13);
                    }
                  }
                  else {
                    FUN_004828c0(0x1d);
                    FUN_00410b00(DAT_007d1808);
                    FUN_00413610(DAT_007d1808,1);
                  }
                }
              }
              else {
                cVar5 = FUN_0040fca0(DAT_007d1808);
                if ((cVar5 == '\0') && (cVar5 = FUN_0040fce0(DAT_007d1808), cVar5 == '\0')) {
                  if (*(short *)(DAT_007d1808 + 0x88) < 5) {
                    FUN_004828c0(0x10);
                  }
                  else {
                    FUN_004828c0(0x16);
                  }
                }
                else {
                  FUN_004828c0(0x1d);
                }
              }
            }
          }
          else {
            sVar6 = *(short *)(DAT_007d1808 + 0xc8d2);
            bVar10 = false;
            if (((sVar6 != -1) && (*(char *)(DAT_005914b8 + sVar6 * 0x14) != '\0')) &&
               (*(short *)(DAT_005914b4 + 0xc + sVar6 * 0x8e6) == 0)) {
              bVar10 = true;
            }
            if (bVar10) {
              FUN_004828c0(0x13);
            }
            else if (*(short *)(DAT_007d1808 + 0x8c) == -1) {
              if (*(short *)(DAT_007d1808 + 0xc8d0) == 0x3fe) {
                FUN_004828c0(0x13);
              }
              else if (DAT_007d17f2 == '\0') {
                FUN_004828c0(0x13);
              }
              else {
                if ((byte)(_DAT_007d17ec < (float)_DAT_005758c0 |
                          (byte)((ushort)((ushort)(NAN(_DAT_007d17ec) || NAN((float)_DAT_005758c0))
                                         << 10) >> 8)) == 1) {
                  FUN_004828c0(0x17);
                }
                else if (_DAT_007d17ec <= (float)_DAT_005758c8) {
                  FUN_004828c0(0x12);
                }
                else {
                  FUN_004828c0(0x18);
                }
                FUN_0047fb70();
                sVar6 = FUN_0047f9c0();
                FUN_004d17a0(DAT_007d17b8);
                if (sVar6 == 1) {
                  FUN_004828c0(0x14);
                  FUN_00410670(DAT_007d1808);
                  *(undefined2 *)(DAT_007d1808 + 0x88) = 1;
                }
                else if (sVar6 == 0) {
                  FUN_004828c0(0x1e);
                  FUN_00410700(DAT_007d1808);
                }
                else if (sVar6 == -1) {
                  FUN_004828c0(0xc);
                }
                FUN_004cfdb0(DAT_007d17b8);
              }
            }
            else {
              FUN_004828c0(0x13);
            }
          }
        }
      }
      else if (local_11 == false) {
        FUN_004828c0(1);
      }
    }
    if (local_22 == 3) {
      FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_004a0bc0(0xffffffff);
      cVar5 = FUN_004687b0(DAT_007d1808);
      if ((cVar5 == '\0') && (local_11 == false)) {
        cVar5 = FUN_0040f780(DAT_007d1808);
        if (cVar5 == '\0') {
          cVar5 = FUN_0040fd20(DAT_007d1808);
          if (cVar5 == '\0') {
            FUN_004828c0(0xd);
          }
          else {
            FUN_004d6030(&DAT_007d180c,&DAT_007d190c,0xfe);
          }
        }
        else {
          FUN_004828c0(0xd);
        }
      }
      else {
        FUN_004828c0(1);
      }
    }
    if (local_22 != -1) {
      FUN_004d17a0(DAT_007d17b8);
      FUN_004cfc60(DAT_007d17b8,10);
      FUN_004cfc60(DAT_007d17b8,0xc);
    }
  } while (!bVar3);
  if (DAT_007d17fc != 0) {
    FUN_004b9130(DAT_007d17fc);
    DAT_007d17fc = 0;
  }
  if (DAT_007d17f8 != 0) {
    FUN_004b9130(DAT_007d17f8);
    DAT_007d17f8 = 0;
  }
  FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
  if (DAT_007d17f5 != '\0') {
    FUN_00469810((int)*(short *)(DAT_007d1808 + 0x86));
    *(undefined2 *)(DAT_007d1808 + 0x9a) = 0xffff;
    *(undefined2 *)(DAT_007d1808 + 0x88) =
         *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(DAT_007d1808 + 0x76) * 0xabc);
    *(undefined1 *)(DAT_007d1808 + 0xb9) = 1;
    *(undefined2 *)(DAT_007d1808 + 0xc8de) = 0xffff;
    FUN_00402810(DAT_007d1808);
    FUN_00410670(DAT_007d1808);
    DAT_00596d22 = 1;
  }
  FUN_004cfd30(DAT_007d17b8);
  FUN_004cfd30(DAT_007d17b8);
  FUN_004cfd30(DAT_007d17b8);
  FUN_004cfd30(DAT_007d17b8);
  FUN_0046e8e0(DAT_007d17b8);
  DAT_007d17b8 = 0;
  _DAT_0073544c = 0;
  _DAT_00735448 = 0;
  *(undefined1 *)(DAT_007d1808 + 0xbc) = 1;
  DAT_007d1808 = 0;
  FUN_00477c70(DAT_00596d10);
  return;
}

