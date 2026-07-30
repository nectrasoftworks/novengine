/* ship display auto-export 00428340 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00428340(int *param_1)

{
  short *psVar1;
  float fVar2;
  float fVar3;
  ushort uVar4;
  char cVar5;
  byte bVar9;
  short sVar6;
  ushort uVar7;
  uint uVar8;
  short sVar10;
  undefined4 uVar11;
  int iVar12;
  short sVar13;
  int iVar14;
  short sVar15;
  float10 fVar16;
  undefined1 local_158 [256];
  undefined2 local_58;
  undefined2 local_56;
  undefined2 local_54;
  undefined2 local_52;
  undefined2 local_50;
  undefined2 local_4e;
  float local_4c;
  float local_48;
  char local_43;
  undefined4 local_42;
  ushort local_3e;
  ushort uStack_3c;
  char local_39;
  int local_38;
  int local_34;
  int local_30;
  char local_2a;
  char local_29;
  char local_28;
  char local_25;
  float local_24;
  float local_20;
  float local_1c;
  char local_16;
  char local_15;
  float local_14;
  
  local_42 = (uint)(uint3)local_42;
  local_15 = '\0';
  if ((char)param_1[0x2e] == '\0') {
    if (*(short *)(DAT_005912a0 + 0x70) == *(short *)((int)param_1 + 0x86)) {
      *(undefined2 *)(DAT_005912a0 + 0x70) = 0xffff;
      DAT_00596d26 = 1;
    }
    iVar12 = *param_1;
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
    iVar12 = param_1[4];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
    iVar12 = param_1[2];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
    iVar12 = param_1[3];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
    iVar12 = param_1[1];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
    iVar12 = param_1[5];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
    return;
  }
  local_58 = 0;
  local_56 = 0;
  local_54 = 0;
  local_52 = 0;
  local_50 = 0;
  local_4e = 0;
  local_39 = FUN_004687b0(param_1);
  local_29 = '\0';
  local_25 = '\0';
  local_16 = '\0';
  local_2a = '\0';
  local_28 = '\0';
  local_43 = '\0';
  if ((&DAT_005926fc)[*(short *)((int)param_1 + 0x76)] == 0) {
    iVar12 = param_1[1];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
  }
  else {
    local_28 = '\x01';
  }
  if ((&DAT_00593f00)[*(short *)((int)param_1 + 0x76)] == 0) {
    iVar12 = param_1[2];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
  }
  else {
    local_2a = '\x01';
  }
  if ((&DAT_00595700)[*(short *)((int)param_1 + 0x76)] == 0) {
    iVar12 = param_1[4];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
  }
  else if (((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc) & 0x20) ==
            0) || (local_39 == '\0')) {
    local_16 = '\x01';
  }
  else {
    local_16 = '\0';
  }
  if ((&DAT_00594b00)[*(short *)((int)param_1 + 0x76)] == 0) {
    iVar12 = param_1[3];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
  }
  else {
    local_25 = '\x01';
  }
  if ((&DAT_005932fc)[*(short *)((int)param_1 + 0x76)] == 0) {
    iVar12 = param_1[5];
    if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
      FUN_00475b80(iVar12,0);
    }
  }
  else {
    local_29 = '\x01';
  }
  iVar12 = *(short *)((int)param_1 + 0x76) * 0xabc;
  sVar13 = *(short *)(iVar12 + 0xa06 + DAT_005912a4);
  local_24 = (float)(int)sVar13 / (float)_DAT_00575300;
  local_14 = local_24;
  if (((short)param_1[0x1d] == *(short *)(DAT_005912a0 + 0x74)) && ((char)param_1[0x2e] != '\0')) {
    if (*(int *)(iVar12 + 0x58 + DAT_005912a4) == -1) {
      FUN_00475b80(*param_1,0);
      if (local_28 != '\0') {
        FUN_00475b80(param_1[1],0);
      }
      if (local_2a != '\0') {
        FUN_00475b80(param_1[2],0);
      }
      if (local_16 != '\0') {
        FUN_00475b80(param_1[4],0);
      }
      if (local_25 != '\0') {
        FUN_00475b80(param_1[3],0);
      }
      if (local_29 != '\0') {
        FUN_00475b80(param_1[5],0);
      }
    }
    else {
      FUN_00475b80(*param_1,1);
      FUN_00475f70(*param_1,(&DAT_00591afc)[*(short *)((int)param_1 + 0x76)]);
      local_38 = (int)sVar13;
      sVar13 = 0;
      local_34 = local_38;
      if (local_38 < *(int *)(*param_1 + 0x54)) {
        uVar7 = *(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc);
        if ((uVar7 & 1) == 0) {
          if ((uVar7 & 2) == 0) {
            if ((uVar7 & 4) == 0) {
              if ((uVar7 & 8) != 0) {
                local_15 = '\x01';
                if (((uVar7 & 0x10) == 0) || (local_39 == '\0')) {
                  param_1[0x3238] = (int)((float)param_1[0x3238] + (float)_DAT_00735448);
                }
                fVar2 = (float)param_1[0x3238];
                sVar13 = *(short *)(DAT_005912a4 + 0x9fe + *(short *)((int)param_1 + 0x76) * 0xabc);
                local_14 = (float)(int)sVar13;
                if ((byte)((float)(int)local_14 < fVar2 |
                          (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(fVar2)) << 10)
                                >> 8)) == 1) {
                  local_42 = CONCAT13(1,(uint3)local_42);
                  if (sVar13 < 1) {
                    param_1[0x3238] = 0;
                  }
                  else {
                    local_14 = (float)(int)sVar13;
                    bVar9 = (float)(int)local_14 < fVar2 |
                            (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(fVar2)) << 10)
                                  >> 8);
                    while (bVar9 == 1) {
                      param_1[0x3238] = (int)((float)param_1[0x3238] - (float)(int)sVar13);
                      sVar13 = *(short *)(DAT_005912a4 + 0x9fe +
                                         *(short *)((int)param_1 + 0x76) * 0xabc);
                      local_14 = (float)(int)sVar13;
                      bVar9 = (float)(int)local_14 < (float)param_1[0x3238] |
                              (byte)((ushort)((ushort)(NAN((float)(int)local_14) ||
                                                      NAN((float)param_1[0x3238])) << 10) >> 8);
                    }
                  }
                  if (*(short *)((int)param_1 + 0xc8f6) < 0) {
                    *(undefined2 *)((int)param_1 + 0xc8f6) = 0;
                  }
                  *(short *)((int)param_1 + 0xc8f6) = *(short *)((int)param_1 + 0xc8f6) + 1;
                  if (*(short *)(DAT_005912a4 + 0xa00 + *(short *)((int)param_1 + 0x76) * 0xabc) <=
                      *(short *)((int)param_1 + 0xc8f6)) {
                    *(undefined2 *)((int)param_1 + 0xc8f6) = 0;
                  }
                }
                sVar13 = *(short *)((int)param_1 + 0xc8f6);
              }
            }
            else {
              cVar5 = FUN_00464670(param_1);
              if (cVar5 != '\0') {
                sVar13 = 1;
              }
            }
          }
          else {
            if (*(short *)((int)param_1 + 0xc8fa) < 1) {
              if (*(short *)((int)param_1 + 0xc8fa) < 0) {
                param_1[0x3239] = (int)((float)param_1[0x3239] + (float)_DAT_00735448);
                local_14 = (float)(int)*(short *)(DAT_005912a4 + 0x9fe +
                                                 *(short *)((int)param_1 + 0x76) * 0xabc);
                if ((byte)((float)(int)local_14 < (float)param_1[0x3239] |
                          (byte)((ushort)((ushort)(NAN((float)(int)local_14) ||
                                                  NAN((float)param_1[0x3239])) << 10) >> 8)) == 1) {
                  param_1[0x3239] = 0;
                  *(short *)(param_1 + 0x323f) = (short)param_1[0x323f] + -1;
                  if ((short)param_1[0x323f] < 1) {
                    *(undefined2 *)(param_1 + 0x323f) = 0;
                    *(undefined2 *)((int)param_1 + 0xc8fa) = 0;
                  }
                }
              }
              else {
                param_1[0x3239] = 0;
              }
            }
            else {
              param_1[0x3239] = (int)((float)param_1[0x3239] + (float)_DAT_00735448);
              local_14 = (float)(int)*(short *)(DAT_005912a4 + 0x9fe +
                                               *(short *)((int)param_1 + 0x76) * 0xabc);
              if ((byte)((float)(int)local_14 < (float)param_1[0x3239] |
                        (byte)((ushort)((ushort)(NAN((float)(int)local_14) ||
                                                NAN((float)param_1[0x3239])) << 10) >> 8)) == 1) {
                param_1[0x3239] = 0;
                *(short *)(param_1 + 0x323f) = (short)param_1[0x323f] + 1;
                sVar13 = *(short *)(DAT_005912a4 + 0xa00 + *(short *)((int)param_1 + 0x76) * 0xabc);
                if (sVar13 <= (short)param_1[0x323f]) {
                  *(short *)(param_1 + 0x323f) = sVar13 + -1;
                  *(undefined2 *)((int)param_1 + 0xc8fa) = 0;
                }
              }
            }
            iVar12 = *(short *)((int)param_1 + 0x76) * 0xabc;
            if (((((*(ushort *)(iVar12 + 0xa24 + DAT_005912a4) & 0x80) != 0) &&
                 (*(short *)((int)param_1 + 0xc8fa) < 1)) &&
                ((int)(short)param_1[0x323f] < *(short *)(iVar12 + 0xa00 + DAT_005912a4) + -1)) &&
               (uVar8 = FUN_004d5e10(), param_1[0x2a] + 0x2dU <= uVar8)) {
              *(undefined2 *)((int)param_1 + 0xc8fa) = 1;
            }
            sVar13 = (short)param_1[0x323f];
          }
        }
        else if ((short)param_1[0x323e] < 0) {
          sVar13 = 1;
        }
        else if (0 < (short)param_1[0x323e]) {
          sVar13 = 2;
        }
      }
      iVar12 = *(short *)((int)param_1 + 0x76) * 0xabc;
      if ((*(ushort *)(iVar12 + 0xa24 + DAT_005912a4) & 0x100) == 0) {
        local_20 = (float)param_1[0x11] * local_24;
        local_14 = (float)(int)ROUND(local_20);
        local_1c = local_20 - (float)(int)local_14;
        if ((int)local_20 < 0) {
          sVar6 = SUB42(local_14,0) + (ushort)(0 < (int)local_1c);
        }
        else {
          sVar6 = SUB42(local_14,0) - (ushort)(0x80000000 < (uint)local_1c);
        }
      }
      else if (*(int *)(iVar12 + 0xab4 + DAT_005912a4) == 0) {
        local_20 = (float)param_1[0x11] * local_24;
        local_14 = (float)(int)ROUND(local_20);
        local_1c = local_20 - (float)(int)local_14;
        if ((int)local_20 < 0) {
          sVar6 = SUB42(local_14,0) + (ushort)(0 < (int)local_1c);
        }
        else {
          sVar6 = SUB42(local_14,0) - (ushort)(0x80000000 < (uint)local_1c);
        }
      }
      else {
        iVar14 = local_38 + -1;
        sVar10 = (short)iVar14;
        sVar6 = sVar10;
        if (-1 < sVar10) {
          do {
            local_14 = (float)(int)*(short *)(*(int *)(DAT_005912a4 + 0xab4 + iVar12) +
                                             (short)iVar14 * 2);
            sVar6 = (short)iVar14;
            if ((byte)((float)(int)local_14 < (float)param_1[0x11] |
                      (byte)((ushort)((ushort)(NAN((float)(int)local_14) ||
                                              NAN((float)param_1[0x11])) << 10) >> 8)) == 1) break;
            iVar14 = iVar14 + -1;
            sVar6 = sVar10;
          } while (-1 < (short)iVar14);
        }
      }
      sVar13 = sVar13 * (short)local_38 + sVar6;
      FUN_00475830(*param_1,(int)sVar13);
      if (local_28 != '\0') {
        FUN_00475f70(param_1[1],(&DAT_005926fc)[*(short *)((int)param_1 + 0x76)]);
        FUN_00475830(param_1[1],(int)sVar13);
      }
      if (local_2a != '\0') {
        FUN_00475f70(param_1[2],(&DAT_00593f00)[*(short *)((int)param_1 + 0x76)]);
        FUN_00475830(param_1[2],(int)sVar13);
      }
      if (local_25 != '\0') {
        FUN_00475f70(param_1[3],(&DAT_00594b00)[*(short *)((int)param_1 + 0x76)]);
        FUN_00475830(param_1[3],(int)sVar13);
      }
      if (local_29 != '\0') {
        FUN_00475f70(param_1[5],(&DAT_005932fc)[*(short *)((int)param_1 + 0x76)]);
        iVar12 = param_1[5];
        if (local_34 < *(int *)(iVar12 + 0x54)) {
          FUN_00475830(iVar12,(int)sVar13);
        }
        else if (*(int *)(iVar12 + 0x54) < 2) {
          FUN_00475830(iVar12,0);
        }
        else {
          FUN_00475830(iVar12,(int)sVar6);
        }
      }
      if (local_39 == '\0') {
        if (*(short *)((int)param_1 + 0x9a) == 0) {
          FUN_0046cc60(*param_1,DAT_00596d0c);
          FUN_0046cc60(param_1[1],DAT_00596d0c);
          FUN_0046cc60(param_1[2],DAT_00596d0c);
          FUN_0046cc60(param_1[3],DAT_00596d0c);
          FUN_0046cc60(param_1[4],DAT_00596d0c);
          FUN_0046cc60(param_1[5],DAT_00596d0c);
        }
        else {
          FUN_0046cc60(*param_1,DAT_00596cd8);
          FUN_0046cc60(param_1[1],DAT_00596cd8);
          FUN_0046cc60(param_1[2],DAT_00596cd8);
          FUN_0046cc60(param_1[3],DAT_00596cd8);
          FUN_0046cc60(param_1[4],DAT_00596cd8);
          FUN_0046cc60(param_1[5],DAT_00596cd8);
        }
      }
      else {
        FUN_0046cc60(*param_1,DAT_00596cfc);
        FUN_0046cc60(param_1[1],DAT_00596cfc);
        FUN_0046cc60(param_1[2],DAT_00596cfc);
        FUN_0046cc60(param_1[3],DAT_00596cfc);
        FUN_0046cc60(param_1[4],DAT_00596cfc);
        FUN_0046cc60(param_1[5],DAT_00596cfc);
      }
      *(undefined2 *)(*param_1 + 0xa2) =
           *(undefined2 *)(DAT_005912a4 + 0xa02 + *(short *)((int)param_1 + 0x76) * 0xabc);
      if (*(short *)((int)param_1 + 0x86) == 0) {
        if (DAT_007356bc < 0) {
          DAT_007356bc = FUN_0046c250();
        }
        *(undefined2 *)(*param_1 + 0xaa) = 0;
        *(undefined4 *)(*param_1 + 0xac) =
             *(undefined4 *)(DAT_005912b0 + 0x1f8 + (short)param_1[0x1d] * 0x1fc);
      }
      else {
        fVar2 = (float)param_1[7];
        fVar3 = fVar2 - (float)(int)ROUND(fVar2);
        if ((int)fVar2 < 0) {
          uVar7 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        local_20 = (float)param_1[6];
        local_14 = (float)(int)ROUND(local_20);
        local_1c = local_20 - (float)(int)local_14;
        if ((int)local_20 < 0) {
          uVar4 = (ushort)(0 < (int)local_1c);
        }
        else {
          uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
        }
        FUN_00438db0((int)(short)(SUB42(local_14,0) + uVar4),
                     (int)(short)((short)(int)ROUND(fVar2) + uVar7),*param_1);
      }
      *(undefined2 *)(*param_1 + 0xa4) = 0xffe0;
      *(undefined2 *)(*param_1 + 0xa6) = 0xffe0;
      *(undefined2 *)(*param_1 + 0xa8) = 0xffe0;
      FUN_0046e470(param_1,&local_3e,&uStack_3c,&local_42);
      *(short *)(*param_1 + 0xa4) = *(short *)(*param_1 + 0xa4) + local_3e;
      *(short *)(*param_1 + 0xa6) = *(short *)(*param_1 + 0xa6) + uStack_3c;
      *(short *)(*param_1 + 0xa8) = *(short *)(*param_1 + 0xa8) + (short)local_42;
      if (_DAT_00575310 < (float)param_1[0x17]) {
        fVar16 = (float10)FUN_0046c160(param_1);
        local_24 = (float)fVar16;
        if ((float10)_DAT_00575358 <= fVar16) {
          local_20 = local_24 * _DAT_00575360 * (float)_DAT_00575368;
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar13 = SUB42(local_14,0) + uVar7;
          if (0x18 < sVar13) {
            sVar13 = 0x18;
          }
          if (sVar13 < 0x10) {
            sVar13 = 0x10;
          }
          sVar10 = FUN_004683b0(5);
          sVar13 = sVar13 + sVar10 + -2;
          iVar12 = *param_1;
          sVar10 = *(short *)(iVar12 + 0xaa);
          if ((sVar10 < sVar13) || (sVar10 < 8)) {
            *(short *)(iVar12 + 0xaa) = sVar13;
            *(int *)(*param_1 + 0xac) = param_1[0x2c];
          }
          else if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
            *(int *)(iVar12 + 0xac) = param_1[0x2c];
          }
          else {
            *(int *)(iVar12 + 0xac) = 0x20 - sVar10;
          }
        }
      }
      else {
        param_1[0x2c] = 0;
      }
      if (*(short *)((int)param_1 + 0x86) != 0) {
        cVar5 = FUN_004159a0(param_1);
        if (cVar5 == '\0') {
          cVar5 = FUN_004159c0(param_1);
          if (cVar5 != '\0') {
            if ((_DAT_00575370 < (float)param_1[0x13]) || (*(short *)(DAT_00596d10 + 0xc4) != 0x10))
            {
              local_43 = '\x01';
            }
            else {
              local_20 = _DAT_00575370 - (float)param_1[0x13];
              local_14 = (float)(int)ROUND(local_20);
              local_1c = local_20 - (float)(int)local_14;
              if ((int)local_20 < 0) {
                uVar7 = (ushort)(0 < (int)local_1c);
              }
              else {
                uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
              }
              sVar13 = SUB42(local_14,0) + uVar7;
              if (sVar13 < 0) {
                sVar13 = 0;
              }
              if (0x10 < sVar13) {
                sVar13 = 0x10;
              }
              *(short *)(*param_1 + 0xa2) = sVar13 * -2 + 0x20;
              if (*(short *)(*param_1 + 0xa2) < 0) {
                *(undefined2 *)(*param_1 + 0xa2) = 0;
              }
              if (0x20 < *(short *)(*param_1 + 0xa2)) {
                *(undefined2 *)(*param_1 + 0xa2) = 0x20;
              }
              *(short *)(*param_1 + 0xaa) = *(short *)(*param_1 + 0xa2) * 2;
              if (0x20 < *(short *)(*param_1 + 0xaa)) {
                *(undefined2 *)(*param_1 + 0xaa) = 0x20;
              }
              *(undefined4 *)(*param_1 + 0xac) = 0xffff;
            }
          }
        }
        else {
          local_20 = _DAT_00575314 - (float)param_1[0x13] * DAT_0057531c;
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          *(ushort *)(*param_1 + 0xa2) = SUB42(local_14,0) + uVar7;
          if (*(short *)(*param_1 + 0xa2) < 0) {
            *(undefined2 *)(*param_1 + 0xa2) = 0;
          }
          if (0x20 < *(short *)(*param_1 + 0xa2)) {
            *(undefined2 *)(*param_1 + 0xa2) = 0x20;
          }
          if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
            *(short *)(*param_1 + 0xaa) = *(short *)(*param_1 + 0xa2) * 2;
            if (0x20 < *(short *)(*param_1 + 0xaa)) {
              *(undefined2 *)(*param_1 + 0xaa) = 0x20;
            }
            *(undefined4 *)(*param_1 + 0xac) = 0xffff;
          }
          if ((byte)((float)param_1[0x13] < _DAT_00575318 |
                    (byte)((ushort)((ushort)(NAN((float)param_1[0x13]) || NAN(_DAT_00575318)) << 10)
                          >> 8)) == 1) {
            *(undefined1 *)(param_1 + 0x2e) = 0;
            *(undefined2 *)((int)param_1 + 0x9a) = 0xffff;
          }
        }
      }
      if (local_28 != '\0') {
        FUN_00475b80(param_1[1],1);
        sVar13 = FUN_004683b0(6);
        sVar13 = sVar13 + (short)param_1[0x3235] + -4;
        if (sVar13 < 2) {
          FUN_00475b80(param_1[1],0);
        }
        else {
          if (0x20 < sVar13) {
            sVar13 = 0x20;
          }
          if (*(short *)((int)param_1 + 0x86) == 0) {
            *(undefined2 *)(param_1[1] + 0xaa) = 0;
            *(undefined4 *)(param_1[1] + 0xac) =
                 *(undefined4 *)(DAT_005912b0 + 0x1f8 + (short)param_1[0x1d] * 0x1fc);
          }
          else {
            *(undefined4 *)(param_1[1] + 0xac) = *(undefined4 *)(*param_1 + 0xac);
            *(undefined2 *)(param_1[1] + 0xaa) = *(undefined2 *)(*param_1 + 0xaa);
            local_14 = (float)(int)sVar13;
            fVar2 = (float)_DAT_00575348 -
                    (float)(int)*(short *)(param_1[1] + 0xaa) * (float)_DAT_00575340;
            if (fVar2 < (float)(int)local_14) {
              local_14 = (float)(int)ROUND(fVar2);
              local_1c = fVar2 - (float)(int)local_14;
              local_20 = fVar2;
              if ((int)fVar2 < 0) {
                sVar13 = SUB42(local_14,0) + (ushort)(0 < (int)local_1c);
              }
              else {
                sVar13 = SUB42(local_14,0) - (ushort)(0x80000000 < (uint)local_1c);
              }
            }
            if (sVar13 < 0) {
              sVar13 = 0;
            }
          }
          if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
            *(short *)(param_1[1] + 0xa2) = 0x20 - sVar13;
          }
          else {
            *(undefined2 *)(param_1[1] + 0xa2) = 0x20;
            *(short *)(param_1[1] + 0xa4) = sVar13;
            *(short *)(param_1[1] + 0xa6) = sVar13;
            *(short *)(param_1[1] + 0xa8) = sVar13;
          }
        }
      }
      if (local_2a != '\0') {
        iVar12 = *(short *)((int)param_1 + 0x76) * 0xabc;
        sVar13 = *(short *)(iVar12 + 0xa12 + DAT_005912a4);
        if (sVar13 == 1) {
          sVar13 = *(short *)(iVar12 + 0xa1a + DAT_005912a4);
          sVar10 = *(short *)(iVar12 + 0xa16 + DAT_005912a4);
          sVar15 = sVar13;
          if (sVar13 < sVar10) {
            sVar15 = sVar10;
          }
          if ((byte)((float)(int)sVar15 < (float)param_1[0x323b] |
                    (byte)((ushort)((ushort)(NAN((float)(int)sVar15) || NAN((float)param_1[0x323b]))
                                   << 10) >> 8)) == 1) {
            if (sVar10 <= sVar13) {
              sVar10 = sVar13;
            }
            param_1[0x323b] = (int)(float)(int)sVar10;
          }
          if (*(short *)((int)param_1 + 0xc8d6) <
              *(short *)(DAT_005912a4 + 0xa18 + *(short *)((int)param_1 + 0x76) * 0xabc)) {
            if ((byte)((float)param_1[0x323b] < _DAT_00575310 |
                      (byte)((ushort)((ushort)(NAN((float)param_1[0x323b]) || NAN(_DAT_00575310)) <<
                                     10) >> 8)) == 1) {
              if ((float)param_1[0x18] <= _DAT_00575310) {
                param_1[0x18] = 0x42000000;
                local_14 = (float)(int)*(short *)(DAT_005912a4 + 0xa16 +
                                                 *(short *)((int)param_1 + 0x76) * 0xabc);
                param_1[0x323b] = (int)(float)(int)local_14;
              }
              else {
                param_1[0x18] = 0;
                *(short *)((int)param_1 + 0xc8d6) = *(short *)((int)param_1 + 0xc8d6) + 1;
                local_14 = (float)(int)*(short *)(DAT_005912a4 + 0xa14 +
                                                 *(short *)((int)param_1 + 0x76) * 0xabc);
                param_1[0x323b] = (int)(float)(int)local_14;
              }
            }
            else {
              local_14 = (float)param_1[0x323b] - (float)_DAT_00735448;
              param_1[0x323b] = (int)local_14;
            }
          }
          else if ((byte)((float)param_1[0x323b] < _DAT_00575310 |
                         (byte)((ushort)((ushort)(NAN((float)param_1[0x323b]) || NAN(_DAT_00575310))
                                        << 10) >> 8)) == 1) {
            *(undefined2 *)((int)param_1 + 0xc8d6) = 0;
            param_1[0x18] = 0;
            local_14 = (float)(int)*(short *)(DAT_005912a4 + 0xa1a +
                                             *(short *)((int)param_1 + 0x76) * 0xabc);
            param_1[0x323b] = (int)(float)(int)local_14;
          }
          else {
            local_14 = (float)param_1[0x323b] - (float)_DAT_00735448;
            param_1[0x323b] = (int)local_14;
          }
        }
        else if (sVar13 == 2) {
          if (*(short *)((int)param_1 + 0xc8d6) == 0) {
            sVar13 = *(short *)(iVar12 + 0xa18 + DAT_005912a4);
            if ((float)param_1[0x18] < (float)(int)sVar13) {
              local_14 = (float)(int)*(short *)(iVar12 + 0xa16 + DAT_005912a4) *
                         (float)_DAT_00575368 * (float)_DAT_00735448 + (float)param_1[0x18];
              param_1[0x18] = (int)local_14;
            }
            else {
              local_14 = (float)(int)sVar13;
              param_1[0x18] = (int)(float)(int)local_14;
              *(undefined2 *)((int)param_1 + 0xc8d6) = 1;
            }
          }
          else {
            sVar13 = *(short *)(iVar12 + 0xa14 + DAT_005912a4);
            if ((float)(int)sVar13 < (float)param_1[0x18]) {
              local_14 = (float)param_1[0x18] -
                         (float)(int)*(short *)(iVar12 + 0xa1a + DAT_005912a4) *
                         (float)_DAT_00575368 * (float)_DAT_00735448;
              param_1[0x18] = (int)local_14;
            }
            else {
              local_14 = (float)(int)sVar13;
              param_1[0x18] = (int)(float)(int)local_14;
              *(undefined2 *)((int)param_1 + 0xc8d6) = 0;
            }
          }
        }
        else if (sVar13 == 3) {
          if (_DAT_00575310 < (float)param_1[0x323b]) {
            param_1[0x323b] = (int)((float)param_1[0x323b] - (float)_DAT_00735448);
            sVar13 = *(short *)(DAT_005912a4 + 0xa18 + *(short *)((int)param_1 + 0x76) * 0xabc);
            local_14 = (float)(int)sVar13;
            if ((byte)((float)(int)local_14 < (float)param_1[0x323b] |
                      (byte)((ushort)((ushort)(NAN((float)(int)local_14) ||
                                              NAN((float)param_1[0x323b])) << 10) >> 8)) == 1) {
              local_14 = (float)(int)sVar13;
              param_1[0x323b] = (int)(float)(int)local_14;
            }
          }
          else {
            sVar13 = FUN_004683b0((int)(short)((*(short *)(iVar12 + 0xa16 + DAT_005912a4) + 1) -
                                              *(short *)(iVar12 + 0xa14 + DAT_005912a4)));
            param_1[0x18] =
                 (int)(float)((int)sVar13 +
                             (int)*(short *)(DAT_005912a4 + 0xa14 +
                                            *(short *)((int)param_1 + 0x76) * 0xabc));
            local_14 = (float)(int)*(short *)(DAT_005912a4 + 0xa18 +
                                             *(short *)((int)param_1 + 0x76) * 0xabc);
            param_1[0x323b] = (int)(float)(int)local_14;
          }
        }
        else {
          param_1[0x18] = 0x42000000;
        }
        if (((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc) & 0x40) !=
             0) && (local_39 != '\0')) {
          param_1[0x18] = 0;
        }
        if ((float)param_1[0x18] <= _DAT_00575318) {
          FUN_00475b80(param_1[2],0);
        }
        else {
          FUN_00475b80(param_1[2],1);
          local_20 = (float)param_1[0x18];
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar13 = SUB42(local_14,0) + uVar7;
          if (*(short *)((int)param_1 + 0x86) == 0) {
            *(undefined2 *)(param_1[2] + 0xaa) = 0;
          }
          else {
            *(undefined4 *)(param_1[2] + 0xac) = *(undefined4 *)(*param_1 + 0xac);
            local_20 = (float)(int)*(short *)(*param_1 + 0xaa) * (float)_DAT_00575338;
            local_1c = local_20 - (float)(int)ROUND(local_20);
            if ((int)local_20 < 0) {
              uVar7 = (ushort)(0 < (int)local_1c);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
            }
            *(ushort *)(param_1[2] + 0xaa) = (short)(int)ROUND(local_20) + uVar7;
            local_14 = (float)(int)sVar13;
            fVar2 = (float)_DAT_00575348 -
                    (float)(int)*(short *)(param_1[2] + 0xaa) * (float)_DAT_00575340;
            if (fVar2 < (float)(int)local_14) {
              local_14 = (float)(int)ROUND(fVar2);
              local_1c = fVar2 - (float)(int)local_14;
              local_20 = fVar2;
              if ((int)fVar2 < 0) {
                sVar13 = SUB42(local_14,0) + (ushort)(0 < (int)local_1c);
              }
              else {
                sVar13 = SUB42(local_14,0) - (ushort)(0x80000000 < (uint)local_1c);
              }
            }
            if (sVar13 < 0) {
              sVar13 = 0;
            }
          }
          if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
            *(short *)(param_1[2] + 0xa2) = 0x20 - sVar13;
          }
          else {
            *(undefined2 *)(param_1[2] + 0xa2) = 0x20;
            *(short *)(param_1[2] + 0xa4) = sVar13;
            *(short *)(param_1[2] + 0xa6) = sVar13;
            *(short *)(param_1[2] + 0xa8) = sVar13;
          }
        }
      }
      if (local_25 != '\0') {
        if ((float)param_1[0x323a] <= _DAT_00575310) {
          FUN_00475b80(param_1[3],0);
        }
        else {
          FUN_00475b80(param_1[3],1);
          if (_DAT_00575314 < (float)param_1[0x323a]) {
            param_1[0x323a] = 0x42000000;
          }
          local_20 = (float)param_1[0x323a];
          local_1c = local_20 - (float)(int)ROUND(local_20);
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar13 = (short)(int)ROUND(local_20) + uVar7;
          if (*(short *)((int)param_1 + 0x86) == 0) {
            *(undefined2 *)(param_1[3] + 0xaa) = 0;
          }
          else {
            *(undefined4 *)(param_1[3] + 0xac) = *(undefined4 *)(*param_1 + 0xac);
            *(undefined2 *)(param_1[3] + 0xaa) = *(undefined2 *)(*param_1 + 0xaa);
            fVar2 = (float)_DAT_00575348 -
                    (float)(int)*(short *)(param_1[3] + 0xaa) * (float)_DAT_00575340;
            if (fVar2 < (float)(int)sVar13) {
              local_1c = fVar2 - (float)(int)ROUND(fVar2);
              sVar13 = (short)(int)ROUND(fVar2);
              local_20 = fVar2;
              if ((int)fVar2 < 0) {
                sVar13 = sVar13 + (ushort)(0 < (int)local_1c);
              }
              else {
                sVar13 = sVar13 - (ushort)(0x80000000 < (uint)local_1c);
              }
            }
            if (sVar13 < 0) {
              sVar13 = 0;
            }
          }
          if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
            *(short *)(param_1[3] + 0xa2) = 0x20 - sVar13;
          }
          else {
            *(undefined2 *)(param_1[3] + 0xa2) = 0x20;
            *(short *)(param_1[3] + 0xa4) = sVar13;
            *(short *)(param_1[3] + 0xa6) = sVar13;
            *(short *)(param_1[3] + 0xa8) = sVar13;
          }
          local_14 = (float)param_1[0x323a] -
                     *(float *)(DAT_005912a4 + 0x4c + *(short *)((int)param_1 + 0x76) * 0xabc) *
                     (float)_DAT_00735448;
          param_1[0x323a] = (int)local_14;
          if ((byte)((float)param_1[0x323a] < _DAT_00575350 |
                    (byte)((ushort)((ushort)(NAN((float)param_1[0x323a]) || NAN(_DAT_00575350)) <<
                                   10) >> 8)) == 1) {
            param_1[0x323a] = -0x40800000;
          }
        }
      }
      if (local_29 != '\0') {
        if (((float)param_1[0x323c] <= _DAT_00575310) || ((float)param_1[0x15] <= _DAT_00575310)) {
          FUN_00475b80(param_1[5],0);
        }
        else {
          FUN_00475b80(param_1[5],1);
          *(undefined2 *)(param_1[5] + 0xa2) = 0x20;
          fVar2 = (float)param_1[0x323c];
          fVar3 = fVar2 - (float)(int)ROUND(fVar2);
          if ((int)fVar2 < 0) {
            uVar7 = (ushort)(0 < (int)fVar3);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
          }
          sVar13 = (short)(int)ROUND(fVar2) + uVar7;
          local_20 = ((float)param_1[0x15] * (float)_DAT_00575348) /
                     (float)*(int *)(DAT_005912a4 + 0x5c + *(short *)((int)param_1 + 0x76) * 0xabc);
          local_1c = local_20 - (float)(int)ROUND(local_20);
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar10 = (short)(int)ROUND(local_20) + uVar7;
          if (0x20 < sVar10) {
            sVar10 = 0x20;
          }
          if (sVar10 < 4) {
            sVar10 = 4;
          }
          if ((byte)((float)(int)sVar10 < fVar2 |
                    (byte)((ushort)((ushort)(NAN((float)(int)sVar10) || NAN(fVar2)) << 10) >> 8)) ==
              1) {
            param_1[0x323c] = (int)(float)(int)sVar10;
          }
          local_14 = (float)(int)sVar10;
          if ((sVar13 <= sVar10) && (sVar10 = sVar13, sVar13 < 1)) {
            sVar10 = 1;
          }
          *(short *)(param_1[5] + 0xa4) = sVar10;
          *(short *)(param_1[5] + 0xa6) = sVar10;
          *(short *)(param_1[5] + 0xa8) = sVar10;
          *(undefined2 *)(param_1[5] + 0xaa) = *(undefined2 *)(*param_1 + 0xaa);
          *(undefined4 *)(param_1[5] + 0xac) = *(undefined4 *)(*param_1 + 0xac);
        }
      }
      if (_DAT_00575310 < (float)param_1[0x323c]) {
        local_14 = (float)param_1[0x323c] - (float)_DAT_00735448;
        param_1[0x323c] = (int)local_14;
      }
      if (local_16 != '\0') {
        if (((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc) & 0x10) ==
             0) || (local_39 == '\0')) {
          local_14 = (float)param_1[0x3238] + (float)_DAT_00735448;
          param_1[0x3238] = (int)local_14;
        }
        if ((local_15 == '\0') &&
           (local_14 = (float)(int)*(short *)(DAT_005912a4 + 0x9fe +
                                             *(short *)((int)param_1 + 0x76) * 0xabc),
           (byte)((float)(int)local_14 < (float)param_1[0x3238] |
                 (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN((float)param_1[0x3238]))
                                << 10) >> 8)) == 1)) {
          param_1[0x3238] = 0;
          local_42 = CONCAT13(1,(uint3)local_42);
        }
        if ((local_42._3_1_ != '\0') &&
           (*(short *)(param_1 + 0x323d) = (short)param_1[0x323d] + 1,
           *(short *)(DAT_005912a4 + 0x9fc + *(short *)((int)param_1 + 0x76) * 0xabc) <=
           (short)param_1[0x323d])) {
          *(undefined2 *)(param_1 + 0x323d) = 0;
        }
        FUN_00475b80(param_1[4],1);
        FUN_00475f70(param_1[4],(&DAT_00595700)[*(short *)((int)param_1 + 0x76)]);
        FUN_00475830(param_1[4],(int)(short)((short)param_1[0x323d] * (short)local_38 + sVar6));
        *(undefined2 *)(param_1[4] + 0xa2) = *(undefined2 *)(*param_1 + 0xa2);
        *(undefined4 *)(param_1[4] + 0xac) = *(undefined4 *)(*param_1 + 0xac);
        *(undefined2 *)(param_1[4] + 0xaa) = *(undefined2 *)(*param_1 + 0xaa);
        *(undefined2 *)(param_1[4] + 0xa4) = *(undefined2 *)(*param_1 + 0xa4);
        *(undefined2 *)(param_1[4] + 0xa6) = *(undefined2 *)(*param_1 + 0xa6);
        *(undefined2 *)(param_1[4] + 0xa8) = *(undefined2 *)(*param_1 + 0xa8);
      }
      if (*param_1 != 0) {
        *(undefined1 *)(*param_1 + 0x17) = 1;
      }
      if (param_1[4] != 0) {
        *(undefined1 *)(param_1[4] + 0x17) = 1;
      }
      if (param_1[1] != 0) {
        *(undefined1 *)(param_1[1] + 0x17) = 1;
      }
      if (param_1[3] != 0) {
        *(undefined1 *)(param_1[3] + 0x17) = 1;
      }
      if (param_1[2] != 0) {
        *(undefined1 *)(param_1[2] + 0x17) = 1;
      }
      if (param_1[5] != 0) {
        *(undefined1 *)(param_1[5] + 0x17) = 1;
      }
      if (*param_1 != 0) {
        local_58 = FUN_00462340(*(undefined4 *)(*param_1 + 0x50));
      }
      if ((local_16 != '\0') && (*(char *)(param_1[4] + 0x14) != '\0')) {
        local_56 = FUN_00462340(*(undefined4 *)(param_1[4] + 0x50));
      }
      if ((local_28 != '\0') && (*(char *)(param_1[1] + 0x14) != '\0')) {
        local_54 = FUN_00462340(*(undefined4 *)(param_1[1] + 0x50));
      }
      if ((local_25 != '\0') && (*(char *)(param_1[3] + 0x14) != '\0')) {
        local_52 = FUN_00462340(*(undefined4 *)(param_1[3] + 0x50));
      }
      if ((local_2a != '\0') && (*(char *)(param_1[2] + 0x14) != '\0')) {
        local_50 = FUN_00462340(*(undefined4 *)(param_1[2] + 0x50));
      }
      if ((local_29 != '\0') && (*(char *)(param_1[5] + 0x14) != '\0')) {
        local_4e = FUN_00462340(*(undefined4 *)(param_1[5] + 0x50));
      }
      sVar13 = -1;
      uVar11 = 0;
      sVar6 = 0;
      do {
        if ((short)uVar11 < (short)*(undefined4 *)(&local_58 + sVar6)) {
          uVar11 = *(undefined4 *)(&local_58 + sVar6);
          sVar13 = sVar6;
        }
        sVar6 = sVar6 + 1;
      } while (sVar6 < 6);
      if (sVar13 == 1) {
        *(undefined1 *)(param_1[4] + 0x17) = 0;
      }
      else if (sVar13 == 2) {
        *(undefined1 *)(param_1[1] + 0x17) = 0;
      }
      else if (sVar13 == 3) {
        *(undefined1 *)(param_1[3] + 0x17) = 0;
      }
      else if (sVar13 == 4) {
        *(undefined1 *)(param_1[2] + 0x17) = 0;
      }
      else if (sVar13 == 5) {
        *(undefined1 *)(param_1[5] + 0x17) = 0;
      }
      else {
        *(undefined1 *)(*param_1 + 0x17) = 0;
      }
    }
    sVar13 = FUN_00462390(*param_1);
    sVar6 = FUN_004623d0(*param_1);
    fVar2 = (float)param_1[7] - *(float *)(DAT_005912a0 + 0x1c);
    fVar3 = fVar2 - (float)(int)ROUND(fVar2);
    if ((int)fVar2 < 0) {
      uVar7 = (ushort)(0 < (int)fVar3);
    }
    else {
      uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
    }
    local_20 = (float)param_1[6] - *(float *)(DAT_005912a0 + 0x18);
    local_14 = (float)(int)ROUND(local_20);
    local_1c = local_20 - (float)(int)local_14;
    if ((int)local_20 < 0) {
      uVar4 = (ushort)(0 < (int)local_1c);
    }
    else {
      uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
    }
    FUN_00475af0(*param_1,(int)(short)((SUB42(local_14,0) + uVar4 + DAT_005997b8) -
                                      (short)((int)(((int)sVar13 + 1U) -
                                                   (uint)((uint)(int)sVar13 < 0x80000000)) >> 1)),
                 (int)(short)(((short)(int)ROUND(fVar2) + uVar7 + DAT_005997ba) -
                             (short)((int)(((int)sVar6 + 1U) - (uint)((uint)(int)sVar6 < 0x80000000)
                                          ) >> 1)));
    if (local_28 != '\0') {
      sVar13 = FUN_00462390(param_1[1]);
      sVar6 = FUN_004623d0(param_1[1]);
      fVar2 = (float)param_1[7] - *(float *)(DAT_005912a0 + 0x1c);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar7 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      local_20 = (float)param_1[6] - *(float *)(DAT_005912a0 + 0x18);
      local_14 = (float)(int)ROUND(local_20);
      local_1c = local_20 - (float)(int)local_14;
      if ((int)local_20 < 0) {
        uVar4 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      FUN_00475af0(param_1[1],
                   (int)(short)((SUB42(local_14,0) + uVar4 + DAT_005997b8) -
                               (short)((int)(((int)sVar13 + 1U) -
                                            (uint)((uint)(int)sVar13 < 0x80000000)) >> 1)),
                   (int)(short)(((short)(int)ROUND(fVar2) + uVar7 + DAT_005997ba) -
                               (short)((int)(((int)sVar6 + 1U) -
                                            (uint)((uint)(int)sVar6 < 0x80000000)) >> 1)));
    }
    if (local_2a != '\0') {
      sVar13 = FUN_00462390(param_1[2]);
      sVar6 = FUN_004623d0(param_1[2]);
      fVar2 = (float)param_1[7] - *(float *)(DAT_005912a0 + 0x1c);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar7 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      local_20 = (float)param_1[6] - *(float *)(DAT_005912a0 + 0x18);
      local_14 = (float)(int)ROUND(local_20);
      local_1c = local_20 - (float)(int)local_14;
      if ((int)local_20 < 0) {
        uVar4 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      FUN_00475af0(param_1[2],
                   (int)(short)((SUB42(local_14,0) + uVar4 + DAT_005997b8) -
                               (short)((int)(((int)sVar13 + 1U) -
                                            (uint)((uint)(int)sVar13 < 0x80000000)) >> 1)),
                   (int)(short)(((short)(int)ROUND(fVar2) + uVar7 + DAT_005997ba) -
                               (short)((int)(((int)sVar6 + 1U) -
                                            (uint)((uint)(int)sVar6 < 0x80000000)) >> 1)));
    }
    if (local_16 != '\0') {
      sVar13 = FUN_00462390(param_1[4]);
      sVar6 = FUN_004623d0(param_1[4]);
      fVar2 = (float)param_1[7] - *(float *)(DAT_005912a0 + 0x1c);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar7 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      local_20 = (float)param_1[6] - *(float *)(DAT_005912a0 + 0x18);
      local_14 = (float)(int)ROUND(local_20);
      local_1c = local_20 - (float)(int)local_14;
      if ((int)local_20 < 0) {
        uVar4 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      FUN_00475af0(param_1[4],
                   (int)(short)((SUB42(local_14,0) + uVar4 + DAT_005997b8) -
                               (short)((int)(((int)sVar13 + 1U) -
                                            (uint)((uint)(int)sVar13 < 0x80000000)) >> 1)),
                   (int)(short)(((short)(int)ROUND(fVar2) + uVar7 + DAT_005997ba) -
                               (short)((int)(((int)sVar6 + 1U) -
                                            (uint)((uint)(int)sVar6 < 0x80000000)) >> 1)));
    }
    if (local_25 != '\0') {
      sVar13 = FUN_00462390(param_1[3]);
      sVar6 = FUN_004623d0(param_1[3]);
      fVar2 = (float)param_1[7] - *(float *)(DAT_005912a0 + 0x1c);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar7 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      local_20 = (float)param_1[6] - *(float *)(DAT_005912a0 + 0x18);
      local_14 = (float)(int)ROUND(local_20);
      local_1c = local_20 - (float)(int)local_14;
      if ((int)local_20 < 0) {
        uVar4 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      FUN_00475af0(param_1[3],
                   (int)(short)((SUB42(local_14,0) + uVar4 + DAT_005997b8) -
                               (short)((int)(((int)sVar13 + 1U) -
                                            (uint)((uint)(int)sVar13 < 0x80000000)) >> 1)),
                   (int)(short)(((short)(int)ROUND(fVar2) + uVar7 + DAT_005997ba) -
                               (short)((int)(((int)sVar6 + 1U) -
                                            (uint)((uint)(int)sVar6 < 0x80000000)) >> 1)));
    }
    if (local_29 != '\0') {
      sVar13 = FUN_00462390(param_1[5]);
      sVar6 = FUN_004623d0(param_1[5]);
      fVar2 = (float)param_1[7] - *(float *)(DAT_005912a0 + 0x1c);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar7 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      local_20 = (float)param_1[6] - *(float *)(DAT_005912a0 + 0x18);
      local_14 = (float)(int)ROUND(local_20);
      local_1c = local_20 - (float)(int)local_14;
      if ((int)local_20 < 0) {
        uVar4 = (ushort)(0 < (int)local_1c);
      }
      else {
        uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
      }
      FUN_00475af0(param_1[5],
                   (int)(short)((SUB42(local_14,0) + uVar4 + DAT_005997b8) -
                               (short)((int)(((int)sVar13 + 1U) -
                                            (uint)((uint)(int)sVar13 < 0x80000000)) >> 1)),
                   (int)(short)(((short)(int)ROUND(fVar2) + uVar7 + DAT_005997ba) -
                               (short)((int)(((int)sVar6 + 1U) -
                                            (uint)((uint)(int)sVar6 < 0x80000000)) >> 1)));
    }
    if ((short)param_1[0x3236] == 0) {
      fVar2 = (float)param_1[0x19];
      if (((byte)(fVar2 < _DAT_00575314 |
                 (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_00575314)) << 10) >> 8)) == 1) &&
         (_DAT_00575310 < fVar2)) {
        param_1[0x19] = (int)((float)param_1[0x19] - _DAT_00575318);
      }
    }
    else {
      fVar2 = _DAT_0057530c;
      if ((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)((int)param_1 + 0x76) * 0xabc) & 1) != 0) {
        fVar2 = _DAT_00575308;
      }
      local_14 = (float)(int)(short)param_1[0x3236] * fVar2 * (float)_DAT_00735448 +
                 (float)param_1[0x19];
      param_1[0x19] = (int)local_14;
      if (((float)param_1[0x19] <= _DAT_00575310) && ((short)param_1[0x3236] < 0)) {
        param_1[0x19] = 0;
        *(undefined2 *)(param_1 + 0x3236) = 0;
      }
      if ((_DAT_00575314 <= (float)param_1[0x19]) && (0 < (short)param_1[0x3236])) {
        param_1[0x19] = 0x42000000;
        *(undefined2 *)(param_1 + 0x3236) = 0;
      }
    }
    if (_DAT_00575310 < (float)param_1[0x19]) {
      cVar5 = FUN_004688e0(param_1);
      if (cVar5 != '\0') {
        *(undefined2 *)(param_1 + 0x3236) = 0xfffe;
      }
      if ((float)param_1[0x19] < _DAT_00575314) {
        if (*param_1 != 0) {
          local_20 = (float)param_1[0x19] / _DAT_00575374;
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar6 = SUB42(local_14,0) + uVar7;
          sVar10 = sVar6 * 2 + 1;
          sVar13 = FUN_004683b0((int)sVar10);
          sVar13 = sVar6 - sVar13;
          sVar10 = FUN_004683b0((int)sVar10);
          sVar6 = sVar6 - sVar10;
          local_34 = (int)sVar6;
          local_38 = (int)sVar13;
          FUN_004b8d50(*param_1 + 0x1a,local_38,local_34);
          if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
            *(undefined2 *)(*param_1 + 0xa2) = 0x20;
          }
          else {
            *(undefined2 *)(*param_1 + 0xa2) = 0x10;
          }
          fVar2 = (float)local_3e - (float)param_1[0x19];
          fVar3 = fVar2 - (float)(int)ROUND(fVar2);
          if ((int)fVar2 < 0) {
            uVar7 = (ushort)(0 < (int)fVar3);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
          }
          *(ushort *)(*param_1 + 0xa4) = (short)(int)ROUND(fVar2) + uVar7;
          fVar2 = (float)uStack_3c - (float)param_1[0x19];
          fVar3 = fVar2 - (float)(int)ROUND(fVar2);
          if ((int)fVar2 < 0) {
            uVar7 = (ushort)(0 < (int)fVar3);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
          }
          *(ushort *)(*param_1 + 0xa6) = (short)(int)ROUND(fVar2) + uVar7;
          local_20 = (float)(local_42 & 0xffff) - (float)param_1[0x19];
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          *(ushort *)(*param_1 + 0xa8) = SUB42(local_14,0) + uVar7;
          iVar12 = *param_1;
          if (*(short *)(iVar12 + 0xa4) < 2) {
            if (local_3e < 0x10) {
              *(undefined2 *)(iVar12 + 0xa4) = 0;
            }
            else {
              *(undefined2 *)(iVar12 + 0xa4) = 2;
            }
          }
          iVar12 = *param_1;
          if (*(short *)(iVar12 + 0xa6) < 2) {
            if (uStack_3c < 0x10) {
              *(undefined2 *)(iVar12 + 0xa6) = 0;
            }
            else {
              *(undefined2 *)(iVar12 + 0xa6) = 2;
            }
          }
          iVar12 = *param_1;
          if (*(short *)(iVar12 + 0xa8) < 2) {
            if ((ushort)local_42 < 0x10) {
              *(undefined2 *)(iVar12 + 0xa8) = 0;
            }
            else {
              *(undefined2 *)(iVar12 + 0xa8) = 2;
            }
          }
          if ((local_16 != '\0') && (param_1[4] != 0)) {
            FUN_004b8d50(param_1[4] + 0x1a,local_38,local_34);
            *(undefined2 *)(param_1[4] + 0xa2) = *(undefined2 *)(*param_1 + 0xa2);
            *(undefined2 *)(param_1[4] + 0xa4) = *(undefined2 *)(*param_1 + 0xa4);
            *(undefined2 *)(param_1[4] + 0xa6) = *(undefined2 *)(*param_1 + 0xa6);
            *(undefined2 *)(param_1[4] + 0xa8) = *(undefined2 *)(*param_1 + 0xa8);
          }
          if ((local_28 != '\0') && (param_1[1] != 0)) {
            FUN_004b8d50(param_1[1] + 0x1a,local_38,local_34);
            *(undefined2 *)(param_1[1] + 0xa2) = 0x20;
            fVar2 = _DAT_00575314 - (float)param_1[0x19];
            sVar10 = *(short *)(param_1[1] + 0xa4);
            fVar3 = (float)(int)sVar10;
            if ((byte)(fVar3 < fVar2 |
                      (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) == 1) {
              fVar2 = (float)(int)sVar10;
            }
            fVar3 = fVar2 - (float)(int)ROUND(fVar2);
            if ((int)fVar2 < 0) {
              uVar7 = (ushort)(0 < (int)fVar3);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
            }
            *(ushort *)(param_1[1] + 0xa4) = (short)(int)ROUND(fVar2) + uVar7;
            fVar2 = _DAT_00575314 - (float)param_1[0x19];
            sVar10 = *(short *)(param_1[1] + 0xa6);
            fVar3 = (float)(int)sVar10;
            if ((byte)(fVar3 < fVar2 |
                      (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) == 1) {
              fVar2 = (float)(int)sVar10;
            }
            fVar3 = fVar2 - (float)(int)ROUND(fVar2);
            if ((int)fVar2 < 0) {
              uVar7 = (ushort)(0 < (int)fVar3);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
            }
            *(ushort *)(param_1[1] + 0xa6) = (short)(int)ROUND(fVar2) + uVar7;
            local_20 = _DAT_00575314 - (float)param_1[0x19];
            sVar10 = *(short *)(param_1[1] + 0xa8);
            fVar2 = (float)(int)sVar10;
            if ((byte)(fVar2 < local_20 |
                      (byte)((ushort)((ushort)(NAN(fVar2) || NAN(local_20)) << 10) >> 8)) == 1) {
              local_20 = (float)(int)sVar10;
            }
            local_14 = (float)(int)ROUND(local_20);
            local_1c = local_20 - (float)(int)local_14;
            if ((int)local_20 < 0) {
              uVar7 = (ushort)(0 < (int)local_1c);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
            }
            *(ushort *)(param_1[1] + 0xa8) = SUB42(local_14,0) + uVar7;
          }
          if ((local_2a != '\0') && (param_1[2] != 0)) {
            FUN_004b8d50(param_1[2] + 0x1a,local_38,local_34);
            *(undefined2 *)(param_1[2] + 0xa2) = 0x20;
            fVar2 = _DAT_00575314 - (float)param_1[0x19];
            sVar10 = *(short *)(param_1[2] + 0xa4);
            fVar3 = (float)(int)sVar10;
            if ((byte)(fVar3 < fVar2 |
                      (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) == 1) {
              fVar2 = (float)(int)sVar10;
            }
            fVar3 = fVar2 - (float)(int)ROUND(fVar2);
            if ((int)fVar2 < 0) {
              uVar7 = (ushort)(0 < (int)fVar3);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
            }
            *(ushort *)(param_1[2] + 0xa4) = (short)(int)ROUND(fVar2) + uVar7;
            fVar2 = _DAT_00575314 - (float)param_1[0x19];
            sVar10 = *(short *)(param_1[2] + 0xa6);
            fVar3 = (float)(int)sVar10;
            if ((byte)(fVar3 < fVar2 |
                      (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)) == 1) {
              fVar2 = (float)(int)sVar10;
            }
            fVar3 = fVar2 - (float)(int)ROUND(fVar2);
            if ((int)fVar2 < 0) {
              uVar7 = (ushort)(0 < (int)fVar3);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
            }
            *(ushort *)(param_1[2] + 0xa6) = (short)(int)ROUND(fVar2) + uVar7;
            local_20 = _DAT_00575314 - (float)param_1[0x19];
            sVar10 = *(short *)(param_1[2] + 0xa8);
            fVar2 = (float)(int)sVar10;
            if ((byte)(fVar2 < local_20 |
                      (byte)((ushort)((ushort)(NAN(fVar2) || NAN(local_20)) << 10) >> 8)) == 1) {
              local_20 = (float)(int)sVar10;
            }
            local_14 = (float)(int)ROUND(local_20);
            local_1c = local_20 - (float)(int)local_14;
            if ((int)local_20 < 0) {
              uVar7 = (ushort)(0 < (int)local_1c);
            }
            else {
              uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
            }
            *(ushort *)(param_1[2] + 0xa8) = SUB42(local_14,0) + uVar7;
          }
        }
      }
      else {
        if (*(short *)((int)param_1 + 0x86) == 0) {
          *(undefined2 *)(*param_1 + 0xa2) = 0x1e;
        }
        else if ((*(short *)(DAT_005912a0 + 0xc91c) == 1) || (*(short *)((int)param_1 + 0x9a) == 0))
        {
          *(undefined2 *)(*param_1 + 0xa2) = 0x1e;
        }
        else {
          *(undefined2 *)(*param_1 + 0xa2) = 0x40;
        }
        if (local_3e < 0x10) {
          *(undefined2 *)(*param_1 + 0xa4) = 0;
        }
        else {
          *(undefined2 *)(*param_1 + 0xa4) = 2;
        }
        if (uStack_3c < 0x10) {
          *(undefined2 *)(*param_1 + 0xa6) = 0;
        }
        else {
          *(undefined2 *)(*param_1 + 0xa6) = 2;
        }
        if ((ushort)local_42 < 0x10) {
          *(undefined2 *)(*param_1 + 0xa8) = 0;
        }
        else {
          *(undefined2 *)(*param_1 + 0xa8) = 2;
        }
        if (local_16 != '\0') {
          *(undefined2 *)(param_1[4] + 0xa2) = *(undefined2 *)(*param_1 + 0xa2);
        }
        if (local_28 != '\0') {
          FUN_00475b80(param_1[1],0);
        }
        if (local_2a != '\0') {
          FUN_00475b80(param_1[2],0);
        }
        if (local_29 != '\0') {
          FUN_00475b80(param_1[5],0);
        }
        sVar6 = 0;
        sVar13 = 0;
      }
      if ((local_25 != '\0') && (iVar12 = param_1[3], iVar12 != 0)) {
        if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
          FUN_00475b80(iVar12,0);
        }
        else {
          FUN_004b8d50(iVar12 + 0x1a,(int)sVar13,(int)sVar6);
          *(undefined2 *)(param_1[3] + 0xa2) = 0x20;
          fVar2 = _DAT_00575324 - (float)param_1[0x19];
          sVar13 = *(short *)(param_1[3] + 0xa4);
          fVar3 = (float)(int)sVar13;
          if ((byte)(fVar3 < fVar2 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)
                    ) == 1) {
            fVar2 = (float)(int)sVar13;
          }
          fVar3 = fVar2 - (float)(int)ROUND(fVar2);
          if ((int)fVar2 < 0) {
            uVar7 = (ushort)(0 < (int)fVar3);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
          }
          *(ushort *)(param_1[3] + 0xa4) = (short)(int)ROUND(fVar2) + uVar7;
          fVar2 = _DAT_00575324 - (float)param_1[0x19];
          sVar13 = *(short *)(param_1[3] + 0xa6);
          fVar3 = (float)(int)sVar13;
          if ((byte)(fVar3 < fVar2 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar2)) << 10) >> 8)
                    ) == 1) {
            fVar2 = (float)(int)sVar13;
          }
          fVar3 = fVar2 - (float)(int)ROUND(fVar2);
          if ((int)fVar2 < 0) {
            uVar7 = (ushort)(0 < (int)fVar3);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)fVar3);
          }
          *(ushort *)(param_1[3] + 0xa6) = (short)(int)ROUND(fVar2) + uVar7;
          local_20 = _DAT_00575324 - (float)param_1[0x19];
          sVar13 = *(short *)(param_1[3] + 0xa8);
          fVar2 = (float)(int)sVar13;
          if ((byte)(fVar2 < local_20 |
                    (byte)((ushort)((ushort)(NAN(fVar2) || NAN(local_20)) << 10) >> 8)) == 1) {
            local_20 = (float)(int)sVar13;
          }
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar7 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar7 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          *(ushort *)(param_1[3] + 0xa8) = SUB42(local_14,0) + uVar7;
        }
      }
    }
    if (local_43 != '\0') {
      iVar12 = *param_1;
      if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
        FUN_00475b80(iVar12,0);
      }
      iVar12 = param_1[4];
      if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
        FUN_00475b80(iVar12,0);
      }
      iVar12 = param_1[2];
      if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
        FUN_00475b80(iVar12,0);
      }
      iVar12 = param_1[3];
      if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
        FUN_00475b80(iVar12,0);
      }
      iVar12 = param_1[1];
      if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
        FUN_00475b80(iVar12,0);
      }
      iVar12 = param_1[5];
      if ((iVar12 != 0) && (*(char *)(iVar12 + 0x14) != '\0')) {
        FUN_00475b80(iVar12,0);
      }
    }
    cVar5 = FUN_004688e0(param_1);
    if ((cVar5 != '\0') && (*(short *)((int)param_1 + 0x76) != 0x2ff)) {
      fVar2 = (float)param_1[0xf];
      if (fVar2 <= _DAT_00575310) {
        local_14 = (float)(int)*(short *)(DAT_005912a4 + 0x10 +
                                         *(short *)((int)param_1 + 0x76) * 0xabc);
        param_1[0xf] = (int)(float)(int)local_14;
        if (*(short *)((int)param_1 + 0x86) == 0) {
          param_1[0xf] = (int)((float)param_1[0xf] * _DAT_00575378);
        }
      }
      else if (DAT_0057531c < fVar2) {
        if ((byte)(fVar2 < _DAT_00575320 |
                  (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_00575320)) << 10) >> 8)) == 1) {
          uVar7 = 1;
        }
        else if ((byte)(fVar2 < _DAT_00575324 |
                       (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_00575324)) << 10) >> 8)) == 1
                ) {
          uVar7 = 2;
        }
        else if ((byte)(fVar2 < _DAT_00575328 |
                       (byte)((ushort)((ushort)(NAN(fVar2) || NAN(_DAT_00575328)) << 10) >> 8)) == 1
                ) {
          uVar7 = 4;
        }
        else {
          uVar7 = 8;
        }
        sVar13 = FUN_004683b0(uVar7);
        if (sVar13 == 0) {
          sVar13 = FUN_00462390(*param_1);
          local_20 = (float)(int)sVar13 * (float)_DAT_00575330;
          local_14 = (float)(int)ROUND(local_20);
          local_1c = local_20 - (float)(int)local_14;
          if ((int)local_20 < 0) {
            uVar4 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar13 = SUB42(local_14,0) + uVar4;
          if (sVar13 < 1) {
            sVar13 = 1;
          }
          sVar6 = FUN_004683b0((int)(short)(sVar13 * 2));
          local_14 = (float)(int)sVar13;
          local_4c = ((float)(int)sVar6 + (float)param_1[6]) - (float)(int)local_14;
          sVar6 = FUN_004683b0((int)(short)(sVar13 * 2));
          local_14 = (float)(int)sVar13;
          local_48 = ((float)(int)sVar6 + (float)param_1[7]) - (float)(int)local_14;
          if ((uVar7 < 3) &&
             (0x3b < *(short *)(DAT_005912a4 + 0x10 + *(short *)((int)param_1 + 0x76) * 0xabc))) {
            FUN_004683b0(2);
          }
          sVar13 = FUN_004683b0(4);
          if (sVar13 != 0) {
            sVar6 = *(short *)(DAT_005912a4 + 0xa1c + *(short *)((int)param_1 + 0x76) * 0xabc);
          }
          else {
            sVar6 = *(short *)(DAT_005912a4 + 0xa1c + *(short *)((int)param_1 + 0x76) * 0xabc);
          }
          FUN_004211d0(local_4c,local_48,(int)sVar6,0,sVar13 == 0);
        }
      }
      else {
        if (*(short *)((int)param_1 + 0x86) == 0) {
          sVar13 = FUN_004d6770(DAT_00591a7c);
          if (sVar13 != 0) {
            FUN_004d67d0(DAT_00591a7c);
          }
          sVar13 = FUN_004d6770(DAT_00591550);
          if (sVar13 != 0) {
            FUN_004d67d0(DAT_00591550);
          }
          sVar13 = FUN_004d6770(DAT_00591554);
          if (sVar13 != 0) {
            FUN_004d67d0(DAT_00591554);
          }
          sVar13 = FUN_004d6770(DAT_00591558);
          if (sVar13 != 0) {
            FUN_004d67d0(DAT_00591558);
          }
        }
        iVar12 = *(short *)((int)param_1 + 0x76) * 0xabc;
        if ((*(ushort *)(iVar12 + 0x9e8 + DAT_005912a4) & 0x400) == 0) {
          if (*(short *)(iVar12 + 0x9ee + DAT_005912a4) < 100) {
            sVar13 = 0;
            local_30 = 0;
            local_24 = 1.4013e-45;
          }
          else {
            sVar13 = *(short *)(iVar12 + 0x9ee + DAT_005912a4);
            fVar2 = (float)(int)sVar13 * (float)_DAT_00575380 + (float)_DAT_00575388;
            fVar3 = fVar2 - (float)(int)ROUND(fVar2);
            if ((int)fVar2 < 0) {
              uVar8 = (uint)(0 < (int)fVar3);
            }
            else {
              uVar8 = -(uint)(0x80000000 < (uint)fVar3);
            }
            local_30 = (int)ROUND(fVar2) + uVar8;
            local_24 = 1.05097e-42;
            local_20 = (float)(int)sVar13 * (float)_DAT_00575390 + (float)_DAT_00575398;
            local_14 = (float)(int)ROUND(local_20);
            local_1c = local_20 - (float)(int)local_14;
            if ((int)local_20 < 0) {
              sVar13 = SUB42(local_14,0) + (ushort)(0 < (int)local_1c);
            }
            else {
              sVar13 = SUB42(local_14,0) - (ushort)(0x80000000 < (uint)local_1c);
            }
          }
          if (0 < (short)local_30) {
            sVar6 = 0;
            iVar12 = 0;
            do {
              if ((sVar6 != *(short *)((int)param_1 + 0x86)) &&
                 (*(char *)(DAT_005912a0 + 0xb8 + iVar12) != '\0')) {
                local_14 = (float)(int)(short)local_30;
                if ((ABS(*(float *)(DAT_005912a0 + 0x18 + iVar12) - (float)param_1[6]) <=
                     (float)(int)local_14) &&
                   ((local_14 = (float)(int)(short)local_30,
                    ABS(*(float *)(DAT_005912a0 + 0x1c + iVar12) - (float)param_1[7]) <=
                    (float)(int)local_14 && ((short)param_1[0x3234] != 0x3ff)))) {
                  FUN_004192d0(DAT_005912a0 + iVar12,param_1 + 6,(int)local_24._0_2_,(int)sVar13,
                               (int)sVar13,(int)*(short *)((int)param_1 + 0x86),0,0,1,1,0,0);
                }
              }
              sVar6 = sVar6 + 1;
              iVar12 = iVar12 + 0xc948;
            } while (sVar6 < 0x40);
          }
        }
        sVar13 = *(short *)((int)param_1 + 0xc8d2);
        if ((sVar13 != -1) && (*(short *)((int)param_1 + 0x86) != 0)) {
          iVar12 = sVar13 * 0x14;
          if ((((*(char *)(DAT_005914b8 + iVar12) != '\0') &&
               (iVar14 = sVar13 * 0x8e6, *(short *)(iVar14 + 0x26 + DAT_005914b4) == 0)) &&
              ((sVar13 = *(short *)(iVar14 + 10 + DAT_005914b4), sVar13 == 1 ||
               ((((sVar13 == 2 && (*(char *)((int)param_1 + 0xb9) == '\0')) ||
                 ((sVar13 == 5 && (*(char *)((int)param_1 + 0xb9) == '\0')))) || (sVar13 == 3))))))
             && ((*(char *)(iVar12 + 3 + DAT_005914b8) == '\0' &&
                 ((*(ushort *)(iVar12 + 4 + DAT_005914b8) & 0x400) == 0)))) {
            FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
            FUN_004b8ca0(local_158,0x7d2,0x11c);
            FUN_0047e2d0(local_158,0xf0,0,0xc,&DAT_00733b44,0,0);
            FUN_00440bf0((int)*(short *)((int)param_1 + 0xc8d2));
          }
          psVar1 = (short *)(DAT_005914b4 + 0x26 + *(short *)((int)param_1 + 0xc8d2) * 0x8e6);
          *psVar1 = *psVar1 + 1;
          iVar12 = *(short *)((int)param_1 + 0xc8d2) * 0x8e6;
          if (0 < *(short *)(iVar12 + 6 + DAT_005914b4)) {
            psVar1 = (short *)(iVar12 + 6 + DAT_005914b4);
            *psVar1 = *psVar1 + -1;
          }
        }
        if ((((*(short *)((int)param_1 + 0x9a) == 0) && ((short)param_1[0x22] == 6)) &&
            (*(short *)((int)param_1 + 0xc8d2) == -1)) &&
           (*(short *)(DAT_005912a4 + 0x12 + *(short *)((int)param_1 + 0x76) * 0xabc) < 3)) {
          FUN_00469810((int)*(short *)((int)param_1 + 0x86));
          FUN_00462ec0();
          DAT_00596d22 = 1;
        }
        sVar13 = (short)param_1[0x3234];
        if (sVar13 != -1) {
          if (sVar13 == 0x3fe) {
            sVar13 = FUN_004683b0(8);
            if (sVar13 == 0) {
              *(undefined1 *)(DAT_005912d4 + 0x620 + (short)param_1[0x3234] * 0x794) = 0;
            }
          }
          else if ((*(ushort *)(sVar13 * 0x794 + 0x14 + DAT_005912d4) & 2) == 0) {
            *(undefined1 *)(sVar13 * 0x794 + 0x620 + DAT_005912d4) = 0;
          }
        }
        FUN_004211d0(param_1[6],param_1[7],
                     (int)*(short *)(DAT_005912a4 + 0xa1e + *(short *)((int)param_1 + 0x76) * 0xabc)
                     ,(int)(short)local_30,1);
        FUN_00475b80(*param_1,0);
        *(undefined1 *)(param_1 + 0x2e) = 0;
        *(undefined2 *)((int)param_1 + 0x9a) = 0xffff;
      }
    }
  }
  else if (DAT_00596d3b == '\0') {
    *(undefined1 *)(param_1 + 0x2e) = 0;
    *(undefined2 *)((int)param_1 + 0x9a) = 0xffff;
  }
  if (((char)param_1[0x2e] == '\0') || ((short)param_1[0x1d] != *(short *)(DAT_005912a0 + 0x74))) {
    *(undefined2 *)((int)param_1 + 0xc91e) = 0xffff;
    *(undefined2 *)(param_1 + 0x3247) = *(undefined2 *)((int)param_1 + 0xc91e);
    *(undefined2 *)(param_1 + 0x3248) = 0xffff;
  }
  else {
    sVar13 = 0;
    do {
      iVar12 = (int)sVar13;
      if (*(short *)((int)param_1 + iVar12 * 2 + 0xc91c) < 0) {
        cVar5 = FUN_004652a0(param_1,(int)sVar13);
        if (cVar5 == '\0') {
          *(undefined2 *)((int)param_1 + iVar12 * 2 + 0xc91c) = 0;
        }
        else {
          *(undefined2 *)((int)param_1 + iVar12 * 2 + 0xc91c) = 1;
        }
      }
      sVar13 = sVar13 + 1;
    } while (sVar13 < 2);
    if ((short)param_1[0x3248] < 0) {
      cVar5 = FUN_00464f60(param_1);
      if (cVar5 == '\0') {
        *(undefined2 *)(param_1 + 0x3248) = 0;
      }
      else {
        *(undefined2 *)(param_1 + 0x3248) = 1;
      }
    }
  }
  return;
}

