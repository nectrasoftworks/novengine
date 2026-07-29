/* Auto-exported reference decomp of FUN_00435830 @ 00435830
 * Do NOT paste into novengine.
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00435830(int *param_1)

{
  float fVar1;
  ushort uVar2;
  float fVar3;
  bool bVar4;
  ushort uVar5;
  char cVar6;
  byte bVar7;
  int iVar8;
  short sVar9;
  short sVar10;
  int iVar11;
  float local_2c;
  float local_28;
  int local_20;
  float local_1c;
  float local_18;
  float local_14;
  
  if ((*(short *)((int)param_1 + 0x2e) != *(short *)(DAT_005912a0 + 0x74)) ||
     ((float)param_1[5] <= _DAT_00575310)) {
    if ((*(short *)((int)param_1 + 0x2e) == *(short *)(DAT_005912a0 + 0x74)) &&
       ((_DAT_005754b8 < (float)param_1[5] && (*(char *)(*param_1 + 0x14) != '\0')))) {
      iVar11 = (short)param_1[10] * 200;
      if ((0 < *(short *)(iVar11 + 0x7a + DAT_005912b4)) &&
         ((*(ushort *)(iVar11 + 0x22 + DAT_005912b4) & 0x20) == 0)) {
        FUN_00420d30(param_1,(int)*(short *)((int)param_1 + 0x2a));
      }
      iVar11 = (short)param_1[10] * 200;
      if ((*(ushort *)(iVar11 + 0x20 + DAT_005912b4) & 0x8000) == 0) {
        if (0 < *(short *)(iVar11 + 0x14 + DAT_005912b4)) {
          FUN_00421500(param_1[1],param_1[2],0,0,0);
        }
      }
      else {
        FUN_004211d0(param_1[1],param_1[2],(int)*(short *)(iVar11 + 0x14 + DAT_005912b4),
                     (int)*(short *)(iVar11 + 0x18 + DAT_005912b4),1);
        iVar11 = (short)param_1[10] * 200;
        if ((0 < *(short *)(iVar11 + 0x18 + DAT_005912b4)) &&
           ((*(ushort *)(iVar11 + 0x22 + DAT_005912b4) & 0x400) == 0)) {
          local_20 = 0;
          iVar11 = 0;
          do {
            bVar4 = true;
            if (((short)local_20 == (short)param_1[0xb]) &&
               (((*(ushort *)(DAT_005912b4 + 0x20 + (short)param_1[10] * 200) & 0x100) != 0 ||
                ((short)param_1[0xb] != 0)))) {
              bVar4 = false;
            }
            if (((*(char *)(DAT_005912a0 + 0xb8 + iVar11) != '\0') && (bVar4)) &&
               ((*(ushort *)
                  (DAT_005912a4 + 0x9e8 + *(short *)(DAT_005912a0 + 0x76 + iVar11) * 0xabc) & 0x400)
                == 0)) {
              local_2c = ABS(*(float *)(DAT_005912a0 + 0x18 + iVar11) - (float)param_1[1]);
              local_28 = ABS(*(float *)(DAT_005912a0 + 0x1c + iVar11) - (float)param_1[2]);
              iVar8 = (short)param_1[10] * 200;
              sVar9 = *(short *)(DAT_005912b4 + 0x18 + iVar8);
              local_1c = (float)(int)sVar9;
              if ((local_2c <= (float)(int)local_1c) &&
                 (local_1c = (float)(int)sVar9, local_28 <= (float)(int)local_1c)) {
                local_18 = *(float *)(DAT_005912b4 + 0x30 + iVar8);
                local_1c = (float)(int)ROUND(local_18);
                local_14 = local_18 - (float)(int)local_1c;
                if ((int)local_18 < 0) {
                  uVar2 = (ushort)(0 < (int)local_14);
                }
                else {
                  uVar2 = -(ushort)(0x80000000 < (uint)local_14);
                }
                FUN_004192d0(DAT_005912a0 + iVar11,param_1 + 1,
                             (int)*(short *)(DAT_005912b4 + 0x10 + iVar8),
                             (int)*(short *)(DAT_005912b4 + 2 + iVar8),
                             (int)*(short *)(DAT_005912b4 + 4 + iVar8),(int)(short)param_1[0xb],0,0,
                             (char)param_1[0x11],0,
                             (byte)*(undefined2 *)(DAT_005912b4 + 0x20 + iVar8) & 0x20,
                             (int)(short)(SUB42(local_1c,0) + uVar2));
                FUN_0046f3f0(DAT_005912a0 + iVar11,(short)param_1[10] * 200 + DAT_005912b4,
                             param_1 + 1);
              }
            }
            iVar11 = iVar11 + 0xc948;
            local_20 = local_20 + 1;
          } while ((short)local_20 < 0x40);
        }
      }
    }
    param_1[5] = -0x40000000;
    FUN_00475b80(*param_1,0);
  }
  else {
    if (((short)param_1[0xb] < -1) || (0x3f < (short)param_1[0xb])) {
      *(undefined2 *)(param_1 + 0xb) = 0xffff;
    }
    sVar9 = (short)param_1[10];
    if ((sVar9 < 0) || (0xff < sVar9)) {
      param_1[5] = -0x40800000;
      return;
    }
    if (*(short *)(DAT_005912b4 + 6 + sVar9 * 200) == 9) {
      *(undefined2 *)((int)param_1 + 0x2a) = 0xffff;
    }
    else {
      sVar9 = *(short *)((int)param_1 + 0x2a);
      if ((sVar9 < 0) || (0x3f < sVar9)) {
        *(undefined2 *)((int)param_1 + 0x2a) = 0xffff;
      }
      else if (((short)param_1[0xc] == 0) &&
              (*(char *)(DAT_005912a0 + 0xb8 + sVar9 * 0xc948) == '\0')) {
        *(undefined2 *)(param_1 + 0xc) = 0x3e6;
        *(undefined2 *)((int)param_1 + 0x2a) = 0xffff;
      }
    }
    iVar11 = (short)param_1[10] * 200;
    bVar4 = false;
    if ((((*(short *)(iVar11 + 6 + DAT_005912b4) == 1) && ((short)param_1[0xb] != -1)) &&
        (0 < *(short *)((int)param_1 + 0x2a))) &&
       (((short)param_1[0xc] == 0 &&
        (local_1c = (float)(int)*(short *)(DAT_005912b4 + iVar11),
        (byte)(_DAT_00735448 * _DAT_005754c0 < (double)(int)local_1c - (double)(float)param_1[5] |
              (byte)((ushort)((ushort)(NAN(_DAT_00735448 * _DAT_005754c0) ||
                                      NAN((double)(int)local_1c - (double)(float)param_1[5])) << 10)
                    >> 8)) == 1)))) {
      bVar4 = true;
    }
    if (DAT_00596d3b == '\0') {
      local_1c = (float)param_1[5] - (float)_DAT_00735448;
      param_1[5] = (int)local_1c;
    }
    if (DAT_00596d29 == '\0') {
      if ((float)param_1[5] <= _DAT_00575310) {
        param_1[5] = -0x40800000;
      }
    }
    else {
      param_1[5] = -0x39060000;
    }
    if (DAT_00596d3b == '\0') {
      FUN_00431530(param_1);
      param_1[1] = (int)((float)param_1[3] * (float)_DAT_00735448 + (float)param_1[1]);
      param_1[2] = (int)((float)param_1[4] * (float)_DAT_00735448 + (float)param_1[2]);
    }
    if (((((DAT_00596d3b == '\0') && (!bVar4)) &&
         ((sVar9 = (short)param_1[0xb], sVar9 != -1 &&
          (((iVar11 = (short)param_1[10] * 200, *(short *)(iVar11 + 6 + DAT_005912b4) == 1 &&
            (0 < *(short *)((int)param_1 + 0x2a))) && ((short)param_1[0xc] == 0)))))) &&
        ((iVar8 = *(short *)((int)param_1 + 0x2a) * 0xc948,
         *(short *)(iVar8 + 0x9a + DAT_005912a0) != 0 && (sVar9 < 1)))) &&
       ((sVar9 < 0x40 &&
        ((local_1c = (float)(int)*(short *)(DAT_005912b4 + iVar11),
         (byte)(_DAT_00735448 * _DAT_005754c0 < (double)(int)local_1c - (double)(float)param_1[5] |
               (byte)((ushort)((ushort)(NAN(_DAT_00735448 * _DAT_005754c0) ||
                                       NAN((double)(int)local_1c - (double)(float)param_1[5])) << 10
                              ) >> 8)) == 1 &&
         (cVar6 = FUN_0046d190(DAT_005912a0 + iVar8,sVar9 * 0xc948 + DAT_005912a0), cVar6 == '\0')))
        ))) {
      local_18 = *(float *)(DAT_005912b4 + 0x30 + (short)param_1[10] * 200);
      local_1c = (float)(int)ROUND(local_18);
      iVar11 = *(short *)((int)param_1 + 0x2a) * 0xc948 + DAT_005912a0;
      local_14 = local_18 - (float)(int)local_1c;
      if ((int)local_18 < 0) {
        uVar2 = (ushort)(0 < (int)local_14);
      }
      else {
        uVar2 = -(ushort)(0x80000000 < (uint)local_14);
      }
      FUN_004192d0(iVar11,iVar11 + 0x18,0,0xffff8300,0xffff8300,(int)(short)param_1[0xb],1,1,1,1,0,
                   (int)(short)(SUB42(local_1c,0) + uVar2));
    }
    if ((*(ushort *)(DAT_005912b4 + 0x20 + (short)param_1[10] * 200) & 1) == 0) {
      local_18 = ((float)*(int *)(*param_1 + 0x54) * (float)param_1[8]) / (float)_DAT_00575300;
      local_1c = (float)(int)ROUND(local_18);
      local_14 = local_18 - (float)(int)local_1c;
      if ((int)local_18 < 0) {
        sVar9 = SUB42(local_1c,0) + (ushort)(0 < (int)local_14);
      }
      else {
        sVar9 = SUB42(local_1c,0) - (ushort)(0x80000000 < (uint)local_14);
      }
    }
    else {
      sVar9 = (short)param_1[0xd];
      param_1[7] = (int)((float)param_1[7] + (float)_DAT_00735448);
      sVar10 = *(short *)(DAT_005912b4 + 0x72 + (short)param_1[10] * 200);
      local_1c = (float)(int)sVar10;
      fVar3 = (float)(int)local_1c;
      fVar1 = (float)param_1[7];
      bVar7 = fVar3 < fVar1 | (byte)((ushort)((ushort)(NAN(fVar3) || NAN(fVar1)) << 10) >> 8) |
              (byte)((ushort)((ushort)(fVar3 == fVar1) << 0xe) >> 8);
      if (((bVar7 == 1) || (bVar7 == 0x40)) || (sVar10 < 1)) {
        *(short *)(param_1 + 0xd) = (short)param_1[0xd] + 1;
        param_1[7] = 0;
      }
      if (*(int *)(*param_1 + 0x54) <= (int)(short)param_1[0xd]) {
        if ((*(ushort *)(DAT_005912b4 + 0x22 + (short)param_1[10] * 200) & 2) == 0) {
          *(undefined2 *)(param_1 + 0xd) = 0;
        }
        else {
          *(short *)(param_1 + 0xd) = (short)*(int *)(*param_1 + 0x54) + -1;
        }
      }
      iVar11 = (short)param_1[10] * 200;
      uVar2 = *(ushort *)(iVar11 + 0x22 + DAT_005912b4);
      if ((((uVar2 & 1) != 0) &&
          (local_1c = (float)((int)*(short *)(DAT_005912b4 + iVar11) -
                             (int)*(short *)(iVar11 + 0x1c + DAT_005912b4)),
          (byte)((float)(int)local_1c < (float)param_1[5] |
                (byte)((ushort)((ushort)(NAN((float)(int)local_1c) || NAN((float)param_1[5])) << 10)
                      >> 8)) == 1)) && (sVar9 = 0, (uVar2 & 2) != 0)) {
        *(undefined2 *)(param_1 + 0xd) = 0;
      }
    }
    iVar11 = *(int *)(*param_1 + 0x54);
    if (iVar11 <= sVar9) {
      sVar9 = (short)iVar11 + -1;
    }
    if (sVar9 < 0) {
      sVar9 = 0;
    }
    FUN_00475b80(*param_1,DAT_00596d29 == '\0');
    FUN_00475830(*param_1,(int)sVar9);
    *(undefined2 *)(*param_1 + 0xa2) = 0;
    *(undefined2 *)(*param_1 + 0xa4) = 0;
    *(undefined2 *)(*param_1 + 0xa6) = 0;
    *(undefined2 *)(*param_1 + 0xa8) = 0;
    *(undefined2 *)(*param_1 + 0xaa) = 0;
    iVar11 = (short)param_1[10] * 200;
    if ((*(short *)(iVar11 + 0xb8 + DAT_005912b4) < 0) &&
       (fVar1 = (float)param_1[9],
       (byte)(fVar1 < _DAT_00575314 |
             (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575314)) << 10) >> 8)) == 1)) {
      if (((*(ushort *)(iVar11 + 0x24 + DAT_005912b4) & 2) == 0) ||
         (*(short *)(DAT_00596d10 + 0xc4) < 0x10)) {
        fVar1 = _DAT_00575314 - fVar1;
        fVar3 = fVar1 - (float)(int)ROUND(fVar1);
        if ((int)fVar1 < 0) {
          uVar2 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar2 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        *(ushort *)(*param_1 + 0xa2) = (short)(int)ROUND(fVar1) + uVar2;
        param_1[9] = (int)((float)param_1[9] -
                          (float)(int)*(short *)(DAT_005912b4 + 0xb8 + (short)param_1[10] * 200) *
                          (float)_DAT_00735448);
      }
      else {
        *(undefined2 *)(*param_1 + 0xa2) = 0x20;
        fVar1 = (float)param_1[9];
        fVar3 = fVar1 - (float)(int)ROUND(fVar1);
        if ((int)fVar1 < 0) {
          uVar2 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar2 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        iVar11 = *param_1;
        *(ushort *)(iVar11 + 0xa8) = (short)(int)ROUND(fVar1) + uVar2;
        iVar8 = *param_1;
        *(undefined2 *)(iVar8 + 0xa6) = *(undefined2 *)(iVar11 + 0xa8);
        *(undefined2 *)(*param_1 + 0xa4) = *(undefined2 *)(iVar8 + 0xa6);
      }
    }
    iVar11 = (short)param_1[10] * 200;
    if ((0 < *(short *)(iVar11 + 0xb8 + DAT_005912b4)) &&
       ((byte)((float)param_1[5] < _DAT_00575314 |
              (byte)((ushort)((ushort)(NAN((float)param_1[5]) || NAN(_DAT_00575314)) << 10) >> 8))
        == 1)) {
      if (((*(ushort *)(iVar11 + 0x24 + DAT_005912b4) & 2) == 0) ||
         (*(short *)(DAT_00596d10 + 0xc4) < 0x10)) {
        fVar1 = (float)param_1[9];
        fVar3 = fVar1 - (float)(int)ROUND(fVar1);
        if ((int)fVar1 < 0) {
          uVar2 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar2 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        *(ushort *)(*param_1 + 0xa2) = (short)(int)ROUND(fVar1) + uVar2;
        if (0x1f < *(short *)(*param_1 + 0xa2)) {
          *(undefined2 *)(*param_1 + 0xa2) = 0x1f;
        }
      }
      else {
        *(undefined2 *)(*param_1 + 0xa2) = 0x20;
        fVar1 = _DAT_00575314 - (float)param_1[9];
        fVar3 = fVar1 - (float)(int)ROUND(fVar1);
        if ((int)fVar1 < 0) {
          uVar2 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar2 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        *(ushort *)(*param_1 + 0xa4) = (short)(int)ROUND(fVar1) + uVar2;
        if (*(short *)(*param_1 + 0xa4) < 4) {
          *(undefined2 *)(*param_1 + 0xa4) = 4;
        }
        iVar11 = *param_1;
        *(undefined2 *)(iVar11 + 0xa8) = *(undefined2 *)(iVar11 + 0xa4);
        *(undefined2 *)(*param_1 + 0xa6) = *(undefined2 *)(iVar11 + 0xa8);
      }
      if ((byte)((float)param_1[9] < _DAT_00575314 |
                (byte)((ushort)((ushort)(NAN((float)param_1[9]) || NAN(_DAT_00575314)) << 10) >> 8))
          == 1) {
        param_1[9] = (int)((float)(int)*(short *)(DAT_005912b4 + 0xb8 + (short)param_1[10] * 200) *
                           (float)_DAT_00735448 + (float)param_1[9]);
      }
    }
    iVar11 = (short)param_1[10] * 200;
    if ((((*(ushort *)(iVar11 + 0x24 + DAT_005912b4) & 2) != 0) &&
        (*(short *)(iVar11 + 0xb8 + DAT_005912b4) == 0)) && (0xf < *(short *)(DAT_00596d10 + 0xc4)))
    {
      *(undefined2 *)(*param_1 + 0xa2) = 0x20;
      *(undefined2 *)(*param_1 + 0xa4) = 0x20;
      *(undefined2 *)(*param_1 + 0xa6) = 0x20;
      *(undefined2 *)(*param_1 + 0xa8) = 0x20;
    }
    iVar11 = (short)param_1[10] * 200;
    if (((*(ushort *)(iVar11 + 0x24 + DAT_005912b4) & 4) != 0) && ((short)param_1[0xb] != -1)) {
      *(undefined4 *)(DAT_005912a0 + 0xf8 + (short)param_1[0xb] * 0xc948 + iVar11) =
           *(undefined4 *)(iVar11 + 0x30 + DAT_005912b4);
    }
    fVar1 = (float)param_1[2];
    fVar3 = fVar1 - (float)(int)ROUND(fVar1);
    if ((int)fVar1 < 0) {
      uVar2 = (ushort)(0 < (int)fVar3);
    }
    else {
      uVar2 = -(ushort)(0x80000000 < (uint)fVar3);
    }
    local_18 = (float)param_1[1];
    local_1c = (float)(int)ROUND(local_18);
    local_14 = local_18 - (float)(int)local_1c;
    if ((int)local_18 < 0) {
      uVar5 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar5 = -(ushort)(0x80000000 < (uint)local_14);
    }
    FUN_00438db0((int)(short)(SUB42(local_1c,0) + uVar5),
                 (int)(short)((short)(int)ROUND(fVar1) + uVar2),*param_1);
    sVar9 = FUN_00462390(*param_1);
    fVar1 = (float)param_1[2] - *(float *)(DAT_005912a0 + 0x1c);
    sVar9 = (short)((int)(((int)sVar9 + 1U) - (uint)((uint)(int)sVar9 < 0x80000000)) >> 1);
    fVar3 = fVar1 - (float)(int)ROUND(fVar1);
    if ((int)fVar1 < 0) {
      uVar2 = (ushort)(0 < (int)fVar3);
    }
    else {
      uVar2 = -(ushort)(0x80000000 < (uint)fVar3);
    }
    local_18 = (float)param_1[1] - *(float *)(DAT_005912a0 + 0x18);
    local_1c = (float)(int)ROUND(local_18);
    local_14 = local_18 - (float)(int)local_1c;
    if ((int)local_18 < 0) {
      uVar5 = (ushort)(0 < (int)local_14);
    }
    else {
      uVar5 = -(ushort)(0x80000000 < (uint)local_14);
    }
    FUN_00475af0(*param_1,(int)(short)((SUB42(local_1c,0) + uVar5 + DAT_005997b8) - sVar9),
                 (int)(short)(((short)(int)ROUND(fVar1) + uVar2 + DAT_005997ba) - sVar9));
    if ((DAT_00596d3d != '\0') && (DAT_00596d3b == '\0')) {
      iVar11 = (short)param_1[10] * 200;
      sVar9 = -1;
      uVar2 = *(ushort *)(iVar11 + 0x20 + DAT_005912b4);
      if ((uVar2 & 0x200) == 0) {
        if ((uVar2 & 0x400) != 0) {
          sVar9 = 0;
        }
      }
      else {
        sVar9 = 1;
      }
      if (sVar9 != -1) {
        if ((uVar2 & 0x800) != 0) {
          sVar9 = sVar9 + 2;
        }
        FUN_004215d0(param_1[1],param_1[2],(int)sVar9,(int)*(short *)(iVar11 + 0x28 + DAT_005912b4))
        ;
      }
    }
    if (((0 < *(short *)(DAT_005912b4 + 0x60 + (short)param_1[10] * 200)) && (DAT_005914d5 == '\0'))
       && (DAT_00596d3b == '\0')) {
      local_2c = (float)param_1[1];
      local_28 = (float)param_1[2];
      sVar9 = FUN_00462390(*param_1,&local_2c);
      local_18 = (float)param_1[8] + _DAT_00575450;
      local_1c = (float)(int)ROUND(local_18);
      local_14 = local_18 - (float)(int)local_1c;
      if ((int)local_18 < 0) {
        uVar2 = (ushort)(0 < (int)local_14);
      }
      else {
        uVar2 = -(ushort)(0x80000000 < (uint)local_14);
      }
      sVar10 = SUB42(local_1c,0) + uVar2;
      FUN_0043b4a0((int)(short)(sVar10 + ((short)((ulonglong)((longlong)(int)sVar10 * 0xb60b60b7) >>
                                                 0x28) - (sVar10 >> 0xf)) * -0x168),
                   (float)((int)(((int)sVar9 + 1U) - (uint)((uint)(int)sVar9 < 0x80000000)) >> 1));
      iVar11 = (int)(short)param_1[10];
      sVar9 = FUN_004683b0(8,(int)(short)(0x20 - *(short *)(*param_1 + 0xa2)),
                           (int)*(short *)(DAT_005912b4 + 0x60 + iVar11 * 200),0);
      sVar9 = FUN_004683b0(8,0,(int)*(short *)(iVar11 * 200 + 0x62 + DAT_005912b4),
                           (int)*(short *)(iVar11 * 200 + 100 + DAT_005912b4),
                           *(undefined4 *)(DAT_005912b4 + 0x8c + (iVar11 * 0x32 + (int)sVar9) * 4));
      fVar1 = local_28 - (float)(int)ROUND(local_28);
      if ((int)local_28 < 0) {
        uVar2 = (ushort)(0 < (int)fVar1);
      }
      else {
        uVar2 = -(ushort)(0x80000000 < (uint)fVar1);
      }
      local_1c = (float)(int)ROUND(local_2c);
      local_18 = local_2c;
      local_14 = local_2c - (float)(int)local_1c;
      if ((int)local_2c < 0) {
        uVar5 = (ushort)(0 < (int)local_14);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)local_14);
      }
      FUN_004274d0((int)(short)(SUB42(local_1c,0) + uVar5),
                   (int)(short)((short)(int)ROUND(local_28) + uVar2),
                   *(undefined4 *)(DAT_005912b4 + 0x34 + (short)param_1[10] * 200 + sVar9 * 4));
    }
    if ((0 < *(short *)(DAT_005912b4 + 0x1a + (short)param_1[10] * 200)) &&
       (param_1[6] = (int)((float)param_1[6] + (float)_DAT_00735448),
       fVar1 = (float)(int)*(short *)(DAT_005912b4 + 0x1a + (short)param_1[10] * 200),
       (byte)(fVar1 < (float)param_1[6] |
             (byte)((ushort)((ushort)(NAN(fVar1) || NAN((float)param_1[6])) << 10) >> 8)) == 1)) {
      param_1[6] = 0;
      *(short *)((int)param_1 + 0x32) = *(short *)((int)param_1 + 0x32) + 1;
    }
  }
  return;
}

