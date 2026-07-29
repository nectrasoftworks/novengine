/* FUN_0044aa70 (UpdatePlayer) — reference only */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044aa70(undefined4 *param_1)

{
  short *psVar1;
  float fVar2;
  bool bVar3;
  float fVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  short sVar8;
  uint uVar9;
  byte bVar11;
  undefined2 *puVar10;
  undefined2 extraout_var;
  ushort uVar12;
  uint uVar13;
  int iVar14;
  undefined8 *puVar15;
  short sVar16;
  int iVar17;
  int iVar18;
  float10 fVar19;
  float10 fVar20;
  char acStackY_82ac [32720];
  undefined4 uVar21;
  undefined8 uVar22;
  char acStack_2ac [16];
  undefined8 uStack_29c;
  undefined8 uStack_294;
  float local_28c;
  short asStack_288 [4];
  int iStack_280;
  char cStack_27b;
  char cStack_27a;
  double dStack_278;
  double local_270;
  char cStack_265;
  undefined1 *puStack_264;
  undefined8 uStack_260;
  char local_251;
  float fStack_248;
  float fStack_244;
  undefined4 local_240;
  undefined4 uStack_23c;
  undefined2 uStack_238;
  undefined2 uStack_236;
  undefined2 uStack_234;
  undefined2 uStack_232;
  float local_230;
  float local_22c;
  undefined1 auStack_228 [256];
  float local_128;
  uint uStack_124;
  float local_120;
  float local_11c;
  char acStack_114 [256];
  float local_14;
  
  DAT_007354ab = '\0';
  if (((DAT_005914d8 == '\0') && (DAT_005914e0 == '\0')) && (DAT_00596d3c == '\0')) {
    if ((float)param_1[0x14] <= DAT_00575538) {
      if ((float)_DAT_00575540 <= _DAT_007354a0) {
        _DAT_007354a0 = -1.0;
        FUN_00467d60(100,0);
      }
    }
    else {
      if ((byte)(_DAT_007354a0 < (float)_DAT_00575540 |
                (byte)((ushort)((ushort)(NAN(_DAT_007354a0) || NAN((float)_DAT_00575540)) << 10) >>
                      8)) == 1) {
        _DAT_007354a0 = 0.0;
      }
      if ((float)_DAT_00575548 < _DAT_007354a0) {
        _DAT_007354a0 = 100.0;
      }
      local_14 = (float)(int)ROUND(_DAT_007354a0);
      local_120 = _DAT_007354a0;
      local_11c = _DAT_007354a0 - (float)(int)local_14;
      FUN_00467e60();
    }
  }
  if (DAT_00596d3a == '\0') {
    DAT_00596d3b = 0;
  }
  sVar6 = *(short *)(param_1 + 0x3237);
  if (sVar6 != -1) {
    if ((sVar6 != *(short *)((int)param_1 + 0x86)) &&
       (((*(char *)(sVar6 * 0xc948 + 0xb8 + DAT_005912a0) == '\0' ||
         (cVar5 = FUN_004687b0(), cVar5 != '\0')) || (cVar5 = FUN_004688e0(), cVar5 != '\0')))) {
      *(undefined2 *)(param_1 + 0x3237) = 0xffff;
      param_1[0x2d] = 0;
    }
    fVar19 = (float10)FUN_004640a0();
    local_128 = (float)(fVar19 * (float10)_DAT_00575550);
    if (*(short *)(param_1 + 0x3237) == *(short *)((int)param_1 + 0x86)) {
      local_230 = 0.0;
      local_22c = 0.0;
    }
    else {
      local_230 = *(float *)(DAT_005912a0 + 0x20 + *(short *)(param_1 + 0x3237) * 0xc948);
      local_22c = *(float *)(DAT_005912a0 + 0x24 + *(short *)(param_1 + 0x3237) * 0xc948);
    }
    if ((byte)(local_230 + local_128 < (float)param_1[8] |
              (byte)((ushort)((ushort)(NAN(local_230 + local_128) || NAN((float)param_1[8])) << 10)
                    >> 8)) == 1) {
      param_1[8] = (float)param_1[8] - local_128;
    }
    if ((float)param_1[8] < local_230 - local_128) {
      param_1[8] = (float)param_1[8] + local_128;
    }
    if ((byte)(local_22c + local_128 < (float)param_1[9] |
              (byte)((ushort)((ushort)(NAN(local_22c + local_128) || NAN((float)param_1[9])) << 10)
                    >> 8)) == 1) {
      param_1[9] = (float)param_1[9] - local_128;
    }
    if ((float)param_1[9] < local_22c - local_128) {
      param_1[9] = (float)param_1[9] + local_128;
    }
    if ((byte)(ABS((float)param_1[8] - local_230) < local_128 |
              (byte)((ushort)((ushort)(NAN(ABS((float)param_1[8] - local_230)) || NAN(local_128)) <<
                             10) >> 8)) == 1) {
      param_1[8] = local_230;
    }
    if ((byte)(ABS((float)param_1[9] - local_22c) < local_128 |
              (byte)((ushort)((ushort)(NAN(ABS((float)param_1[9] - local_22c)) || NAN(local_128)) <<
                             10) >> 8)) == 1) {
      param_1[9] = local_22c;
    }
    local_14 = local_128;
    uVar9 = FUN_004d5e10();
    if (param_1[0x2d] + 0x1e <= uVar9) {
      *(undefined2 *)(param_1 + 0x3237) = 0xffff;
    }
  }
  local_28c = (float)param_1[0x11];
  DAT_007cab19 = 0;
  if ((float)param_1[0x14] <= DAT_00575538) {
    FUN_0045baa0();
  }
  if (((*(short *)((int)param_1 + 0x6e) == 1) && (*(short *)(param_1 + 0x1c) != -1)) &&
     (((*(char *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0xb8 + DAT_005912a0) == '\0' ||
       ((cVar5 = FUN_004688e0(), cVar5 != '\0' || (cVar5 = FUN_004159c0(), cVar5 != '\0')))) ||
      ((cVar5 = FUN_0046c7a0(), cVar5 != '\0' &&
       ((*(short *)(DAT_005912a0 + 0x9a + *(short *)(param_1 + 0x1c) * 0xc948) != 0 &&
        (cVar5 = FUN_0046ca60(), cVar5 == '\0')))))))) {
    *(undefined2 *)(param_1 + 0x1c) = 0xffff;
    DAT_00596d26 = 1;
  }
  if (*(char *)(param_1 + 0x2e) == '\0') {
    *(undefined2 *)(param_1 + 0x1c) = 0xffff;
    *(undefined2 *)(param_1 + 0x1b) = 0xffff;
    if (_DAT_00575558 < (float)param_1[0xf]) {
      param_1[0xf] = (float)param_1[0xf] - _DAT_0057555c;
    }
    else {
      if (DAT_007356ca != 0) {
        sVar6 = 0;
        iVar14 = 0;
        do {
          if (0 < (short)(&DAT_005993b4)[sVar6]) {
            sVar16 = 0;
            do {
              iVar17 = (int)sVar16;
              iVar18 = DAT_005912c8 + iVar14 * 2;
              if ((*(short *)(iVar18 + 4 + iVar17 * 2) == 0x2f) &&
                 (0 < *(short *)(iVar18 + 0xc + iVar17 * 2))) {
                FUN_0046ef80();
                FUN_0046a870();
                FUN_0046ba10();
                FUN_004c6d50(&DAT_00731b0c,
                             (int)*(short *)(DAT_005912c8 + 0xc + (iVar14 + iVar17) * 2));
                FUN_004982a0(0);
                FUN_0045c7a0();
                break;
              }
              sVar16 = sVar16 + 1;
            } while (sVar16 < 4);
          }
          sVar6 = sVar6 + 1;
          iVar14 = iVar14 + 0x1be;
        } while (sVar6 < 0x200);
      }
      DAT_00596d38 = 1;
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      FUN_004b3350();
      *(undefined2 *)(param_1 + 0x1c) = 0xffff;
      *(undefined2 *)((int)param_1 + 0x72) = 0xffff;
      FUN_0045d0a0();
      FUN_0047e430();
    }
    return;
  }
  local_251 = FUN_004687b0();
  local_240 = CONCAT22(local_240._2_2_,(short)local_240);
  if ((local_251 != '\0') &&
     (local_240 = CONCAT22(local_240._2_2_,(short)local_240), DAT_00575538 < (float)param_1[0x14]))
  {
    sVar6 = FUN_0046efb0();
    local_14 = (float)(int)sVar6;
    local_270 = (double)(int)local_14 * _DAT_00575560;
    iVar14 = FUN_004d5e10();
    local_240 = iVar14 - param_1[0x29];
    uStack_23c = 0;
    local_128 = ((float)local_240 *
                *(float *)(DAT_005912a4 + 0x44 + *(short *)((int)param_1 + 0x76) * 0xabc)) /
                (float)local_270;
    fVar2 = *(float *)(DAT_005912a4 + 0x44 + *(short *)((int)param_1 + 0x76) * 0xabc);
    if ((byte)((byte)((ushort)((ushort)NAN(fVar2) << 10) >> 8) |
              (byte)((ushort)((ushort)(fVar2 == 0.0) << 0xe) >> 8)) != 0x40) {
      local_128 = local_128 - (float)_DAT_00575568 / fVar2;
      local_14 = local_128;
      FUN_0044d371();
      return;
    }
    local_14 = local_128;
    if ((float)_DAT_00575540 < local_128) {
      FUN_0044b120();
      return;
    }
    param_1[0x14] = 0xbf800000;
    FUN_004b8ca0(acStack_114,0x7d2,0x23);
    FUN_0047e2d0(acStack_114,0xfa,0,0xc,&DAT_00733b44,0,0);
    sVar6 = FUN_004d6770();
    if (sVar6 != 0) {
      FUN_004d67d0();
      DAT_007cab18 = '\0';
    }
    sVar6 = FUN_004d6770();
    if (sVar6 != 0) {
      FUN_004d67d0();
      DAT_007cab18 = '\0';
    }
    FUN_0046aad0(DAT_00591564,0x32,(int)DAT_007353f2,(int)DAT_007353f2);
  }
  cStack_27b = FUN_004688e0();
  if (local_251 == '\0') {
    *(undefined1 *)((int)param_1 + 0xb9) = 0;
  }
  else {
    param_1[8] = (float)param_1[8] * (float)_DAT_00575570;
    local_14 = (float)param_1[9] * (float)_DAT_00575570;
    param_1[9] = local_14;
  }
  if ((float)_DAT_00575540 <= _DAT_0073549c) {
    _DAT_0073549c = _DAT_0073549c - (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
    local_14 = _DAT_0073549c;
  }
  if ((local_251 != '\0') &&
     ((byte)(_DAT_0073549c < (float)_DAT_00575540 |
            (byte)((ushort)((ushort)(NAN(_DAT_0073549c) || NAN((float)_DAT_00575540)) << 10) >> 8))
      == 1)) {
    cVar5 = FUN_0046e540();
    if (cVar5 != '\0') {
      if ((*(ushort *)(DAT_005912a4 + 0x9e8 + *(short *)((int)param_1 + 0x76) * 0xabc) & 0x10) == 0)
      {
        fVar19 = (float10)FUN_004637a0();
        local_14 = (float)(fVar19 * (float10)_DAT_00575588 + (float10)_DAT_00575580);
        param_1[0x16] = local_14;
      }
      else {
        fVar19 = (float10)FUN_004637a0();
        local_14 = (float)(fVar19 * (float10)_DAT_00575578 + (float10)_DAT_00575580);
        param_1[0x16] = local_14;
      }
      FUN_004b8ca0(acStack_114,0x7d2,0x25);
      FUN_0047e2d0(acStack_114,0xfa,0,0xc,&DAT_00733b44,0,0);
      FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
    }
  }
  if (local_251 == '\0') {
    FUN_0043a310();
  }
  cStack_265 = '\0';
  if ((int)DAT_00597992 == ((int)DAT_00597992 / 0x3c) * 0x3c) {
    DAT_00596d37 = DAT_00596d36;
    DAT_00596d36 = FUN_00410060();
    if (((DAT_00596d36 != '\0') && (DAT_00596d37 == '\0')) && (*(short *)(param_1 + 0x3242) < 1)) {
      FUN_0046aad0(DAT_0059155c,5,(int)DAT_007353f2,(int)DAT_007353f2);
      if (DAT_005914e2 < 2) {
        DAT_00734c18 = 0x1e;
      }
    }
  }
  if (0 < *(short *)(param_1 + 0x3242)) {
    fVar19 = (float10)FUN_004642e0();
    fVar19 = (float10)FUN_004640a0(param_1,param_1 + 8,(float)fVar19);
    local_120 = (float)param_1[0x11];
    local_14 = (float)(int)ROUND(local_120);
    local_11c = local_120 - (float)(int)local_14;
    if ((int)local_120 < 0) {
      uVar12 = (ushort)(0 < (int)local_11c);
    }
    else {
      uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
    }
    FUN_0043b4e0((int)(short)(SUB42(local_14,0) + uVar12),
                 (float)(fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448)));
    param_1[6] = (float)param_1[8] * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
                 (float)param_1[6];
    local_14 = (float)param_1[9] * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
               (float)param_1[7];
    param_1[7] = local_14;
    psVar1 = (short *)(param_1 + 0x3242);
    *psVar1 = *psVar1 + -1;
    if (*psVar1 == 0) {
      FUN_00467de0();
      FUN_0046ede0();
      FUN_0047b8c0();
      FUN_00478e50();
      FUN_00477c70();
      FUN_004b6990();
      FUN_004bba90();
      FUN_004b6b90();
      FUN_00467e20();
      FUN_0046ba10();
      FUN_00477c70();
      FUN_004b6990();
      FUN_004bba90();
      FUN_004b6b90();
      FUN_0046ba10();
      FUN_004c6d50(&DAT_00731b0c,13999);
      FUN_004982a0(0,0,1);
      FUN_00477c70();
      FUN_004b6990();
      FUN_004bba90();
      FUN_004b6b90();
      FUN_00467de0();
      sVar6 = 0;
      iVar14 = 0;
      do {
        if (*(char *)(DAT_005914b8 + iVar14) != '\0') {
          FUN_00440aa0((int)sVar6,1);
          *(undefined1 *)(DAT_005914b8 + iVar14) = 0;
        }
        sVar6 = sVar6 + 1;
        iVar14 = iVar14 + 0x14;
      } while (sVar6 < 0x10);
      uStack_124 = (uint)*(ushort *)(param_1 + 0x1d);
      FUN_004b3350();
      FUN_00448020();
      FUN_0041ad50(1,1);
      sVar6 = FUN_00467710();
      if (sVar6 == -1) {
        *(undefined2 *)(param_1 + 0x1d) = 0;
      }
      else {
        *(undefined2 *)(param_1 + 0x1d) = *(undefined2 *)(DAT_005912a8 + 0x14 + sVar6 * 0x498);
      }
      DAT_005997b4 = *(undefined2 *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc);
      sVar6 = 0;
      iVar14 = 0;
      DAT_005997b6 = *(undefined2 *)(DAT_005912b0 + 2 + *(short *)(param_1 + 0x1d) * 0x1fc);
      *(undefined2 *)(param_1 + 0x32) = 0;
      *(undefined2 *)(param_1 + 0x34) = 0;
      do {
        iVar18 = (int)sVar6;
        sVar16 = *(short *)(DAT_005912a4 + 0x7e8 +
                           (*(short *)((int)param_1 + 0x76) * 0x55e + iVar18) * 2);
        if (0 < sVar16) {
          sVar8 = *(short *)(DAT_005912b4 + 8 + iVar14);
          if (((sVar8 < 0) || (0xff < sVar8)) || (*(short *)(DAT_005912b4 + 6 + iVar14) == 99)) {
            *(short *)((int)param_1 + iVar14 + 0xd0) = sVar16;
          }
          else {
            *(short *)(param_1 + sVar8 * 0x32 + 0x34) = sVar16;
          }
        }
        sVar6 = sVar6 + 1;
        *(undefined2 *)((int)param_1 + iVar14 + 200) =
             *(undefined2 *)
              (DAT_005912a4 + 0x5e8 + (*(short *)((int)param_1 + 0x76) * 0x55e + iVar18) * 2);
        *(undefined4 *)((int)param_1 + iVar14 + 0xf8) = 0;
        *(undefined2 *)((int)param_1 + iVar14 + 0x17c) = 0;
        iVar14 = iVar14 + 200;
      } while (sVar6 < 0x100);
      FUN_00467970((int)*(short *)(param_1 + 0x1d),0,1);
      FUN_0046ebf0();
      sVar6 = FUN_00463a20();
      local_14 = (float)(int)sVar6;
      param_1[0xe] = (float)(int)local_14;
      fVar19 = (float10)FUN_00463550();
      param_1[0x15] = (float)fVar19;
      fVar19 = (float10)FUN_00463550();
      param_1[0x16] = (float)fVar19;
      FUN_0041af90((int)*(short *)(param_1 + 0x1d),1);
      sVar6 = FUN_004683b0();
      sVar16 = 0;
      if (0 < (short)(sVar6 + 0xf)) {
        do {
          FUN_00466cb0();
          sVar16 = sVar16 + 1;
        } while (sVar16 < (short)(sVar6 + 0xf));
      }
      FUN_00432470();
      FUN_0046eeb0(&DAT_00599acc,DAT_005912a4 + 0x6c);
      FUN_0046d250();
      FUN_004d6070(&DAT_00599acc,&DAT_0056c5e0);
      sVar6 = 0;
      do {
        sVar16 = FUN_004683b0(9,acStack_114);
        FUN_004bbce0(sVar16 + 1);
        FUN_0046d250();
        FUN_004d6070();
        sVar6 = sVar6 + 1;
      } while (sVar6 < 4);
      FUN_0046d380();
      FUN_004b6990();
      FUN_004bba90();
      FUN_004b6b90();
      FUN_0046bbf0();
      FUN_004b6b90();
      FUN_004b6990();
      FUN_0046a870();
      FUN_0045d0a0();
      FUN_0047e430();
      DAT_00596d21 = 1;
      DAT_00596d24 = 1;
      DAT_00596d23 = 1;
      DAT_00596d20 = 1;
      DAT_00596d26 = 1;
      iVar14 = 0;
      sVar6 = 0;
      do {
        sVar16 = *(short *)(DAT_005912b0 + 8 + iVar14);
        if (sVar16 < 0) {
          (&DAT_00733bc8)[sVar6] = 0;
        }
        else {
          (&DAT_00733bc8)[sVar6] = *(undefined2 *)(DAT_005912d0 + 0x52 + sVar16 * 0x88);
        }
        sVar6 = sVar6 + 1;
        iVar14 = iVar14 + 0x1fc;
      } while (sVar6 < 0x800);
      if (DAT_00596d2f != '\0') {
        bVar3 = false;
        sVar6 = 0;
        do {
          if (*(short *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc + 0x2a + sVar6 * 2) != -1
             ) {
            FUN_004c7db0();
            bVar3 = true;
            break;
          }
          sVar6 = sVar6 + 1;
        } while (sVar6 < 0x10);
        if (!bVar3) {
          FUN_004c7db0();
        }
      }
      FUN_00467e20();
    }
    return;
  }
  if (DAT_007356ca == 0) {
    _DAT_007cab20 = 0.0;
  }
  else if ((byte)(_DAT_007cab20 < DAT_00575538 |
                 (byte)((ushort)((ushort)(NAN(_DAT_007cab20) || NAN(DAT_00575538)) << 10) >> 8)) ==
           1) {
    sVar6 = FUN_004683b0();
    local_14 = (float)(int)sVar6;
    _DAT_007cab20 = (float)(int)local_14;
  }
  else if ((cStack_27b == '\0') &&
          (_DAT_007cab20 = _DAT_007cab20 + (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448),
          local_14 = _DAT_007cab20, _DAT_00575590 < _DAT_007cab20)) {
    FUN_0046aad0(DAT_00591974,100,(int)DAT_007353f2,(int)DAT_007353f2);
    if (DAT_007356ca == 1) {
      iVar18 = 0;
      iVar14 = 0;
      param_1[0x16] = 0xbf800000;
      param_1[0x15] = 0xbf800000;
      param_1[0x14] = 0xbf800000;
      acStack_114[0] = '\0';
      iStack_280 = 0;
      dStack_278 = (double)CONCAT44(dStack_278._4_4_,&DAT_0065cccc);
      puStack_264 = &DAT_0063cccc;
      do {
        sVar6 = (&DAT_005993b4)[(short)iStack_280];
        if (0 < sVar6) {
          sVar16 = 0;
          do {
            if (*(short *)(DAT_005912c8 + iVar18 * 2 + 4 + sVar16 * 2) == 0x2f) {
              if ((sVar6 < 2) || ((&DAT_0065cccc)[iVar14] == '\0')) {
                if ((sVar6 != 1) || ((&DAT_0063cccc)[iVar14] == '\0')) break;
                acStack_114[0] = '\0';
                FUN_004cd1a0(acStack_114,0x7d2,0x27);
                FUN_004d6070(acStack_114);
                FUN_0046eeb0(auStack_228);
                FUN_0046d250();
                FUN_004d6070(acStack_114);
                FUN_004d6070(acStack_114);
                FUN_004cd1a0(acStack_114,0x7d2);
              }
              else {
                acStack_114[0] = '\0';
                FUN_004cd1a0(acStack_114,0x7d2,0x27);
                FUN_004d6070(acStack_114);
                FUN_0046eeb0(auStack_228);
                FUN_0046d250();
                FUN_004d6070(acStack_114);
                FUN_004d6070(acStack_114);
                FUN_004cd1a0(acStack_114,0x7d2);
              }
              FUN_0046d380();
              break;
            }
            sVar16 = sVar16 + 1;
          } while (sVar16 < 4);
        }
        if (acStack_114[0] != '\0') break;
        iVar18 = iVar18 + 0x1be;
        iVar14 = iVar14 + 0x100;
        dStack_278 = (double)CONCAT44(dStack_278._4_4_,(int)dStack_278._0_4_ + 0x100);
        puStack_264 = puStack_264 + 0x100;
        iStack_280 = iStack_280 + 1;
      } while ((short)iStack_280 < 0x200);
      sVar6 = FUN_004d6770();
      if (sVar6 != 0) {
        FUN_004d67d0();
        DAT_007cab18 = '\0';
      }
      sVar6 = FUN_004d6770();
      if (sVar6 != 0) {
        FUN_004d67d0();
        DAT_007cab18 = '\0';
      }
      if (acStack_114[0] == '\0') {
        if (DAT_007354a4 == '\0') {
          FUN_004b8ca0(acStack_114,0x7d2,0x26);
        }
        else {
          FUN_0046eeb0(acStack_114,&DAT_0056c5ec);
        }
      }
      FUN_0047e2d0(acStack_114,0x168,0,0xc,&DAT_00733b44,0,0);
    }
    else {
      iVar14 = 0;
      iStack_280 = 0;
      dStack_278 = (double)CONCAT44(dStack_278._4_4_,&DAT_0065cccc);
      puStack_264 = &DAT_0063cccc;
      do {
        local_270 = (double)CONCAT44(local_270._4_4_,(int)(short)iStack_280);
        if (0 < (short)(&DAT_005993b4)[(short)iStack_280]) {
          sVar6 = 0;
          do {
            if (*(short *)(DAT_005912c8 + iVar14 * 2 + 4 + sVar6 * 2) == 0x32) {
              if ((short)(&DAT_005993b4)[(short)iStack_280] < 2) {
                acStack_114[0] = '\0';
                FUN_004cd1a0(acStack_114,0x7d2,0x27);
                FUN_004d6070(acStack_114);
                FUN_0046eeb0(auStack_228);
                FUN_0046d250();
                FUN_004d6070(acStack_114);
                FUN_004d6070(acStack_114);
                FUN_004cd1a0(acStack_114,0x7d2);
              }
              else {
                acStack_114[0] = '\0';
                FUN_004cd1a0(acStack_114,0x7d2,0x27);
                FUN_004d6070(acStack_114);
                FUN_0046eeb0(auStack_228);
                FUN_0046d250();
                FUN_004d6070(acStack_114);
                FUN_004d6070(acStack_114);
                FUN_004cd1a0(acStack_114,0x7d2);
              }
              FUN_0046d380();
              FUN_0047e2d0(acStack_114,400,0,0xc,&DAT_00733b44,0);
              sVar6 = *(short *)(DAT_005912c8 + 0xc + (iVar14 + sVar6) * 2);
              if ((0x7f < sVar6) && (sVar6 < 0xc0)) {
                FUN_004211d0(param_1[6],param_1[7],(int)(short)(sVar6 + -0x80),0);
              }
              (&DAT_005993b4)[(int)local_270._0_4_] = 0;
              fVar19 = (float10)FUN_004637a0();
              local_270 = (double)CONCAT44(local_270._4_4_,(float)fVar19);
              fVar19 = (float10)FUN_004637a0();
              fVar19 = fVar19 * (float10)_DAT_00575598 + (float10)_DAT_00575580;
              local_14 = (float)(int)ROUND(fVar19);
              local_120 = (float)fVar19;
              local_11c = (float)(fVar19 - (float10)(int)local_14);
              sVar6 = FUN_004683b0();
              local_120 = (float)(int)sVar6 + local_270._0_4_;
              local_14 = (float)(int)ROUND(local_120);
              local_11c = local_120 - (float)(int)local_14;
              if ((int)local_120 < 0) {
                uVar12 = (ushort)(0 < (int)local_11c);
              }
              else {
                uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
              }
              FUN_004192d0(param_1,param_1 + 6,0,(int)(short)(SUB42(local_14,0) + uVar12),0,
                           0xffffffff,0,0,1,1);
              break;
            }
            sVar6 = sVar6 + 1;
          } while (sVar6 < 4);
        }
        iVar14 = iVar14 + 0x1be;
        dStack_278 = (double)CONCAT44(dStack_278._4_4_,(int)dStack_278._0_4_ + 0x100);
        puStack_264 = puStack_264 + 0x100;
        iStack_280 = iStack_280 + 1;
      } while ((short)iStack_280 < 0x200);
      DAT_00596d21 = 1;
      FUN_0046d4b0();
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    cVar5 = FUN_00469d10();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469d10();
      if (cVar5 == '\0') goto LAB_0044b831;
    }
    DAT_007354a5 = 1;
    if ((DAT_007cab36 == '\0') && (DAT_007cab36 = '\x01', *(short *)(param_1 + 0x1c) != -1)) {
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      *(undefined2 *)(param_1 + 0x1c) = 0xffff;
      DAT_00596d26 = 1;
    }
  }
LAB_0044b831:
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
LAB_0044b85b:
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') goto LAB_0044b86d;
LAB_0044b8b2:
    DAT_007cab36 = '\0';
  }
  else {
    cVar5 = FUN_00469d10();
    if (cVar5 != '\0') goto LAB_0044b85b;
    cVar5 = FUN_00469d10();
    if (cVar5 != '\0') goto LAB_0044b85b;
LAB_0044b86d:
    if (DAT_00575538 < (float)param_1[0x14]) goto LAB_0044b8b2;
    DAT_007354a5 = 1;
    if (DAT_007cab36 == '\0') {
      DAT_007cab36 = '\x01';
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      DAT_00596d20 = 1;
      DAT_00597a10 = -1;
      DAT_00597a0e = 0xffff;
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        *(undefined2 *)((int)param_1 + 0x6a) = 0xffff;
        *(undefined2 *)(param_1 + 0x1b) = 0xffff;
        DAT_00596d20 = 1;
      }
      cVar5 = FUN_00469ca0();
      if ((cVar5 != '\0') && (*(short *)((int)param_1 + 0x6a) != 3)) {
        *(undefined2 *)((int)param_1 + 0x6a) = 3;
        *(undefined2 *)(param_1 + 0x1b) = 0xffff;
        FUN_004a8080();
      }
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      FUN_004a9b30();
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab37 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if ((DAT_007cab37 == '\0') && ((float)param_1[0x14] <= DAT_00575538)) {
      DAT_007cab37 = '\x01';
      DAT_00596d20 = 1;
      uStack_124 = 0;
      sVar6 = 0;
      do {
        iVar14 = (int)sVar6;
        acStack_2ac[iVar14] = '\0';
        if (*(short *)(DAT_005912b0 + 10 + (*(short *)(param_1 + 0x1d) * 0xfe + iVar14) * 2) != -1)
        {
          sVar16 = FUN_0046b920();
          if (sVar16 != -1) {
            uStack_124 = uStack_124 + 1;
            acStack_2ac[iVar14] = '\x01';
          }
        }
        sVar6 = sVar6 + 1;
      } while (sVar6 < 0x10);
      if ((short)uStack_124 < 1) {
        *(undefined2 *)(param_1 + 0x1b) = 0xffff;
      }
      else {
        FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
        if (*(short *)((int)param_1 + 0x6a) != 3) {
          *(undefined2 *)(param_1 + 0x1b) = 0xffff;
        }
        *(undefined2 *)((int)param_1 + 0x6a) = 3;
        do {
          *(short *)(param_1 + 0x1b) = *(short *)(param_1 + 0x1b) + 1;
          if (0xf < *(short *)(param_1 + 0x1b)) {
            *(undefined2 *)(param_1 + 0x1b) = 0;
          }
          if (*(short *)(param_1 + 0x1b) < 0) {
            *(undefined2 *)(param_1 + 0x1b) = 0xf;
          }
        } while (acStack_2ac[*(short *)(param_1 + 0x1b)] == '\0');
      }
    }
    if (*(short *)((int)param_1 + 0x6a) == 3) {
      FUN_004a9b30();
    }
  }
  *(ushort *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) =
       (ushort)(*(int *)(DAT_005912a0 + 0x1d1760) != 0);
  if ((float)param_1[0x14] <= DAT_00575538) {
    sVar6 = -1;
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      sVar6 = 0;
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      sVar6 = 1;
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      sVar6 = 2;
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      sVar6 = 3;
    }
    sVar16 = 0;
    do {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        sVar6 = sVar16;
      }
      sVar16 = sVar16 + 1;
    } while (sVar16 < 4);
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 != '\0') goto LAB_0044df1c;
      }
      else {
LAB_0044df1c:
        cVar5 = FUN_00469ca0();
        if (cVar5 != '\0') goto LAB_0044ba37;
      }
    }
    else {
LAB_0044ba37:
      sVar6 = 0x10;
    }
    if (sVar6 == -1) {
      DAT_007cab38 = '\0';
    }
    else {
      DAT_007354a5 = 1;
      if (DAT_007cab38 == '\0') {
        DAT_007cab38 = '\x01';
        if (sVar6 == 0x10) {
          uStack_124 = FUN_00462db0();
        }
        else {
          uStack_124 = (uint)*(ushort *)
                              (DAT_005912b0 + 0x2a +
                              (*(short *)(param_1 + 0x1d) * 0xfe + (int)sVar6) * 2);
        }
        if (((short)uStack_124 != -1) &&
           (*(short *)(param_1 + 0x1d) ==
            *(short *)(DAT_005912a8 + 0x14 + (short)uStack_124 * 0x498))) {
          FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
          if (*(short *)((int)param_1 + 0x6a) == 2) {
            if (*(short *)(param_1 + 0x1b) != (short)uStack_124) {
              FUN_0044df50();
              return;
            }
          }
          else {
            _DAT_00735490 = 0x43800000;
            *(short *)(param_1 + 0x1b) = (short)uStack_124;
            DAT_00596d20 = 1;
            *(undefined2 *)((int)param_1 + 0x6a) = 2;
            DAT_00597a10 = -1;
            DAT_00597a0e = 0xffff;
          }
        }
      }
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    cVar5 = FUN_004b68e0();
    if (cVar5 == '\0') {
      DAT_007cab3d = '\0';
    }
    else if (DAT_007cab3d == '\0') {
      DAT_007cab3d = 1;
      uStack_124 = (uint)*(ushort *)(param_1 + 0x1c);
      FUN_00477c70();
      FUN_004b68a0();
      puVar10 = (undefined2 *)FUN_004bba90();
      uStack_238 = *puVar10;
      uStack_236 = puVar10[1];
      uStack_234 = puVar10[2];
      uStack_232 = puVar10[3];
      FUN_00875790();
      return;
    }
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab3d == '\0') {
      DAT_007cab3d = '\x01';
      DAT_00596d26 = 1;
      if (*(short *)((int)param_1 + 0x6e) == 1) {
        FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          cVar5 = FUN_00469ca0();
          if (cVar5 != '\0') goto LAB_0044bb90;
          uStack_124 = FUN_00461bd0((int)*(short *)(param_1 + 0x1c),(int)*(short *)(param_1 + 0x1d))
          ;
        }
        else {
LAB_0044bb90:
          uStack_124 = FUN_00461f60((int)*(short *)(param_1 + 0x1c),(int)*(short *)(param_1 + 0x1d))
          ;
        }
        if (((short)uStack_124 == *(short *)(param_1 + 0x1c)) ||
           ((short)uStack_124 == *(short *)((int)param_1 + 0x86))) {
          *(undefined2 *)(param_1 + 0x1c) = 0xffff;
        }
        else {
          *(short *)(param_1 + 0x1c) = (short)uStack_124;
          cVar5 = FUN_00475ec0(*(undefined4 *)(DAT_005912a0 + (short)uStack_124 * 0xc948),
                               DAT_00596d10 + 0x34);
          if (cVar5 == '\0') {
            _DAT_00735494 = 0;
          }
          else {
            _DAT_00735494 = 0x43800000;
          }
        }
      }
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab40 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (((((DAT_007cab40 != '\0') || (DAT_00575538 < (float)param_1[0x14])) ||
         (DAT_00575538 < *(float *)(DAT_005912a0 + 0x3c))) ||
        ((DAT_00596d32 != '\0' || (DAT_00596d33 != '\0')))) || (DAT_00597992 < 0)) {
      DAT_007cab40 = '\x01';
    }
    else {
      FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_0046ef80();
      FUN_0046a870();
      FUN_0046ba10();
      DAT_007354a6 = 0;
      FUN_004a3aa0();
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_00477c70();
      FUN_0045d0a0();
      FUN_0047e430();
      FUN_0045c7a0();
    }
  }
  cVar5 = FUN_00469ca0();
  if (((cVar5 == '\0') || (DAT_00575538 < (float)param_1[0xf])) ||
     ((0 < *(short *)(param_1 + 0x3242) || (DAT_00575538 < (float)param_1[0x14])))) {
    DAT_007cab29 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if ((*(short *)((int)param_1 + 0x6a) != 2) || (*(short *)(param_1 + 0x1b) == -1)) {
      uStack_124 = FUN_00462db0();
      if ((short)uStack_124 != -1) {
        DAT_00596d20 = 1;
        *(undefined2 *)((int)param_1 + 0x6a) = 2;
        *(short *)(param_1 + 0x1b) = (short)uStack_124;
        _DAT_00735490 = 0x43800000;
      }
    }
    if (((DAT_007cab29 == '\0') && (*(short *)((int)param_1 + 0x6a) == 2)) &&
       (*(short *)(param_1 + 0x1b) != -1)) {
      DAT_007cab29 = '\x01';
      FUN_00457580();
    }
  }
  if ((DAT_00597a10 != -1) && (DAT_007cab29 == '\0')) {
    FUN_00459950();
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab2a = 0;
  }
  else {
    DAT_007354a5 = 1;
    FUN_0045a3d0();
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab44 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab44 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 != '\0') goto LAB_0044be60;
        uStack_124 = FUN_00462bd0();
      }
      else {
LAB_0044be60:
        uStack_124 = FUN_00462850();
      }
      DAT_007cab44 = '\x01';
      if ((((short)uStack_124 == -1) || (*(short *)((int)param_1 + 0x6e) != 1)) ||
         ((short)uStack_124 == *(short *)(param_1 + 0x1c))) {
        if ((short)uStack_124 == -1) {
          FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
        }
      }
      else {
        FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
        DAT_00596d26 = 1;
        *(undefined2 *)((int)param_1 + 0x6e) = 1;
        *(short *)(param_1 + 0x1c) = (short)uStack_124;
        cVar5 = FUN_00475ec0(*(undefined4 *)(DAT_005912a0 + (short)uStack_124 * 0xc948),
                             DAT_00596d10 + 0x34);
        if (cVar5 == '\0') {
          _DAT_00735494 = 0;
        }
        else {
          _DAT_00735494 = 0x43800000;
        }
      }
    }
  }
  if ((float)param_1[0x14] <= DAT_00575538) {
    cVar5 = FUN_00469ca0();
    if (((cVar5 != '\0') && ((float)param_1[0x13] <= DAT_00575538)) && (local_251 == '\0')) {
      sVar6 = 0;
      DAT_007354a5 = 1;
      iVar14 = 0;
      do {
        if ((0 < *(short *)((int)param_1 + iVar14 + 200)) &&
           ((*(ushort *)(DAT_005912b4 + 0x20 + iVar14) & 2) == 0)) {
          FUN_00455150();
        }
        sVar6 = sVar6 + 1;
        iVar14 = iVar14 + 200;
      } while (sVar6 < 0x100);
    }
  }
  if ((float)param_1[0x14] <= DAT_00575538) {
    cVar5 = FUN_00469ca0();
    if (((cVar5 != '\0') && (*(short *)((int)param_1 + 0x72) != -1)) &&
       (((float)param_1[0x13] <= DAT_00575538 && (local_251 == '\0')))) {
      DAT_007354a5 = 1;
      FUN_00455150();
    }
  }
  sVar6 = *(short *)((int)param_1 + 0x72);
  if ((sVar6 != -1) && ((*(ushort *)(DAT_005912b4 + 0x20 + sVar6 * 200) & 0x800) != 0)) {
    cVar5 = FUN_00468990(param_1,(int)sVar6);
    if (cVar5 == '\0') {
      *(undefined2 *)((int)param_1 + 0x72) = 0xffff;
      DAT_00596d23 = 1;
      FUN_0044eab4();
      return;
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    FUN_0044bf50();
    return;
  }
  DAT_007cab42 = 0;
  cVar5 = FUN_00469ca0();
  if ((cVar5 != '\0') && (*(short *)((int)param_1 + 0x72) != -1)) {
    DAT_007354a5 = 1;
    *(undefined2 *)((int)param_1 + 0x72) = 0xffff;
    DAT_00596d23 = 1;
    FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
  }
  sVar6 = 0;
  iVar14 = 0;
  do {
    if (0 < *(short *)((int)param_1 + iVar14 + 200)) {
      if (*(float *)((int)param_1 + iVar14 + 0xf8) <= DAT_00575538) {
        *(undefined4 *)((int)param_1 + iVar14 + 0xf8) = 0;
      }
      else {
        local_14 = *(float *)((int)param_1 + iVar14 + 0xf8) -
                   (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
        *(float *)((int)param_1 + iVar14 + 0xf8) = local_14;
      }
      if ((*(ushort *)(DAT_005912b4 + 0x26 + iVar14) & 0x20) != 0) {
        fVar19 = (float10)FUN_0046c160();
        if ((float10)DAT_00575538 < fVar19) {
          *(undefined4 *)((int)param_1 + iVar14 + 0xf8) = 0x3f800000;
        }
      }
    }
    sVar6 = sVar6 + 1;
    iVar14 = iVar14 + 200;
  } while (sVar6 < 0x100);
  cVar5 = FUN_00469ca0();
  uStack_294 = CONCAT44(uStack_294._4_4_,(undefined4)uStack_294);
  uStack_29c = CONCAT44(uStack_29c._4_4_,(undefined4)uStack_29c);
  uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
  if ((cVar5 != '\0') &&
     (uStack_294 = CONCAT44(uStack_294._4_4_,(undefined4)uStack_294),
     uStack_29c = CONCAT44(uStack_29c._4_4_,(undefined4)uStack_29c),
     uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260),
     (float)param_1[0x14] <= DAT_00575538)) {
    DAT_007354a5 = 1;
    if (*(short *)(param_1 + 0x1c) == -1) {
      uStack_294 = CONCAT44(uStack_294._4_4_,(undefined4)uStack_294);
      uStack_29c = CONCAT44(uStack_29c._4_4_,(undefined4)uStack_29c);
      uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
      if (*(short *)(param_1 + 0x1b) == -1) goto LAB_0044c18a;
      uStack_294 = FUN_00463520();
      puVar15 = &uStack_260;
      uStack_260 = uStack_294;
LAB_0044c175:
      uVar7 = FUN_0043b670(param_1 + 6,puVar15);
      *(undefined2 *)(param_1 + 0x1a) = uVar7;
    }
    else if (*(short *)(param_1 + 0x1b) == -1) {
      uVar7 = FUN_0043b670(param_1 + 6,*(short *)(param_1 + 0x1c) * 0xc948 + DAT_005912a0 + 0x18);
      *(undefined2 *)(param_1 + 0x1a) = uVar7;
    }
    else {
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          puVar15 = (undefined8 *)(*(short *)(param_1 + 0x1c) * 0xc948 + DAT_005912a0 + 0x18);
          uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
          goto LAB_0044c175;
        }
      }
      uStack_29c = FUN_00463520();
      uStack_260 = uStack_29c;
      uVar7 = FUN_0043b670(param_1 + 6,&uStack_260);
      *(undefined2 *)(param_1 + 0x1a) = uVar7;
    }
    cStack_265 = '\x01';
  }
LAB_0044c18a:
  if (*(short *)((int)param_1 + 0x6a) == 3) {
    DAT_00597a10 = -1;
    DAT_00597a0e = 0xffff;
    if ((*(short *)(param_1 + 0x1b) != -1) && (DAT_00575538 < (float)param_1[0x14])) {
      cVar5 = FUN_0046d080();
      if (cVar5 == '\0') {
        local_120 = (float)param_1[8];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        uVar9 = (uint)(short)(SUB42(local_14,0) + uVar12);
        uVar13 = (int)uVar9 >> 0x1f;
        if ((int)((uVar9 ^ uVar13) - uVar13) < 2) {
          local_120 = (float)param_1[9];
          local_14 = (float)(int)ROUND(local_120);
          local_11c = local_120 - (float)(int)local_14;
          if ((int)local_120 < 0) {
            uVar12 = (ushort)(0 < (int)local_11c);
          }
          else {
            uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
          }
          uVar9 = (uint)(short)(SUB42(local_14,0) + uVar12);
          uVar13 = (int)uVar9 >> 0x1f;
          if ((int)((uVar9 ^ uVar13) - uVar13) < 2) goto LAB_0044edfd;
        }
      }
      else {
LAB_0044edfd:
        local_230 = (float)(int)*(short *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc);
        local_22c = (float)(int)*(short *)(DAT_005912b0 + 2 + *(short *)(param_1 + 0x1d) * 0x1fc);
        iVar14 = *(short *)(DAT_005912b0 + 10 +
                           (*(short *)(param_1 + 0x1d) * 0xfe + (int)*(short *)(param_1 + 0x1b)) * 2
                           ) * 0x1fc;
        fStack_248 = (float)(int)*(short *)(DAT_005912b0 + iVar14);
        local_14 = (float)(int)*(short *)(iVar14 + 2 + DAT_005912b0);
        fStack_244 = (float)(int)local_14;
        uVar7 = FUN_0043b670(&local_230,&fStack_248);
        *(undefined2 *)(param_1 + 0x1a) = uVar7;
        cStack_265 = '\x01';
      }
    }
  }
  cStack_27a = '\0';
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
LAB_0044c1b0:
    if (DAT_00575538 < (float)param_1[0x14]) goto LAB_0044c1d0;
    DAT_007cab41 = 0;
  }
  else {
    cVar5 = FUN_004687b0();
    if (cVar5 != '\0') goto LAB_0044c1b0;
LAB_0044c1d0:
    DAT_007354a5 = 1;
    sVar6 = *(short *)((int)param_1 + 0x6a);
    if ((((sVar6 != 3) || (*(short *)(param_1 + 0x1b) == -1)) ||
        ((byte)((byte)((ushort)((ushort)(NAN(_DAT_005755a0) || NAN((float)param_1[0x14])) << 10) >>
                      8) |
               (byte)((ushort)((ushort)(_DAT_005755a0 == (float)param_1[0x14]) << 0xe) >> 8)) ==
         0x40)) || ((float)param_1[0xe] < _DAT_005755a4)) {
      if (DAT_007cab41 == '\0') {
        if (((DAT_007cab1c < 3) && (local_251 == '\0')) && (DAT_0072edcc != '\0')) {
          if (sVar6 == 3) {
            if (*(short *)(param_1 + 0x1b) == -1) {
              FUN_0044f3d0();
              return;
            }
          }
          else {
            FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
            FUN_0047e2d0(&DAT_0072edcc,0x168,0,0xc,&DAT_00733b44,0,0);
          }
        }
        else if (((sVar6 == 3) && (*(short *)(param_1 + 0x1b) != -1)) &&
                (((byte)((byte)((ushort)((ushort)(NAN(_DAT_005755a0) || NAN((float)param_1[0x14]))
                                        << 10) >> 8) |
                        (byte)((ushort)((ushort)(_DAT_005755a0 == (float)param_1[0x14]) << 0xe) >> 8
                              )) != 0x40 &&
                 ((byte)((float)param_1[0xe] < _DAT_005755a4 |
                        (byte)((ushort)((ushort)(NAN((float)param_1[0xe]) || NAN(_DAT_005755a4)) <<
                                       10) >> 8)) == 1)))) {
          FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_0047e2d0(&DAT_0072dccc,0xf0,0,0xc,&DAT_00733b44,0,0);
        }
      }
    }
    else {
      bVar3 = true;
      sVar6 = 0;
      do {
        sVar16 = *(short *)(DAT_005912b0 + 0x2a +
                           (*(short *)(param_1 + 0x1d) * 0xfe + (int)sVar6) * 2);
        if ((sVar16 != -1) && ((*(ushort *)(DAT_005912a8 + 0x34 + sVar16 * 0x498) & 0x3000) == 0)) {
          uStack_260._4_4_ = 0;
          uStack_260._0_4_ = 0;
          local_14 = (float)FUN_00465610();
          puStack_264 = (undefined1 *)(float)(int)local_14;
          fVar19 = (float10)FUN_0043b710(&uStack_260,param_1 + 6);
          uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
          if (ABS(fVar19) <= (float10)(float)puStack_264) {
            bVar3 = false;
            uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
          }
        }
        sVar6 = sVar6 + 1;
      } while (sVar6 < 0x10);
      if ((*(short *)(param_1 + 0x3237) != -1) &&
         (*(short *)(param_1 + 0x3237) != *(short *)((int)param_1 + 0x86))) {
        FUN_0044eed5();
        return;
      }
      if (!bVar3) {
        FUN_0044c2e0();
        return;
      }
      if ('\0' < DAT_0073130c) {
        FUN_004b8ca0(acStack_114,0x7d2,0x2a);
        sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
        if (sVar6 == 0) {
          FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
        }
        FUN_004b8ca0(acStack_114,0x7d2,0x24);
        sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
        if (sVar6 == 0) {
          FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
        }
        FUN_004b8ca0(acStack_114,0x7d2,0x1e);
        sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
        if (sVar6 == 0) {
          FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
        }
        FUN_004b8ca0(acStack_114,0x7d2,0x1f);
        sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
        if (sVar6 == 0) {
          FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
        }
      }
      if ((float)param_1[0x14] <= DAT_00575538) {
        sVar6 = 0;
        uStack_124 = 0xffffffff;
        sVar16 = 1;
        iVar14 = 0xc948;
        do {
          if (((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
              (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) &&
             (*(short *)(DAT_005912a0 + 0x88 + iVar14) == 5)) {
            cVar5 = FUN_00415b80();
            if ((cVar5 == '\0') &&
               (uVar12 = *(ushort *)(DAT_005912a0 + 0x76 + iVar14),
               (*(ushort *)(DAT_005912a4 + 0x9ea + (short)uVar12 * 0xabc) & 0x10) == 0)) {
              sVar6 = sVar6 + 1;
              uStack_124 = (uint)uVar12;
            }
          }
          sVar16 = sVar16 + 1;
          iVar14 = iVar14 + 0xc948;
        } while (sVar16 < 0x40);
        if (0 < sVar6) {
          FUN_0046eeb0(acStack_114,(short)uStack_124 * 0xabc + DAT_005912a4 + 0x6c);
          FUN_0046d250();
          FUN_004d6070(acStack_114,&DAT_0056c5e4);
          if (sVar6 == 1) {
            sVar6 = FUN_004683b0();
            sVar6 = sVar6 + 0xa0;
          }
          else {
            sVar6 = FUN_004683b0();
            sVar6 = sVar6 + 0xa2;
          }
          FUN_004cd1a0(acStack_114,CONCAT44((int)sVar6,0x7d2));
          FUN_0046d380();
          FUN_0047e2d0(acStack_114,0xfa,0,0xc,&DAT_00733b44,0,0);
          FUN_0046aad0(DAT_00591570,0x32,(int)DAT_007353f2,(int)DAT_007353f2);
        }
      }
      cVar5 = FUN_0046d080();
      if (cVar5 == '\0') {
        local_120 = (float)param_1[8];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        uVar9 = (uint)(short)(SUB42(local_14,0) + uVar12);
        uVar13 = (int)uVar9 >> 0x1f;
        if ((int)((uVar9 ^ uVar13) - uVar13) < 2) {
          local_120 = (float)param_1[9];
          local_14 = (float)(int)ROUND(local_120);
          local_11c = local_120 - (float)(int)local_14;
          if ((int)local_120 < 0) {
            uVar12 = (ushort)(0 < (int)local_11c);
          }
          else {
            uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
          }
          uVar9 = (uint)(short)(SUB42(local_14,0) + uVar12);
          uVar13 = (int)uVar9 >> 0x1f;
          if ((int)((uVar9 ^ uVar13) - uVar13) < 2) goto LAB_0044c4e9;
        }
        uVar21 = FUN_004d5e10();
        param_1[0x29] = uVar21;
        param_1[0x14] = 0x3f800000;
        cVar5 = FUN_0046df70();
        if (cVar5 == '\0') {
          local_22c = 0.0;
          local_230 = 0.0;
          fStack_248 = (float)param_1[8] * (float)_DAT_00575548;
          fStack_244 = (float)param_1[9] * (float)_DAT_00575548;
          local_14 = fStack_244;
          uVar7 = FUN_0043b670(&fStack_248,&local_230);
          *(undefined2 *)(param_1 + 0x1a) = uVar7;
          cStack_265 = '\x01';
          fVar19 = (float10)FUN_00463e70();
          if ((float10)_DAT_005755e8 < fVar19 + (float10)_DAT_0057555c) {
            fVar19 = (float10)FUN_00463e70();
            local_270 = (double)CONCAT44(local_270._4_4_,(float)(fVar19 + (float10)_DAT_0057555c));
          }
          else {
            local_270 = (double)CONCAT44(local_270._4_4_,0x41a00000);
          }
          local_120 = (float)param_1[0x11];
          local_14 = (float)(int)ROUND(local_120);
          local_11c = local_120 - (float)(int)local_14;
          if ((int)local_120 < 0) {
            uVar12 = (ushort)(0 < (int)local_11c);
          }
          else {
            uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
          }
          sVar6 = FUN_0046b210((int)*(short *)(param_1 + 0x1a),
                               (int)(short)(SUB42(local_14,0) + uVar12));
          uVar9 = (int)sVar6 >> 0x1f;
          local_14 = (float)(((int)sVar6 ^ uVar9) - uVar9);
          if ((byte)((float)(int)local_14 < local_270._0_4_ |
                    (byte)((ushort)((ushort)(NAN((float)(int)local_14) || NAN(local_270._0_4_)) <<
                                   10) >> 8)) == 1) {
            fVar19 = (float10)FUN_004640a0(param_1,param_1 + 8);
            local_120 = (float)param_1[0x11];
            local_14 = (float)(int)ROUND(local_120);
            local_11c = local_120 - (float)(int)local_14;
            if ((int)local_120 < 0) {
              uVar12 = (ushort)(0 < (int)local_11c);
            }
            else {
              uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
            }
            FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar12),(float)fVar19);
            if (*(short *)(param_1 + 0x3235) < 0x18) {
              *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 3;
            }
          }
          param_1[8] = (float)param_1[8] * (float)_DAT_005755f0;
          local_14 = (float)param_1[9] * (float)_DAT_005755f0;
          param_1[9] = local_14;
        }
        else {
          fVar19 = (float10)FUN_004640a0();
          local_14 = (float)((float10)(float)param_1[0x12] -
                            fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448));
          param_1[0x12] = local_14;
          if ((byte)((float)param_1[0x12] < DAT_00575538 |
                    (byte)((ushort)((ushort)(NAN((float)param_1[0x12]) || NAN(DAT_00575538)) << 10)
                          >> 8)) == 1) {
            param_1[0x12] = 0;
          }
        }
      }
      else {
LAB_0044c4e9:
        cStack_27a = '\x01';
        uVar12 = *(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc);
        if ((((uVar12 & 2) != 0) && ((uVar12 & 0x80) == 0)) && (0 < *(short *)(param_1 + 0x323f))) {
          *(undefined2 *)((int)param_1 + 0xc8fa) = 0xffff;
        }
        if ((float)param_1[0x14] <= _DAT_0057555c) {
          param_1[0x14] = 0x40000000;
          uVar21 = FUN_004d5e10();
          param_1[0x29] = uVar21;
          DAT_00596d20 = 1;
          DAT_007cab1c = 0x7fff;
          if (DAT_00596d34 == '\0') {
            sVar6 = FUN_004d6770();
            if (sVar6 == 0) {
              _DAT_00591a98 = DAT_00591550;
              FUN_0046ab00((double)*(float *)(DAT_005912a4 + 0x44 +
                                             *(short *)((int)param_1 + 0x76) * 0xabc));
              FUN_004d6550();
              DAT_007cab18 = '\0';
            }
          }
          else {
            sVar6 = FUN_004d6770();
            if (sVar6 == 0) {
              _DAT_00591a98 = DAT_00591554;
              FUN_0046ab00((double)*(float *)(DAT_005912a4 + 0x44 +
                                             *(short *)((int)param_1 + 0x76) * 0xabc));
              FUN_004d6550();
              DAT_007cab18 = '\0';
            }
          }
        }
      }
    }
    DAT_007cab41 = 1;
  }
  if (((cStack_27a == '\0') && ((float)param_1[0x14] <= _DAT_0057555c)) || (local_251 != '\0')) {
    if ((byte)((byte)((ushort)((ushort)(NAN(_DAT_005755a0) || NAN((float)param_1[0x14])) << 10) >> 8
                     ) |
              (byte)((ushort)((ushort)(_DAT_005755a0 == (float)param_1[0x14]) << 0xe) >> 8)) == 0x40
       ) {
      param_1[0x14] = 0;
    }
  }
  else {
    FUN_00422340();
    local_14 = (float)param_1[0x14] + (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
    param_1[0x14] = local_14;
    cVar5 = FUN_0046d080();
    if (cVar5 == '\0') {
      param_1[8] = (float)param_1[8] * (float)_DAT_005755f8;
      local_14 = (float)param_1[9] * (float)_DAT_005755f8;
      param_1[9] = local_14;
    }
    if (_DAT_005755a8 < (float)param_1[0x14]) {
      sVar6 = FUN_004d6770();
      if (sVar6 == 0) {
        sVar6 = FUN_004d6770();
        if (sVar6 == 0) {
          DAT_007cab18 = '\x01';
        }
      }
    }
    if ((_DAT_005755a8 <= (float)param_1[0x14]) && (DAT_007cab18 != '\0')) {
      DAT_007cab18 = 0;
      sVar6 = FUN_004d6770();
      if (sVar6 == 0) {
        FUN_0046aad0(DAT_00591558,0x32,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      param_1[7] = 0;
      param_1[6] = param_1[7];
      local_230 = (float)(int)*(short *)(DAT_005912b0 +
                                        *(short *)(DAT_005912b0 + 10 +
                                                  (*(short *)(param_1 + 0x1d) * 0xfe +
                                                  (int)*(short *)(param_1 + 0x1b)) * 2) * 0x1fc);
      local_22c = (float)(int)*(short *)(DAT_005912b0 + 2 +
                                        *(short *)(DAT_005912b0 + 10 +
                                                  (*(short *)(param_1 + 0x1d) * 0xfe +
                                                  (int)*(short *)(param_1 + 0x1b)) * 2) * 0x1fc);
      fStack_248 = (float)(int)*(short *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc);
      local_14 = (float)(int)*(short *)(DAT_005912b0 + 2 + *(short *)(param_1 + 0x1d) * 0x1fc);
      fStack_244 = (float)(int)local_14;
      sVar6 = FUN_0043b670(&fStack_248,&local_230,DAT_00575600,param_1 + 6);
      iVar14 = sVar6 + 0xb4;
      FUN_0043b4a0((int)(short)((short)iVar14 +
                               ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >> 0x28) -
                               (short)(iVar14 >> 0x1f)) * -0x168));
      param_1[9] = 0;
      param_1[8] = param_1[9];
      cVar5 = FUN_0046df70();
      if (cVar5 == '\0') {
        fVar19 = (float10)FUN_004642e0(param_1,param_1 + 8);
        local_120 = (float)param_1[0x11];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar12),(float)fVar19);
      }
      else {
        fVar19 = (float10)FUN_004642e0();
        param_1[0x12] = (float)fVar19;
      }
      sVar6 = *(short *)(DAT_005912b0 + 10 +
                        (*(short *)(param_1 + 0x1d) * 0xfe + (int)*(short *)(param_1 + 0x1b)) * 2);
      *(short *)(param_1 + 0x25) = *(short *)(param_1 + 0x1d);
      local_28c = (float)((uint)local_28c & 0xffffff00);
      if (DAT_00735406 != -1) {
        sVar16 = FUN_0046b920();
        sVar8 = FUN_0046b920();
        if (sVar8 == sVar16) {
          sVar16 = FUN_0046cdd0();
          if (1 < sVar16) {
            sVar8 = 1;
            if (1 < sVar16) {
              while( true ) {
                sVar6 = FUN_0046b920();
                if (sVar6 == -1) break;
                *(short *)(param_1 + 0x1d) = sVar6;
                FUN_00467bd0();
                FUN_004a7fc0();
                if ((DAT_00735406 == -1) || (sVar8 = sVar8 + 1, sVar16 <= sVar8)) break;
              }
            }
            local_28c = (float)CONCAT31(local_28c._1_3_,1);
          }
        }
      }
      *(short *)(param_1 + 0x1d) = sVar6;
      FUN_00467bd0();
      *(undefined2 *)((int)param_1 + 0x6a) = 0xffff;
      *(undefined2 *)(param_1 + 0x1b) = 0xffff;
      *(undefined2 *)(param_1 + 0x1c) = 0xffff;
      param_1[0xe] = (float)param_1[0xe] - _DAT_005755a4;
      FUN_00477c70();
      FUN_00872384();
      FUN_004b6b90();
      FUN_004b6990();
      FUN_004b6850();
      FUN_00477c40();
      FUN_004703e0(*(int *)(DAT_00596d10 + 0x18),*(int *)(DAT_00596d10 + 0x1c),
                   *(int *)(DAT_00596d10 + 0x18) + 0x22,*(int *)(DAT_00596d10 + 0x1c) + 0x22);
      FUN_00448090();
      if (*(short *)(DAT_005912b0 + 0xbc + *(short *)(DAT_005912a0 + 0x74) * 0x1fc) < 0) {
        FUN_0046ede0();
      }
      else {
        FUN_0046ebf0();
      }
      FUN_0046ee50(DAT_00575538,DAT_00575538);
      FUN_0047bb30();
      FUN_0047b8c0();
      DAT_00596d20 = 1;
      DAT_00596d26 = 1;
      DAT_00596d22 = 1;
      DAT_00596d23 = 1;
      DAT_00596d24 = 1;
      DAT_00597a10 = 0xffff;
      DAT_00597a0e = 0xffff;
      DAT_00734c1e = 0xffff;
      DAT_007d17dc = 0xffff;
      DAT_007d17ca = FUN_004683b0();
      DAT_00596d30 = 0;
      DAT_00596d31 = 0;
      DAT_007cab1c = 0x7fff;
      sVar6 = FUN_004683b0();
      DAT_007353f4 = sVar6 + 0x1e;
      FUN_00475b80(DAT_00591af4,0);
      DAT_00734c18 = 0;
      sVar6 = 0;
      do {
        sVar16 = FUN_004683b0();
        iVar14 = (int)sVar6;
        sVar6 = sVar6 + 1;
        (&DAT_00734c20)[iVar14] = sVar16 + 1;
      } while (sVar6 < 1000);
      DAT_005997b4 = *(undefined2 *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc);
      DAT_005997b6 = *(undefined2 *)(DAT_005912b0 + 2 + *(short *)(param_1 + 0x1d) * 0x1fc);
      sVar6 = FUN_00465550();
      local_240 = 0;
      sVar16 = 1;
      iVar14 = 0xc948;
      do {
        if ((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
           (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) {
          cVar5 = FUN_004687b0();
          if (cVar5 == '\0') {
            if (*(short *)(DAT_005912a0 + 0x88 + iVar14) == 5) {
              cVar5 = FUN_00415b80();
              if (cVar5 == '\0') {
                *(undefined1 *)(DAT_005912a0 + 0xb8 + iVar14) = 0;
                local_240 = local_240 + 1;
              }
            }
            if (*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') {
              sVar8 = FUN_00465550();
              if (sVar6 < sVar8) {
                sVar6 = sVar8;
              }
            }
          }
        }
        sVar16 = sVar16 + 1;
        iVar14 = iVar14 + 0xc948;
      } while (sVar16 < 0x40);
      sVar16 = 0;
      if (0 < sVar6) {
        do {
          FUN_00466cb0();
          sVar16 = sVar16 + 1;
        } while (sVar16 < sVar6);
      }
      FUN_00431480();
      FUN_00431500();
      FUN_00448910();
      local_120 = (float)FUN_0046b9b0();
      iVar14 = local_120._0_2_ * 0x1fc;
      if (*(short *)(iVar14 + 0x90 + DAT_005912b0) < 1) {
        *(undefined2 *)(iVar14 + 0x90 + DAT_005912b0) = 1;
      }
      if (*(short *)(*(short *)(param_1 + 0x1d) * 0x1fc + 0x90 + DAT_005912b0) < 1) {
        *(undefined2 *)(*(short *)(param_1 + 0x1d) * 0x1fc + 0x90 + DAT_005912b0) = 1;
      }
      FUN_00467970((int)*(short *)(param_1 + 0x1d),0,1);
      param_1[0x14] = 0xc479c000;
      FUN_0041af90((int)*(short *)(param_1 + 0x1d),0);
      FUN_00426dd0();
      FUN_00432470();
      param_1[0x14] = 0;
      FUN_00470120();
      FUN_004701f0();
      FUN_00470120();
      FUN_00470150();
      FUN_00470120();
      if (*(short *)(iVar14 + 0x92 + DAT_005912b0) == -1) {
        sVar6 = FUN_004683b0();
        acStack_114[0] = '\0';
        FUN_004cd1a0(acStack_114,0x7d2,(int)(short)(sVar6 + 0x2b));
        FUN_004d6070(acStack_114,&DAT_0056c5e0);
        FUN_0046eeb0(auStack_228,DAT_005912b0 + iVar14 + 0xcc);
        FUN_0046d250();
        FUN_004d6070(acStack_114,auStack_228);
        FUN_004d6070(acStack_114,&DAT_0056c5e0);
        FUN_004cd1a0(acStack_114,0x7d2,0x30);
        FUN_004d6070(acStack_114,&DAT_0056c5e0);
        FUN_00468600(DAT_00735458,DAT_0073545c,DAT_00735460,CONCAT22(extraout_var,DAT_00735464),
                     auStack_228);
        FUN_004d6070(acStack_114,auStack_228);
        FUN_004d6070(acStack_114,&DAT_0056c624);
        sVar16 = 0;
        sVar6 = 0;
        do {
          if (*(short *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc + 0x2a + sVar6 * 2) != -1
             ) {
            sVar16 = sVar16 + 1;
          }
          sVar6 = sVar6 + 1;
        } while (sVar6 < 0x10);
        if (sVar16 == 0) {
          FUN_004d6070(acStack_114,&DAT_0056c5e0);
          FUN_004cd1a0(acStack_114,0x7d2,0x31);
        }
        if (0 < (short)local_240) {
          FUN_004d6070(acStack_114,&DAT_0056c628);
          FUN_00465d90((int)(short)local_240,acStack_114,1);
          FUN_004d6070(acStack_114,&DAT_0056c5e0);
          if ((short)local_240 == 1) {
            uVar21 = 0xa4;
          }
          else {
            uVar21 = 0xa5;
          }
          FUN_004cd1a0(acStack_114,CONCAT44(uVar21,0x7d2));
          FUN_004d6070(acStack_114,&DAT_0056c62c);
        }
        FUN_0046d380();
        FUN_0047e2d0(acStack_114,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
      else {
        FUN_00467cf0();
      }
      if ((DAT_00735406 != -1) && (local_28c._0_1_ == '\0')) {
        sVar6 = FUN_0046b920();
        sVar16 = FUN_0046b920();
        if (sVar6 != sVar16) {
          sVar6 = 0;
          do {
            sVar16 = sVar6 + 8;
            (&DAT_00735404)[sVar6] = 0xffff;
            (&DAT_00735406)[sVar6] = 0xffff;
            (&DAT_00735408)[sVar6] = 0xffff;
            (&DAT_0073540a)[sVar6] = 0xffff;
            (&DAT_0073540c)[sVar6] = 0xffff;
            (&DAT_0073540e)[sVar6] = 0xffff;
            (&DAT_00735410)[sVar6] = 0xffff;
            (&DAT_00735412)[sVar6] = 0xffff;
            sVar6 = sVar16;
          } while (sVar16 < 0x20);
        }
      }
      FUN_004a7fc0();
      FUN_004a8080();
      FUN_004a99f0();
      DAT_00596d29 = 1;
      DAT_00596d2a = 1;
      DAT_00596d2b = 1;
      DAT_00596d2d = 1;
      DAT_00596d2c = 1;
      DAT_00734c1a = 0xffff;
      DAT_007354b4 = 0;
      FUN_004216b0();
      FUN_0046d4b0();
      iVar14 = *(short *)((int)param_1 + 0x76) * 0xabc;
      if ((*(ushort *)(iVar14 + 0xa24 + DAT_005912a4) & 0x80) == 0) {
        *(undefined2 *)(param_1 + 0x323f) = 0;
        *(undefined2 *)((int)param_1 + 0xc8fa) = 1;
      }
      else {
        *(short *)(param_1 + 0x323f) = *(short *)(iVar14 + 0xa00 + DAT_005912a4) + -1;
        *(undefined2 *)((int)param_1 + 0xc8fa) = 0;
      }
      param_1[0x3239] = 0;
      param_1[0x323c] = 0;
      param_1[0x323a] = 0;
      FUN_00478e50();
      FUN_00432470();
      FUN_00419210();
      FUN_00477c40();
      FUN_0046bbf0();
      FUN_004b6b90();
      FUN_00477c40();
      FUN_0046bbf0();
      FUN_004b6b90();
      FUN_00477c70();
      FUN_0046a870();
      FUN_0047e430();
      FUN_004232d0();
      return;
    }
    if (_DAT_005755a8 < (float)param_1[0x14]) {
      sVar6 = FUN_0046efb0();
      local_14 = (float)(int)sVar6 /
                 *(float *)(DAT_005912a4 + 0x44 + *(short *)((int)param_1 + 0x76) * 0xabc);
      iVar14 = FUN_004d5e10();
      local_240 = iVar14 - param_1[0x29];
      uStack_23c = 0;
      if (local_14 < (float)local_240) {
        sVar6 = FUN_004d6770();
        if (sVar6 != 0) {
          FUN_004d67d0();
        }
        sVar6 = FUN_004d6770();
        if (sVar6 != 0) {
          FUN_004d67d0();
        }
        if (DAT_007cab18 == '\0') {
          DAT_007cab18 = '\x01';
          FUN_0046aad0(DAT_00591558,0x32,(int)DAT_007353f2,(int)DAT_007353f2);
        }
      }
    }
  }
  cVar5 = FUN_00469ca0();
  if (((cVar5 != '\0') && ((float)param_1[0x14] <= DAT_00575538)) && (local_251 == '\0')) {
    DAT_007354a5 = 1;
    cVar5 = FUN_0046df70();
    if (cVar5 == '\0') {
      if ((float)_DAT_005755b0 <= ABS((float)param_1[8])) {
        local_22c = 0.0;
        local_230 = 0.0;
        fStack_248 = (float)param_1[8] * (float)_DAT_00575548;
        fStack_244 = (float)param_1[9] * (float)_DAT_00575548;
        local_14 = fStack_244;
        sVar6 = FUN_0043b670(&local_230,&fStack_248);
        iVar14 = sVar6 + 0xb4;
        *(short *)(param_1 + 0x1a) =
             (short)iVar14 +
             ((short)((ulonglong)((longlong)iVar14 * 0xb60b60b7) >> 0x28) - (short)(iVar14 >> 0x1f))
             * -0x168;
        cStack_265 = 1;
        FUN_0044c8d0();
        return;
      }
      if ((float)_DAT_005755b0 <= ABS((float)param_1[9])) {
        FUN_0044fff0();
        return;
      }
      FUN_0044c8d0();
      return;
    }
    fVar19 = (float10)FUN_004640a0();
    local_14 = (float)((float10)(float)param_1[0x12] -
                      fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448));
    param_1[0x12] = local_14;
    if ((byte)((float)param_1[0x12] < (float)_DAT_00575540 |
              (byte)((ushort)((ushort)(NAN((float)param_1[0x12]) || NAN((float)_DAT_00575540)) << 10
                             ) >> 8)) == 1) {
      param_1[0x12] = 0;
      FUN_0044c8d0();
      return;
    }
  }
  fVar19 = (float10)FUN_00463e70();
  local_14 = (float)(int)ROUND(fVar19);
  local_120 = (float)fVar19;
  local_11c = (float)(fVar19 - (float10)(int)local_14);
  if ((int)local_120 < 0) {
    uVar12 = (ushort)(0 < (int)local_11c);
  }
  else {
    uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
  }
  sVar16 = SUB42(local_14,0) + uVar12;
  sVar6 = 0;
  if (cStack_265 == '\0') {
LAB_0044c92e:
    if ((((float)param_1[0x14] <= DAT_00575538) && (local_251 == '\0')) && (cStack_265 == '\0')) {
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') goto LAB_0044c980;
      }
      DAT_007354a5 = 1;
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          local_14 = (float)param_1[0x11] -
                     (float)(int)sVar16 * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
          param_1[0x11] = local_14;
          sVar6 = -1;
          goto LAB_0044c980;
        }
      }
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          local_14 = (float)(int)sVar16 * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
                     (float)param_1[0x11];
          param_1[0x11] = local_14;
          sVar6 = 1;
        }
      }
    }
  }
  else {
    dStack_278 = (double)(int)sVar16 * (double)CONCAT44(_DAT_0073544c,_DAT_00735448);
    local_120 = (float)param_1[0x11];
    local_14 = (float)(int)ROUND(local_120);
    local_11c = local_120 - (float)(int)local_14;
    if ((int)local_120 < 0) {
      uVar12 = (ushort)(0 < (int)local_11c);
    }
    else {
      uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
    }
    sVar8 = FUN_0046b210((int)*(short *)(param_1 + 0x1a),(int)(short)(SUB42(local_14,0) + uVar12));
    uVar9 = (int)sVar8 >> 0x1f;
    local_14 = (float)(((int)sVar8 ^ uVar9) - uVar9);
    if (((double)(int)local_14 <= dStack_278) || (local_251 != '\0')) goto LAB_0044c92e;
    for (fVar2 = (float)(int)*(short *)(param_1 + 0x1a) - (float)param_1[0x11];
        _DAT_00575604 <= fVar2; fVar2 = fVar2 - _DAT_00575604) {
    }
    bVar11 = fVar2 < DAT_00575538 |
             (byte)((ushort)((ushort)(NAN(fVar2) || NAN(DAT_00575538)) << 10) >> 8);
    while (bVar11 == 1) {
      fVar2 = fVar2 + _DAT_00575604;
      bVar11 = fVar2 < DAT_00575538 |
               (byte)((ushort)((ushort)(NAN(fVar2) || NAN(DAT_00575538)) << 10) >> 8);
    }
    if (fVar2 <= _DAT_00575608) {
      local_14 = (float)param_1[0x11] + (float)dStack_278;
      param_1[0x11] = local_14;
      sVar6 = 1;
    }
    else {
      local_14 = (float)param_1[0x11] - (float)dStack_278;
      param_1[0x11] = local_14;
      sVar6 = -1;
    }
  }
LAB_0044c980:
  if ((float)_DAT_005755b8 <= (float)param_1[0x11]) {
    local_14 = (float)param_1[0x11] - (float)_DAT_005755b8;
    param_1[0x11] = local_14;
  }
  if ((byte)((float)param_1[0x11] < (float)_DAT_00575540 |
            (byte)((ushort)((ushort)(NAN((float)param_1[0x11]) || NAN((float)_DAT_00575540)) << 10)
                  >> 8)) == 1) {
    local_14 = (float)param_1[0x11] + (float)_DAT_005755b8;
    param_1[0x11] = local_14;
  }
  DAT_007cab1b = '\0';
  cVar5 = FUN_00469ca0();
  if ((cVar5 != '\0') && (local_251 == '\0')) {
    DAT_007354a5 = 1;
    cVar5 = FUN_00464760();
    if ((cVar5 != '\0') &&
       ((((float)param_1[0x14] <= DAT_00575538 && (DAT_00575538 < (float)param_1[0xe])) &&
        ((float)param_1[0x13] <= DAT_00575538)))) {
      fVar19 = (float10)FUN_0046e060();
      if (fVar19 <= (float10)(float)param_1[0xe]) {
        DAT_007cab1b = '\x01';
      }
    }
  }
  if (DAT_00575538 < (float)param_1[0x13]) {
LAB_0044ca59:
    if (0 < *(short *)(param_1 + 0x3235)) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + -1;
    }
  }
  else {
    cVar5 = FUN_00469ca0();
    if (((cVar5 == '\0') || (DAT_00575538 < (float)param_1[0x14])) || (local_251 != '\0'))
    goto LAB_0044ca59;
    DAT_007354a5 = 1;
    cVar5 = FUN_0046df70();
    if (cVar5 == '\0') {
      if ((DAT_007cab1b == '\0') || (DAT_0073548c != '\0')) {
        fVar19 = (float10)FUN_004642e0();
        fVar19 = (float10)FUN_004640a0(param_1,param_1 + 8,(float)fVar19);
        local_120 = (float)param_1[0x11];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        FUN_0043b4e0((int)(short)(SUB42(local_14,0) + uVar12),
                     (float)(fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448)));
      }
      else {
        fVar19 = (float10)FUN_004642e0();
        local_14 = (float)(fVar19 * (float10)_DAT_00575610);
        fVar19 = (float10)FUN_004640a0(param_1,param_1 + 8,local_14);
        local_120 = (float)param_1[0x11];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        FUN_0043b4e0((int)(short)(SUB42(local_14,0) + uVar12),
                     (float)(fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448)));
      }
    }
    else {
      fVar19 = (float10)FUN_004640a0();
      local_14 = (float)(fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
                        (float10)(float)param_1[0x12]);
      param_1[0x12] = local_14;
      fVar19 = (float10)FUN_004642e0();
      if ((byte)(fVar19 < (float10)(float)param_1[0x12] |
                (byte)((ushort)((ushort)(NAN(fVar19) || NAN((float10)(float)param_1[0x12])) << 10)
                      >> 8)) == 1) {
        fVar19 = (float10)FUN_004642e0();
        param_1[0x12] = (float)fVar19;
      }
    }
    if (*(short *)(param_1 + 0x3235) < 0x18) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 1;
    }
  }
  *(undefined2 *)(param_1 + 0x323e) = 0;
  if ((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc) & 1) != 0) {
    if (sVar6 == 0) {
      fVar19 = (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) * (float10)_DAT_00575618;
      if (fVar19 <= (float10)(float)param_1[0x3239]) {
        local_14 = (float)((float10)(float)param_1[0x3239] - fVar19);
        param_1[0x3239] = local_14;
      }
      else if (-(float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) * (float10)_DAT_00575618 <
               (float10)(float)param_1[0x3239]) {
        param_1[0x3239] = 0;
      }
      else {
        local_14 = (float)((float10)(float)param_1[0x3239] + fVar19);
        param_1[0x3239] = local_14;
      }
    }
    else {
      if ((0 < sVar6) &&
         ((byte)((float)param_1[0x3239] < _DAT_005755c0 |
                (byte)((ushort)((ushort)(NAN((float)param_1[0x3239]) || NAN(_DAT_005755c0)) << 10)
                      >> 8)) == 1)) {
        local_14 = (float)param_1[0x3239] + (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
        param_1[0x3239] = local_14;
      }
      if ((sVar6 < 0) && (_DAT_005755c4 < (float)param_1[0x3239])) {
        local_14 = (float)param_1[0x3239] - (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
        param_1[0x3239] = local_14;
      }
    }
    if (((sVar6 < 1) && (cStack_265 == '\0')) || ((float)param_1[0x3239] <= _DAT_005755c8)) {
      if (((sVar6 < 0) || (cStack_265 != '\0')) &&
         ((byte)((float)param_1[0x3239] < _DAT_00575620 |
                (byte)((ushort)((ushort)(NAN((float)param_1[0x3239]) || NAN(_DAT_00575620)) << 10)
                      >> 8)) == 1)) {
        *(undefined2 *)(param_1 + 0x323e) = 0xffff;
      }
      else {
        *(undefined2 *)(param_1 + 0x323e) = 0;
      }
    }
    else {
      *(undefined2 *)(param_1 + 0x323e) = 1;
    }
    if (((*(short *)(param_1 + 0x323e) != 0) &&
        ((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc) & 2) != 0)) &&
       (*(short *)(param_1 + 0x3235) < 0x18)) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 2;
    }
  }
  if ((DAT_00575538 < (float)param_1[0x13]) || (DAT_00575538 < (float)param_1[0x14])) {
    if (((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)((int)param_1 + 0x76) * 0xabc) & 1) != 0) &&
       (_DAT_005755a8 < (float)param_1[0x14])) {
      param_1[0x3239] = 0;
    }
    if (0 < *(short *)(param_1 + 0x3235)) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + -1;
    }
  }
  fVar19 = (float10)FUN_00463550();
  if ((((float10)(float)param_1[0x15] < fVar19) && (cStack_27b == '\0')) && (local_251 == '\0')) {
    fVar19 = (float10)FUN_00463680();
    local_14 = (float)(fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
                      (float10)(float)param_1[0x15]);
    param_1[0x15] = local_14;
    DAT_00596d21 = 1;
  }
  fVar19 = (float10)FUN_004637a0();
  if (((float10)(float)param_1[0x16] < fVar19) && (cStack_27b == '\0')) {
    cVar5 = FUN_004687b0();
    if ((cVar5 == '\0') &&
       ((byte)(_DAT_0073549c < (float)_DAT_00575540 |
              (byte)((ushort)((ushort)(NAN(_DAT_0073549c) || NAN((float)_DAT_00575540)) << 10) >> 8)
              ) == 1)) {
      fVar19 = (float10)FUN_004638e0();
      local_14 = (float)(fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
                        (float10)(float)param_1[0x16]);
      param_1[0x16] = local_14;
      DAT_00596d21 = 1;
    }
  }
  if ((_DAT_0057555c < (float)param_1[0x14]) && (local_251 == '\0')) {
    local_230 = (float)(int)*(short *)(DAT_005912b0 + *(short *)(param_1 + 0x1d) * 0x1fc);
    local_22c = (float)(int)*(short *)(DAT_005912b0 + 2 + *(short *)(param_1 + 0x1d) * 0x1fc);
    iVar14 = *(short *)(DAT_005912b0 + 10 +
                       (*(short *)(param_1 + 0x1d) * 0xfe + (int)*(short *)(param_1 + 0x1b)) * 2) *
             0x1fc;
    fStack_248 = (float)(int)*(short *)(DAT_005912b0 + iVar14);
    local_14 = (float)(int)*(short *)(iVar14 + 2 + DAT_005912b0);
    fStack_244 = (float)(int)local_14;
    uStack_124 = FUN_0043b670(&local_230,&fStack_248);
    fVar19 = (float10)FUN_00463e70();
    if ((float10)_DAT_005755a8 < fVar19) {
      fVar19 = (float10)FUN_00463e70();
      puStack_264 = (undefined1 *)(float)fVar19;
    }
    else {
      puStack_264 = (undefined1 *)0x41f00000;
    }
    local_120 = (float)param_1[0x11];
    local_14 = (float)(int)ROUND(local_120);
    local_11c = local_120 - (float)(int)local_14;
    if ((int)local_120 < 0) {
      uVar12 = (ushort)(0 < (int)local_11c);
    }
    else {
      uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
    }
    sVar6 = FUN_0046b210((int)(short)(SUB42(local_14,0) + uVar12),(int)(short)uStack_124);
    uVar9 = (int)sVar6 >> 0x1f;
    local_14 = (float)(((int)sVar6 ^ uVar9) - uVar9);
    fVar2 = (float)(int)local_14;
    bVar11 = fVar2 < (float)puStack_264 |
             (byte)((ushort)((ushort)(NAN(fVar2) || NAN((float)puStack_264)) << 10) >> 8) |
             (byte)((ushort)((ushort)(fVar2 == (float)puStack_264) << 0xe) >> 8);
    if (bVar11 == 1 || bVar11 == 0x40) {
      sVar6 = FUN_0046efb0();
      local_14 = (float)(int)sVar6;
      local_270 = (double)(int)local_14 * _DAT_00575560;
      iVar14 = FUN_004d5e10();
      local_240 = iVar14 - param_1[0x29];
      uStack_23c = 0;
      local_14 = ((float)local_240 *
                 *(float *)(DAT_005912a4 + 0x44 + *(short *)((int)param_1 + 0x76) * 0xabc)) /
                 (float)local_270;
      fVar19 = (float10)*(float *)(DAT_005912a4 + 0x44 + *(short *)((int)param_1 + 0x76) * 0xabc);
      if ((byte)((byte)((ushort)((ushort)(NAN((float10)0) || NAN(fVar19)) << 10) >> 8) |
                (byte)((ushort)((ushort)((float10)0 == fVar19) << 0xe) >> 8)) != 0x40) {
        if (DAT_00596d34 == '\0') {
          fVar20 = (float10)1;
        }
        else {
          fVar20 = (float10)_DAT_005755d0;
        }
        local_14 = (float)((float10)local_14 - (fVar20 * (float10)_DAT_00575568) / fVar19);
      }
      local_128 = local_14;
      if ((float)_DAT_00575540 < local_14) {
        if (DAT_005914e0 == '\0') {
          _DAT_007354a0 = local_14 * (float)_DAT_00575628 - (float)_DAT_00575630;
        }
        if (_DAT_005755d8 < local_14) {
          local_128 = 50.0;
        }
        local_120 = (float)param_1[0x11];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar12),
                     local_128 * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448),param_1 + 6);
        if ((*(short *)(param_1 + 0x3235) < 0x20) &&
           (*(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 4,
           0x20 < *(short *)(param_1 + 0x3235))) {
          *(undefined2 *)(param_1 + 0x3235) = 0x20;
        }
      }
    }
  }
  cVar5 = FUN_0046df70();
  if (cVar5 != '\0') {
    if (DAT_005997bc < (float)param_1[0x12]) {
      param_1[0x12] = DAT_005997bc;
    }
    if (local_251 == '\0') {
      fVar19 = (float10)FUN_004642e0();
      fVar19 = ((float10)(float)param_1[0x12] * (float10)_DAT_00575638 * (float10)_DAT_00575640) /
               fVar19;
      local_14 = (float)(int)ROUND(fVar19);
      local_120 = (float)fVar19;
      local_11c = (float)(fVar19 - (float10)(int)local_14);
      if ((int)local_120 < 0) {
        uStack_124 = (uint)(0 < (int)local_11c);
      }
      else {
        uStack_124 = -(uint)(0x80000000 < (uint)local_11c);
      }
      uStack_124 = (int)local_14 + uStack_124;
      if (0x18 < (short)uStack_124) {
        uStack_124 = 0x18;
      }
      if (*(short *)(param_1 + 0x3235) < (short)uStack_124) {
        *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 1;
      }
      else {
        *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + -1;
      }
    }
    else {
      local_14 = (float)param_1[0x12] * (float)_DAT_005755e0;
      param_1[0x12] = local_14;
      if (0 < *(short *)(param_1 + 0x3235)) {
        *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + -1;
      }
    }
    FUN_0043b020();
  }
  if (DAT_005997bc < (float)param_1[8]) {
    param_1[8] = DAT_005997bc;
  }
  fVar2 = -DAT_005997bc;
  if ((byte)((float)param_1[8] < fVar2 |
            (byte)((ushort)((ushort)(NAN((float)param_1[8]) || NAN(fVar2)) << 10) >> 8)) == 1) {
    param_1[8] = fVar2;
  }
  if (_DAT_005997c0 < (float)param_1[9]) {
    param_1[9] = _DAT_005997c0;
  }
  fVar2 = -_DAT_005997c0;
  if ((byte)((float)param_1[9] < fVar2 |
            (byte)((ushort)((ushort)(NAN((float)param_1[9]) || NAN(fVar2)) << 10) >> 8)) == 1) {
    param_1[9] = fVar2;
  }
  param_1[6] = (float)param_1[8] * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
               (float)param_1[6];
  local_14 = (float)param_1[9] * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
             (float)param_1[7];
  param_1[7] = local_14;
  if ((*(short *)((int)param_1 + 0x6a) == 3) && (*(short *)(param_1 + 0x1b) != -1)) {
    sVar6 = 0;
    bVar3 = true;
    do {
      sVar16 = *(short *)(DAT_005912b0 + 0x2a + (*(short *)(param_1 + 0x1d) * 0xfe + (int)sVar6) * 2
                         );
      if ((sVar16 != -1) && ((*(ushort *)(DAT_005912a8 + 0x34 + sVar16 * 0x498) & 0x3000) == 0)) {
        uStack_260._4_4_ = 0;
        uStack_260._0_4_ = 0;
        local_14 = (float)FUN_00465610();
        dStack_278 = (double)CONCAT44(dStack_278._4_4_,(float)(int)local_14);
        fVar19 = (float10)FUN_0043b710(&uStack_260,param_1 + 6);
        uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
        if (ABS(fVar19) <= (float10)dStack_278._0_4_) {
          bVar3 = false;
          uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
        }
      }
      sVar6 = sVar6 + 1;
    } while (sVar6 < 0x10);
    if (bVar3) {
      if (((DAT_007cab34 == '\0') && ((float)param_1[0x14] <= DAT_00575538)) &&
         ((float)_DAT_00575548 <= (float)param_1[0xe])) {
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
        DAT_00596d20 = 1;
        if ('\0' < DAT_0073130c) {
          FUN_004b8ca0(acStack_114,0x7d2,0x2a);
          sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
          if (sVar6 == 0) {
            FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
          }
          FUN_004b8ca0(acStack_114,0x7d2,0x24);
          sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
          if (sVar6 == 0) {
            FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
          }
          FUN_004b8ca0(acStack_114,0x7d2,0x1e);
          sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
          if (sVar6 == 0) {
            FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
          }
          FUN_004b8ca0(acStack_114,0x7d2,0x1f);
          sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
          if (sVar6 == 0) {
            FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
          }
        }
      }
      DAT_007cab34 = '\x01';
    }
    else {
      DAT_007cab34 = '\0';
    }
  }
  if (DAT_00575538 < (float)param_1[0x13]) {
    param_1[0x13] = (float)param_1[0x13] - _DAT_0057555c;
  }
  if (DAT_00575538 < (float)param_1[0xf]) {
    param_1[0xf] = (float)param_1[0xf] - _DAT_0057555c;
  }
  if (DAT_00575538 < (float)param_1[0x17]) {
    fVar19 = (float10)FUN_0046c080();
    local_14 = (float)((float10)(float)param_1[0x17] -
                      fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448));
    param_1[0x17] = local_14;
    fVar19 = (float10)FUN_0046c160();
    local_128 = (float)fVar19;
    if ((float10)_DAT_00575668 < fVar19) {
      local_128 = 0.7;
    }
    fVar19 = (float10)FUN_004642e0();
    local_128 = (float)(((float10)1 - (float10)local_128) * fVar19);
    if (local_128 < (float)param_1[8]) {
      local_14 = (float)((float10)(float)param_1[8] -
                        (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) *
                        (float10)_DAT_00575670);
      param_1[8] = local_14;
    }
    if ((float)param_1[8] < -local_128) {
      local_14 = (float)((float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) *
                         (float10)_DAT_00575670 + (float10)(float)param_1[8]);
      param_1[8] = local_14;
    }
    if (local_128 < (float)param_1[9]) {
      local_14 = (float)((float10)(float)param_1[9] -
                        (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) *
                        (float10)_DAT_00575670);
      param_1[9] = local_14;
    }
    if ((float)param_1[9] < -local_128) {
      local_14 = (float)((float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) *
                         (float10)_DAT_00575670 + (float10)(float)param_1[9]);
      param_1[9] = local_14;
    }
  }
  else {
    param_1[0x17] = 0;
  }
  cVar5 = FUN_00463b30(param_1,&local_128);
  if (cVar5 != '\0') {
    fVar2 = (float)param_1[0xe];
    fVar4 = fVar2 - (float)(int)ROUND(fVar2);
    if ((int)fVar2 < 0) {
      uStack_124 = (uint)(0 < (int)fVar4);
    }
    else {
      uStack_124 = -(uint)(0x80000000 < (uint)fVar4);
    }
    uStack_124 = (int)ROUND(fVar2) + uStack_124;
    param_1[0xe] = local_128 * (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448) +
                   (float)param_1[0xe];
    local_120 = (float)param_1[0xe];
    local_14 = (float)(int)ROUND(local_120);
    local_11c = local_120 - (float)(int)local_14;
    if ((int)local_120 < 0) {
      uVar12 = (ushort)(0 < (int)local_11c);
    }
    else {
      uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
    }
    if ((ushort)(SUB42(local_14,0) + uVar12) != (short)uStack_124) {
      DAT_00596d24 = 1;
    }
  }
  sVar6 = FUN_00463a20();
  if ((byte)((float)(int)sVar6 < (float)param_1[0xe] |
            (byte)((ushort)((ushort)(NAN((float)(int)sVar6) || NAN((float)param_1[0xe])) << 10) >> 8
                  )) == 1) {
    param_1[0xe] = (float)(int)sVar6;
  }
  local_14 = (float)(int)sVar6;
  if ((byte)((float)param_1[0xe] < DAT_00575538 |
            (byte)((ushort)((ushort)(NAN((float)param_1[0xe]) || NAN(DAT_00575538)) << 10) >> 8)) ==
      1) {
    param_1[0xe] = 0;
  }
  cVar5 = FUN_00872040();
  if ((cVar5 != '\0') && (DAT_00596d3a != '\0')) {
    FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00450801;
      sVar6 = 0;
      iVar14 = 0;
      do {
        *(undefined2 *)(DAT_005912b0 + 0x90 + iVar14) = 2;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 1) * 0x1fc) = 2;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 2) * 0x1fc) = 2;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 3) * 0x1fc) = 2;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 4) * 0x1fc) = 2;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 5) * 0x1fc) = 2;
        sVar16 = sVar6 + 7;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 6) * 0x1fc) = 2;
        sVar6 = sVar6 + 8;
        iVar14 = iVar14 + 0xfe0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + sVar16 * 0x1fc) = 2;
      } while (sVar6 < 0x800);
      sVar6 = 0;
      iVar14 = 0;
      do {
        *(undefined1 *)(DAT_005914a0 + 9 + iVar14) = 1;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 1) * 0x208) = 1;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 2) * 0x208) = 1;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 3) * 0x208) = 1;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 4) * 0x208) = 1;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 5) * 0x208) = 1;
        sVar16 = sVar6 + 7;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 6) * 0x208) = 1;
        sVar6 = sVar6 + 8;
        iVar14 = iVar14 + 0x1040;
        *(undefined1 *)(DAT_005914a0 + 9 + sVar16 * 0x208) = 1;
      } while (sVar6 < 0x20);
    }
    else {
LAB_00450801:
      sVar6 = 0;
      iVar14 = 0;
      do {
        *(undefined2 *)(DAT_005912b0 + 0x90 + iVar14) = 0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 1) * 0x1fc) = 0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 2) * 0x1fc) = 0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 3) * 0x1fc) = 0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 4) * 0x1fc) = 0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 5) * 0x1fc) = 0;
        sVar16 = sVar6 + 7;
        *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar6 + 6) * 0x1fc) = 0;
        sVar6 = sVar6 + 8;
        iVar14 = iVar14 + 0xfe0;
        *(undefined2 *)(DAT_005912b0 + 0x90 + sVar16 * 0x1fc) = 0;
      } while (sVar6 < 0x800);
      sVar6 = 0;
      iVar14 = 0;
      do {
        *(undefined1 *)(DAT_005914a0 + 9 + iVar14) = 0;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 1) * 0x208) = 0;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 2) * 0x208) = 0;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 3) * 0x208) = 0;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 4) * 0x208) = 0;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 5) * 0x208) = 0;
        sVar16 = sVar6 + 7;
        *(undefined1 *)(DAT_005914a0 + 9 + (short)(sVar6 + 6) * 0x208) = 0;
        sVar6 = sVar6 + 8;
        iVar14 = iVar14 + 0x1040;
        *(undefined1 *)(DAT_005914a0 + 9 + sVar16 * 0x208) = 0;
      } while (sVar6 < 0x20);
    }
    FUN_00432470();
    cVar5 = FUN_00469d10();
    while (cVar5 != '\0') {
      FUN_0046e840();
      cVar5 = FUN_00469d10();
    }
  }
  cVar5 = FUN_00469ca0();
  if ((cVar5 != '\0') && (DAT_00596d3a != '\0')) {
    FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
    sVar6 = 0;
    iVar14 = 0;
    do {
      sVar16 = *(short *)(DAT_005912a4 + 0x7e8 +
                         (*(short *)((int)param_1 + 0x76) * 0x55e + (int)sVar6) * 2);
      if (0 < sVar16) {
        sVar8 = *(short *)(DAT_005912b4 + 8 + iVar14);
        if (((sVar8 < 0) || (0xff < sVar8)) || (*(short *)(DAT_005912b4 + 6 + iVar14) == 99)) {
          *(short *)((int)param_1 + iVar14 + 0xd0) = sVar16;
        }
        else {
          *(short *)(param_1 + sVar8 * 0x32 + 0x34) = sVar16;
        }
      }
      sVar6 = sVar6 + 1;
      iVar14 = iVar14 + 200;
    } while (sVar6 < 0x100);
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452733;
      sVar6 = FUN_00463a20();
      local_14 = (float)(int)sVar6;
      param_1[0xe] = (float)(int)local_14;
    }
    else {
LAB_00452733:
      param_1[0xe] = 0;
    }
    fVar19 = (float10)FUN_00463550();
    param_1[0x15] = (float)fVar19;
    fVar19 = (float10)FUN_004637a0();
    param_1[0x16] = (float)fVar19;
    param_1[0x17] = 0;
    param_1[0x2c] = 0;
    param_1[0xf] = 0xbf800000;
    _DAT_00599488 = 1;
    _DAT_0059943e = 1;
    _DAT_0059942c = 1;
    _DAT_005994d2 = 1;
    _DAT_00599426 = 1;
    FUN_00427df0();
    FUN_00463260();
    DAT_00596d24 = 1;
    DAT_00596d21 = 1;
    DAT_00596d23 = 1;
    FUN_0046d4b0();
  }
  if (DAT_00596d3a != '\0') {
    cVar5 = FUN_00469ca0();
    if (((cVar5 != '\0') && (*(short *)(param_1 + 0x1c) != -1)) &&
       (*(char *)(DAT_005912a0 + 0xb8 + *(short *)(param_1 + 0x1c) * 0xc948) != '\0')) {
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          FUN_00410700();
          goto LAB_00450ae7;
        }
      }
      FUN_00410670();
    }
  }
LAB_00450ae7:
  cStack_265 = '\0';
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab35 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab35 == '\0') {
      DAT_007cab35 = '\x01';
      if (0 < DAT_00597a12) {
        FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
      }
      if (0 < DAT_007354b2) {
        DAT_007354b2 = 0;
      }
      if (0 < DAT_007354b4) {
        cStack_265 = '\x01';
      }
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab49 = '\0';
  }
  else if (DAT_007cab49 == '\0') {
    DAT_007cab49 = '\x01';
    if (DAT_007354b4 < 1) {
      sVar6 = 1;
      iVar14 = 0xc948;
      bVar3 = false;
      do {
        if ((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
           (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) {
          bVar3 = true;
          break;
        }
        sVar6 = sVar6 + 1;
        iVar14 = iVar14 + 0xc948;
      } while (sVar6 < 0x40);
      if (bVar3) {
        FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
        DAT_007cab54 = -1;
        FUN_004b8ca0(acStack_114,0x7d2,0x33);
        sVar6 = FUN_0046ef00(acStack_114,&DAT_0073130c);
        if (sVar6 == 0) {
          FUN_0047e2d0(&DAT_0056c5e8,1,0,0xc,&DAT_00733b44,0,0);
        }
        FUN_0049e8d0();
        DAT_00597978 = FUN_004d5e10();
      }
      else {
        FUN_004b8ca0(acStack_114,0x7d2,0x33);
        FUN_0047e2d0(acStack_114,0xfa,0,0xc,&DAT_00733b44,0,0);
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
    }
    else {
      cStack_265 = '\x01';
    }
  }
  if (DAT_007354b4 < 1) {
    DAT_007cab56 = -1;
  }
  else {
    sVar6 = 0;
    sVar16 = 1;
    iVar14 = 0xc948;
    do {
      if ((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
         (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) {
        cVar5 = FUN_004687b0();
        if (cVar5 == '\0') {
          cVar5 = FUN_004688e0();
          if (cVar5 == '\0') {
            sVar6 = sVar6 + 1;
          }
        }
      }
      sVar16 = sVar16 + 1;
      iVar14 = iVar14 + 0xc948;
    } while (sVar16 < 0x40);
    if (sVar6 != DAT_007cab56) {
      if (sVar6 == 0) {
        DAT_00597978 = 0;
        DAT_007cab54 = -1;
      }
      DAT_007cab56 = sVar6;
      FUN_0049e430();
    }
    uVar9 = FUN_004d5e10();
    if ((DAT_00597978 + 0x1e0U < uVar9) && (DAT_007354b4 = DAT_007354b4 + -1, DAT_007354b4 == 0)) {
      cStack_265 = '\x01';
    }
    if (cStack_265 == '\0') {
      local_240 = 0;
      do {
        iVar14 = (int)(short)local_240;
        cVar5 = FUN_00469cf0();
        if (cVar5 == '\0') {
          (&DAT_007cab4a)[iVar14] = 0;
        }
        else if ((&DAT_007cab4a)[iVar14] == '\0') {
          (&DAT_007cab4a)[iVar14] = 1;
          if ((short)local_240 < 1) {
            bVar3 = true;
          }
          else {
            bVar3 = false;
            sVar6 = 1;
            iVar14 = 0xc948;
            do {
              if (((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
                  (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) &&
                 ((short)local_240 + -1 ==
                  (int)*(short *)(DAT_005912a4 + 0xe +
                                 *(short *)(DAT_005912a0 + 0x76 + iVar14) * 0xabc))) {
                bVar3 = true;
              }
              sVar6 = sVar6 + 1;
              iVar14 = iVar14 + 0xc948;
            } while (sVar6 < 0x40);
          }
          if (bVar3) {
            DAT_007cab54 = (short)local_240 + -1;
            FUN_0049e8d0();
            DAT_00597978 = FUN_004d5e10();
            FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
          }
          DAT_00597978 = FUN_004d5e10();
        }
        local_240 = local_240 + 1;
      } while ((short)local_240 < 5);
    }
    else {
      DAT_007354b4 = 0;
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
    }
  }
  sVar6 = 0;
  do {
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      (&DAT_007cab4f)[sVar6] = 0;
    }
    else if ((&DAT_007cab4f)[sVar6] == '\0') {
      (&DAT_007cab4f)[sVar6] = 1;
      if (sVar6 == 0) {
        uStack_124 = 2;
      }
      else if (sVar6 == 1) {
        uStack_124 = 1;
      }
      else if (sVar6 == 2) {
        uStack_124 = 4;
      }
      else if (sVar6 == 3) {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          cVar5 = FUN_00469ca0();
          if (cVar5 == '\0') {
            uStack_124 = 0;
            goto LAB_00450d5d;
          }
        }
        uStack_124 = 3;
      }
LAB_00450d5d:
      if ((DAT_007cab54 == -1) || (DAT_007354b4 < 1)) {
        DAT_007354c4 = (short)uStack_124;
        DAT_007354c6 = (short)uStack_124;
        DAT_007354c8 = (short)uStack_124;
        DAT_007354ca = (short)uStack_124;
      }
      else {
        (&DAT_007354c4)[DAT_007cab54] = (short)uStack_124;
      }
      if (DAT_007354b4 < 1) {
        FUN_0045c880(0xffffffff,(int)(short)uStack_124,0);
      }
      else {
        cVar5 = FUN_0045c880((int)DAT_007cab54,(int)(short)uStack_124,0);
        if (cVar5 != '\0') {
          FUN_0049e8d0();
          DAT_00597978 = FUN_004d5e10();
        }
      }
    }
    sVar6 = sVar6 + 1;
  } while (sVar6 < 4);
  sVar6 = 0;
  do {
    local_240._0_2_ = sVar6;
    local_240._2_2_ = sVar6 >> 0xf;
    if ((&DAT_007354c4)[sVar6] == 3) {
      sVar16 = 1;
      iVar14 = 0xc948;
      bVar3 = false;
      do {
        if (((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
            (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) &&
           ((sVar6 == *(short *)(DAT_005912a4 + 0xe +
                                *(short *)(DAT_005912a0 + 0x76 + iVar14) * 0xabc) &&
            ((*(short *)(DAT_005912a0 + 0x88 + iVar14) == 5 &&
             (*(char *)(DAT_005912a0 + 0xc4 + iVar14) != '\0')))))) {
          bVar3 = true;
          break;
        }
        sVar16 = sVar16 + 1;
        iVar14 = iVar14 + 0xc948;
      } while (sVar16 < 0x40);
      if ((!bVar3) && ((&DAT_007354c4)[sVar6] = 0, 0 < DAT_007354b4)) {
        FUN_0049e8d0();
      }
    }
    sVar6 = sVar6 + 1;
  } while (sVar6 < 4);
  asStack_288[0] = 0;
  asStack_288[1] = 0;
  asStack_288[2] = 0;
  asStack_288[3] = 0;
  sVar6 = 1;
  iVar14 = 0xc948;
  do {
    if ((((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
         (*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0)) &&
        (*(char *)(DAT_005912a0 + 0xc4 + iVar14) != '\0')) &&
       ((sVar16 = *(short *)(DAT_005912a4 + 0xe + *(short *)(DAT_005912a0 + 0x76 + iVar14) * 0xabc),
        -1 < sVar16 && (sVar16 < 4)))) {
      asStack_288[sVar16] = asStack_288[sVar16] + 1;
    }
    sVar6 = sVar6 + 1;
    iVar14 = iVar14 + 0xc948;
  } while (sVar6 < 0x40);
  sVar6 = 0;
  do {
    if (((asStack_288[sVar6] == 0) && ((&DAT_007354c4)[sVar6] != 0)) &&
       ((&DAT_007354c4)[sVar6] = 0, 0 < DAT_007354b4)) {
      FUN_0049e8d0();
    }
    sVar6 = sVar6 + 1;
  } while (sVar6 < 4);
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab48 = '\0';
  }
  else if (DAT_007cab48 == '\0') {
    DAT_007cab48 = '\x01';
    DAT_0073548d = DAT_0073548d == '\0';
    if ((bool)DAT_0073548d) {
      DAT_00597984 = 0;
      DAT_007354bc = 0;
      DAT_00597a12 = 0;
    }
    else {
      DAT_00597a12 = 1;
    }
  }
  if (DAT_00596d3a != '\0') {
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      sVar6 = FUN_004d6770();
      if (sVar6 == 0) {
        sVar6 = FUN_004d6770();
        if (sVar6 != 0) {
          FUN_004d67d0();
          FUN_00431420(1,0,0);
        }
      }
      else {
        FUN_004d67d0();
        FUN_00431420(1,0,0);
      }
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452b71;
      DAT_007cab43 = '\0';
    }
    else {
LAB_00452b71:
      if (DAT_007cab43 == '\0') {
        DAT_007cab43 = '\x01';
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          cVar5 = FUN_00469ca0();
          if (cVar5 != '\0') goto LAB_00452bd0;
          cVar5 = FUN_00469ca0();
          if (cVar5 == '\0') {
            cVar5 = FUN_00469ca0();
            if (cVar5 != '\0') goto LAB_00452d50;
            uVar7 = FUN_0041c710();
            *(undefined2 *)(param_1 + 0x1c) = uVar7;
          }
          else {
LAB_00452d50:
            uVar7 = FUN_004235c0((int)*(short *)(param_1 + 0x1d),1,0x201);
            *(undefined2 *)(param_1 + 0x1c) = uVar7;
          }
        }
        else {
LAB_00452bd0:
          cVar5 = FUN_00469ca0();
          if (cVar5 == '\0') {
            cVar5 = FUN_00469ca0();
            if (cVar5 != '\0') goto LAB_00452be8;
            cVar5 = FUN_00469ca0();
            if (cVar5 == '\0') {
              uVar21 = 1;
              iVar14 = (int)*(short *)(param_1 + 0x1d);
            }
            else {
              uVar21 = 0x15;
              iVar14 = (int)*(short *)(param_1 + 0x1d);
            }
          }
          else {
LAB_00452be8:
            uVar21 = 6;
            iVar14 = (int)*(short *)(param_1 + 0x1d);
          }
          FUN_004259b0(iVar14,uVar21,0x1ffffffff);
        }
        DAT_00596d26 = 1;
        FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452c60;
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452c60;
    }
    else {
LAB_00452c60:
      if (*(short *)(param_1 + 0x1c) != -1) {
        *(undefined1 *)(DAT_005912a0 + 0xb8 + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
        DAT_00596d26 = 1;
        FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452cbd;
    }
    else {
LAB_00452cbd:
      if (*(short *)(param_1 + 0x1c) == -1) {
        while( true ) {
          cVar5 = FUN_004687b0();
          if (cVar5 != '\0') break;
          cVar5 = FUN_004688e0();
          if (cVar5 != '\0') break;
          param_1[0x16] = (float)param_1[0x16] - _DAT_0057555c;
        }
        param_1[0x16] = 0x3f800000;
        _DAT_0073549c = 300.0;
        DAT_00596d21 = 1;
      }
      else {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          cVar5 = FUN_00469ca0();
          if (cVar5 != '\0') goto LAB_004532b0;
          iVar14 = *(short *)(param_1 + 0x1c) * 0xc948;
          if (*(short *)(iVar14 + 0x9a + DAT_005912a0) == 0) {
            if ((*(short *)(iVar14 + 0x88 + DAT_005912a0) == 6) &&
               (*(short *)(DAT_005912a4 + 0x12 + *(short *)(iVar14 + 0x76 + DAT_005912a0) * 0xabc) <
                3)) {
              FUN_00469810();
              DAT_00596d22 = 1;
            }
            iVar14 = *(short *)(param_1 + 0x1c) * 0xc948;
            if (*(short *)(iVar14 + 0x88 + DAT_005912a0) == 5) {
              *(undefined2 *)(iVar14 + 0xc8de + DAT_005912a0) = 0;
            }
            else if (*(short *)(iVar14 + 0xc8d2 + DAT_005912a0) == -1) {
              *(undefined2 *)(iVar14 + 0xc8de + DAT_005912a0) = 1;
            }
            else {
              *(undefined2 *)(iVar14 + 0xc8de + DAT_005912a0) = 0xffff;
            }
            *(undefined2 *)(DAT_005912a0 + 0x9a + *(short *)(param_1 + 0x1c) * 0xc948) = 0xffff;
            *(undefined4 *)(DAT_005912a0 + 0x4c + *(short *)(param_1 + 0x1c) * 0xc948) = 0x43fa0000;
          }
          FUN_004192d0(*(short *)(param_1 + 0x1c) * 0xc948 + DAT_005912a0,0,0,32000,32000,0xffffffff
                       ,0,0,1,0,1,0);
        }
        else {
LAB_004532b0:
          cVar5 = FUN_004687b0();
          if (cVar5 != '\0') {
            *(float *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0x58 + DAT_005912a0) =
                 (float)*(int *)(DAT_005912a4 + 0x60 +
                                *(short *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0x76 + DAT_005912a0
                                          ) * 0xabc);
            *(undefined4 *)(DAT_005912a0 + 0x54 + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          }
          *(undefined2 *)(DAT_005912a0 + 0xc8c8 + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          *(undefined2 *)(DAT_005912a0 + 0xc8ca + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          *(undefined2 *)(DAT_005912a0 + 0x70 + *(short *)(param_1 + 0x1c) * 0xc948) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x6c + *(short *)(param_1 + 0x1c) * 0xc948) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x98 + *(short *)(param_1 + 0x1c) * 0xc948) = 0xffff;
          *(undefined2 *)(DAT_005912a0 + 0x9a + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          *(undefined2 *)(DAT_005912a0 + 0x88 + *(short *)(param_1 + 0x1c) * 0xc948) = 6;
          *(undefined1 *)(DAT_005912a0 + 0xbe + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          *(undefined1 *)(DAT_005912a0 + 0xbf + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          *(undefined2 *)(DAT_005912a0 + 0xc924 + *(short *)(param_1 + 0x1c) * 0xc948) = 0xffff;
          cVar5 = FUN_00469ca0();
          if (cVar5 == '\0') {
            cVar5 = FUN_00469ca0();
            if (cVar5 != '\0') goto LAB_004533d9;
            *(undefined1 *)(DAT_005912a0 + 0xbb + *(short *)(param_1 + 0x1c) * 0xc948) = 0;
          }
          else {
LAB_004533d9:
            *(undefined1 *)(DAT_005912a0 + 0xbb + *(short *)(param_1 + 0x1c) * 0xc948) = 1;
          }
          fVar19 = (float10)FUN_004637a0();
          *(float *)(DAT_005912a0 + 0x58 + *(short *)(param_1 + 0x1c) * 0xc948) = (float)fVar19;
          FUN_00402810();
          FUN_00415cb0();
        }
        DAT_00596d26 = 1;
      }
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452dc3;
    }
    else {
LAB_00452dc3:
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          if ((*(short *)(param_1 + 0x1c) == -1) ||
             (*(float *)(DAT_005912a0 + 0x58 + *(short *)(param_1 + 0x1c) * 0xc948) <= DAT_00575538)
             ) goto LAB_00452de1;
          cVar5 = FUN_00469ca0();
          if (cVar5 == '\0') {
            cVar5 = FUN_00469ca0();
            if (cVar5 != '\0') goto LAB_00453620;
          }
          else {
LAB_00453620:
            cVar5 = FUN_0046f100();
            if (cVar5 == '\0') {
              FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),
                           (int)*(short *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0x98 + DAT_005912a0
                                          ),3,
                           (int)*(short *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0xc8d2 +
                                          DAT_005912a0));
              FUN_0046f1e0();
            }
          }
          if ((*(short *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0x88 + DAT_005912a0) == 6) &&
             (*(short *)(DAT_005912a4 + 0x12 +
                        *(short *)(*(short *)(param_1 + 0x1c) * 0xc948 + 0x76 + DAT_005912a0) *
                        0xabc) < 3)) {
            FUN_00469810();
            DAT_00596d22 = 1;
            FUN_004612c0();
          }
          *(undefined4 *)(DAT_005912a0 + 0x58 + *(short *)(param_1 + 0x1c) * 0xc948) = 0xbf800000;
          DAT_00596d26 = 1;
          FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
          goto LAB_00452de1;
        }
      }
      param_1[0x16] = 0x3f800000;
      DAT_00596d21 = 1;
    }
LAB_00452de1:
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00452e09;
    }
    else {
LAB_00452e09:
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        do {
          *(short *)((int)param_1 + 0x76) = *(short *)((int)param_1 + 0x76) + -1;
          if (*(short *)((int)param_1 + 0x76) < 0) {
            *(undefined2 *)((int)param_1 + 0x76) = 0x2fe;
          }
        } while (*(short *)(DAT_005912a4 + 0x9ee + *(short *)((int)param_1 + 0x76) * 0xabc) < 0);
      }
      else {
        do {
          *(short *)((int)param_1 + 0x76) = *(short *)((int)param_1 + 0x76) + 1;
          if (0x2fe < *(short *)((int)param_1 + 0x76)) {
            *(undefined2 *)((int)param_1 + 0x76) = 0;
          }
        } while (*(short *)(DAT_005912a4 + 0x9ee + *(short *)((int)param_1 + 0x76) * 0xabc) < 0);
      }
      do {
        do {
          cVar5 = FUN_00469d10();
        } while (cVar5 != '\0');
        cVar5 = FUN_00469d10();
      } while (cVar5 != '\0');
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      fVar19 = (float10)FUN_00463550();
      param_1[0x15] = (float)fVar19;
      fVar19 = (float10)FUN_004637a0();
      param_1[0x16] = (float)fVar19;
      local_14 = (float)(int)*(short *)(DAT_005912a4 + 2 + *(short *)((int)param_1 + 0x76) * 0xabc);
      param_1[0xe] = (float)(int)local_14;
      *(short *)(param_1 + 0x323f) =
           *(short *)(DAT_005912a4 + 0xa00 + *(short *)((int)param_1 + 0x76) * 0xabc) + -1;
      *(undefined2 *)((int)param_1 + 0xc8fa) = 0;
      param_1[0x3239] = 0;
      DAT_00596d22 = 1;
      DAT_00596d23 = 1;
      DAT_00596d21 = 1;
      DAT_00596d24 = 1;
      sVar6 = 0;
      do {
        sVar16 = sVar6 + 8;
        (&DAT_005993b4)[sVar6] = 0;
        (&DAT_005993b6)[sVar6] = 0;
        (&DAT_005993b8)[sVar6] = 0;
        (&DAT_005993ba)[sVar6] = 0;
        (&DAT_005993bc)[sVar6] = 0;
        (&DAT_005993be)[sVar6] = 0;
        (&DAT_005993c0)[sVar6] = 0;
        (&DAT_005993c2)[sVar6] = 0;
        sVar6 = sVar16;
      } while (sVar16 < 0x200);
      sVar6 = 0;
      iVar14 = 0;
      do {
        *(undefined2 *)((int)param_1 + iVar14 + 200) = 0;
        *(undefined2 *)((int)param_1 + iVar14 + 0xd0) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 1) * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 1) * 0x32 + 0x34) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 2) * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 2) * 0x32 + 0x34) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 3) * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 3) * 0x32 + 0x34) = 0;
        iVar14 = iVar14 + 0x640;
        *(undefined2 *)(param_1 + (short)(sVar6 + 4) * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 4) * 0x32 + 0x34) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 5) * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + (short)(sVar6 + 5) * 0x32 + 0x34) = 0;
        sVar16 = sVar6 + 6;
        sVar8 = sVar6 + 7;
        sVar6 = sVar6 + 8;
        *(undefined2 *)(param_1 + sVar16 * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + sVar16 * 0x32 + 0x34) = 0;
        *(undefined2 *)(param_1 + sVar8 * 0x32 + 0x32) = 0;
        *(undefined2 *)(param_1 + sVar8 * 0x32 + 0x34) = 0;
      } while (sVar6 < 0x100);
      sVar6 = 0;
      iVar14 = 0;
      do {
        sVar16 = *(short *)(DAT_005912a4 + 0x5e8 +
                           (*(short *)((int)param_1 + 0x76) * 0x55e + (int)sVar6) * 2);
        if (0 < sVar16) {
          *(short *)((int)param_1 + iVar14 + 200) = sVar16;
        }
        sVar16 = *(short *)(DAT_005912a4 + 0x7e8 +
                           (*(short *)((int)param_1 + 0x76) * 0x55e + (int)sVar6) * 2);
        if (0 < sVar16) {
          sVar8 = *(short *)(DAT_005912b4 + 8 + iVar14);
          if (((sVar8 < 0) || (0xff < sVar8)) || (*(short *)(DAT_005912b4 + 6 + iVar14) == 99)) {
            *(short *)((int)param_1 + iVar14 + 0xd0) = sVar16;
          }
          else {
            *(short *)(param_1 + sVar8 * 0x32 + 0x34) = sVar16;
          }
        }
        sVar6 = sVar6 + 1;
        iVar14 = iVar14 + 200;
      } while (sVar6 < 0x100);
      sVar6 = 0;
      do {
        iVar14 = (int)sVar6 + *(short *)((int)param_1 + 0x76) * 0x55e;
        sVar16 = *(short *)(DAT_005912a4 + 0x24 + iVar14 * 2);
        if (0 < sVar16) {
          (&DAT_005993b4)[*(short *)(DAT_005912a4 + 0x14 + iVar14 * 2)] =
               (&DAT_005993b4)[*(short *)(DAT_005912a4 + 0x14 + iVar14 * 2)] + sVar16;
        }
        sVar6 = sVar6 + 1;
      } while (sVar6 < 8);
      FUN_00462ec0();
      FUN_004cda50();
      *(undefined2 *)((int)param_1 + 0x72) = 0xffff;
      FUN_0046d4b0();
      fVar19 = (float10)FUN_004637a0();
      param_1[0x16] = (float)fVar19;
      fVar19 = (float10)FUN_00463550();
      param_1[0x15] = (float)fVar19;
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00453168;
    }
    else {
LAB_00453168:
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          cVar5 = FUN_00469ca0();
          if (cVar5 != '\0') goto LAB_004531aa;
          param_1[0x28] = param_1[0x28] + 50000;
        }
        else {
LAB_004531aa:
          if ((int)param_1[0x28] < 10000) {
            param_1[0x28] = 0;
          }
          else {
            param_1[0x28] = param_1[0x28] + -10000;
          }
        }
        DAT_00596d22 = 1;
      }
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
      DAT_00596d3a = '\0';
    }
  }
  if ((int)param_1[0x28] < 0) {
    param_1[0x28] = 0x5fffffff;
    DAT_00596d22 = 1;
  }
  if (0x5fffffff < (int)param_1[0x28]) {
    param_1[0x28] = 0x5fffffff;
    DAT_00596d22 = 1;
  }
  if (*(char *)((int)param_1 + 0xc2) != '\0') {
    FUN_00413990(param_1,0);
  }
  if (_DAT_0057555c < (float)param_1[0xf]) {
    sVar6 = FUN_004d6770();
    if (sVar6 == 0) {
      FUN_0046aad0(DAT_00591a7c,0xf,(int)DAT_007353f2,(int)DAT_007353f2);
    }
  }
  if ((local_251 != '\0') || (cStack_27b != '\0')) {
    bVar3 = false;
    if (cStack_27b != '\0') {
      local_14 = (float)(int)*(short *)(DAT_005912a4 + 0x10 +
                                       *(short *)((int)param_1 + 0x76) * 0xabc);
      if (((float)param_1[0xf] <= (float)(int)local_14 * (float)_DAT_00575598) ||
         ((float)param_1[0xf] <= _DAT_005755a8)) {
        cVar5 = FUN_00464700();
        if (cVar5 != '\0') {
          bVar3 = true;
        }
      }
    }
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_004510b9;
LAB_004510cb:
      if (!bVar3) goto LAB_00451630;
    }
    else {
LAB_004510b9:
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') goto LAB_004510cb;
    }
    DAT_007354a5 = 1;
    cVar5 = FUN_004644a0();
    if (cVar5 != '\0') {
      uStack_124 = FUN_004254b0((int)*(short *)(param_1 + 0x1d),0);
      if ((short)uStack_124 != -1) {
        iVar18 = (short)uStack_124 * 0xc948;
        *(undefined2 *)(iVar18 + 0x88 + DAT_005912a0) = 0xffff;
        iVar14 = DAT_005912a0 + iVar18;
        *(undefined4 *)(iVar14 + 0x18) = param_1[6];
        *(undefined4 *)(iVar14 + 0x1c) = param_1[7];
        iVar14 = DAT_005912a0 + iVar18;
        *(undefined4 *)(iVar14 + 0x20) = param_1[8];
        *(undefined4 *)(iVar14 + 0x24) = param_1[9];
        *(undefined4 *)(iVar18 + 0x44 + DAT_005912a0) = param_1[0x11];
        *(undefined2 *)(iVar18 + 0x76 + DAT_005912a0) = *(undefined2 *)((int)param_1 + 0x76);
        *(undefined4 *)(iVar18 + 0x3c + DAT_005912a0) = param_1[0xf];
        *(undefined4 *)(iVar18 + 0x5c + DAT_005912a0) = 0;
        *(undefined4 *)(iVar18 + 0xb0 + DAT_005912a0) = 0;
        *(undefined4 *)(iVar18 + 0x60 + DAT_005912a0) = 0;
        *(undefined2 *)(iVar18 + 0xc8d6 + DAT_005912a0) = 0;
        *(undefined2 *)(iVar18 + 0xc8f4 + DAT_005912a0) = 0;
        *(undefined2 *)(iVar18 + 0xc8f6 + DAT_005912a0) = 0;
        *(undefined2 *)(iVar18 + 0xc8f8 + DAT_005912a0) = 0;
        *(undefined4 *)(iVar18 + 0xc8e0 + DAT_005912a0) = 0;
        *(undefined4 *)(iVar18 + 0x54 + DAT_005912a0) = param_1[0x15];
        *(undefined4 *)(iVar18 + 0x58 + DAT_005912a0) = param_1[0x16];
        *(undefined1 *)(iVar18 + 0xb9 + DAT_005912a0) = 1;
        FUN_00475f70(*(undefined4 *)(DAT_005912a0 + iVar18),
                     (&DAT_00591afc)[*(short *)(iVar18 + 0x76 + DAT_005912a0)]);
        FUN_00475830(*(undefined4 *)(DAT_005912a0 + iVar18),0);
        param_1[0xf] = 0xbf800000;
        *(undefined2 *)(param_1 + 0x1c) = 0xffff;
        *(undefined2 *)(param_1 + 0x1b) = 0xffff;
        *(undefined2 *)((int)param_1 + 0x72) = 0xffff;
        DAT_00596d23 = 1;
        DAT_00596d22 = 1;
        DAT_00596d26 = 1;
        DAT_00596d20 = 1;
        DAT_00596d24 = 1;
        iVar14 = *(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4;
        FUN_00470220("retiring",iVar14 + 0x6c,1,(int)(short)(*(short *)(DAT_005912a0 + 0x76) + 0x80)
                     ,iVar14 + 0x4e8);
        FUN_00448020();
        cVar5 = FUN_00464520();
        if (cVar5 == '\0') {
          *(undefined2 *)((int)param_1 + 0x76) = 0x2ff;
          param_1[0x15] =
               (float)*(int *)(DAT_005912a4 + 0x5c + *(short *)((int)param_1 + 0x76) * 0xabc);
          sVar6 = 1;
          iVar14 = 0xc948;
          param_1[0x16] =
               (float)*(int *)(DAT_005912a4 + 0x60 + *(short *)((int)param_1 + 0x76) * 0xabc);
          *(undefined2 *)(param_1 + 0x3242) = 0x15e;
          do {
            if ((*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') &&
               (*(short *)(DAT_005912a0 + 0x70 + iVar14) == 0)) {
              *(undefined2 *)(DAT_005912a0 + 0x70 + iVar14) = 0xffff;
            }
            sVar6 = sVar6 + 1;
            iVar14 = iVar14 + 0xc948;
          } while (sVar6 < 0x40);
        }
        else {
          uVar7 = FUN_00464590();
          *(undefined2 *)((int)param_1 + 0x76) = uVar7;
          sVar6 = FUN_004683b0();
          local_14 = (float)((sVar6 + 0x32) *
                            *(int *)(DAT_005912a4 + 0x5c + *(short *)((int)param_1 + 0x76) * 0xabc))
                     * (float)_DAT_00575560;
          param_1[0x15] = local_14;
          sVar6 = FUN_004683b0();
          local_14 = (float)((sVar6 + 0x32) *
                            *(int *)(DAT_005912a4 + 0x60 + *(short *)((int)param_1 + 0x76) * 0xabc))
                     * (float)_DAT_00575560;
          param_1[0x16] = local_14;
          sVar6 = FUN_004683b0();
          local_14 = (float)((sVar6 + 0x32) *
                            (int)*(short *)(DAT_005912a4 + 2 +
                                           *(short *)((int)param_1 + 0x76) * 0xabc)) *
                     (float)_DAT_00575560;
          param_1[0xe] = local_14;
          *(undefined2 *)(param_1 + 0x3242) = 0xffff;
          acStack_114[0] = '\0';
          FUN_004cd1a0(acStack_114,0x7d2,0x34);
          FUN_004d6070(acStack_114,&DAT_0056c5e0);
          FUN_0046eeb0(auStack_228,&DAT_005a9bcc + *(short *)((int)param_1 + 0x76) * 0x100);
          FUN_0046d250();
          FUN_004d6070(acStack_114,auStack_228);
          FUN_004d6070(acStack_114,&DAT_0056c624);
          FUN_0046d380();
          FUN_0047e2d0(acStack_114,0x200,0,0xc,&DAT_00733b44,0,0);
        }
        sVar6 = 1;
        iVar14 = 0xc948;
        do {
          if (*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') {
            cVar5 = FUN_0040f6d0();
            if (cVar5 == '\0') {
              if ((*(short *)(DAT_005912a0 + 0x9a + iVar14) == 0) &&
                 (*(short *)((int)param_1 + 0x76) == 0x2ff)) {
                *(undefined2 *)(DAT_005912a0 + 0x9a + iVar14) = 0xffff;
              }
            }
            else {
              if (*(short *)(DAT_005912a0 + 0x70 + iVar14) == 0) {
                *(short *)(DAT_005912a0 + 0x70 + iVar14) = (short)uStack_124;
              }
              if (*(short *)(DAT_005912a0 + 0x6c + iVar14) == 0) {
                *(short *)(DAT_005912a0 + 0x6c + iVar14) = (short)uStack_124;
              }
            }
          }
          sVar6 = sVar6 + 1;
          iVar14 = iVar14 + 0xc948;
        } while (sVar6 < 0x40);
        FUN_00475f70(*param_1,(&DAT_00591afc)[*(short *)((int)param_1 + 0x76)]);
        FUN_00475830(*param_1,0);
        param_1[8] = param_1[9];
        fVar19 = (float10)FUN_004642e0(param_1,param_1 + 8);
        local_120 = (float)param_1[0x11];
        local_14 = (float)(int)ROUND(local_120);
        local_11c = local_120 - (float)(int)local_14;
        if ((int)local_120 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar12),(float)fVar19);
        sVar6 = 0;
        iVar14 = 0;
        do {
          if (*(char *)(DAT_005912c8 + 0x378 + iVar14) == '\0') {
            (&DAT_005993b4)[sVar6] = 0;
          }
          sVar6 = sVar6 + 1;
          iVar14 = iVar14 + 0x37c;
        } while (sVar6 < 0x200);
        sVar6 = 0;
        iVar14 = 0;
        do {
          *(undefined2 *)((int)param_1 + iVar14 + 200) = 0;
          *(undefined2 *)((int)param_1 + iVar14 + 0xd0) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 1) * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 1) * 0x32 + 0x34) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 2) * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 2) * 0x32 + 0x34) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 3) * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 3) * 0x32 + 0x34) = 0;
          iVar14 = iVar14 + 0x640;
          *(undefined2 *)(param_1 + (short)(sVar6 + 4) * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 4) * 0x32 + 0x34) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 5) * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + (short)(sVar6 + 5) * 0x32 + 0x34) = 0;
          sVar16 = sVar6 + 6;
          sVar8 = sVar6 + 7;
          sVar6 = sVar6 + 8;
          *(undefined2 *)(param_1 + sVar16 * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + sVar16 * 0x32 + 0x34) = 0;
          *(undefined2 *)(param_1 + sVar8 * 0x32 + 0x32) = 0;
          *(undefined2 *)(param_1 + sVar8 * 0x32 + 0x34) = 0;
        } while (sVar6 < 0x100);
        sVar6 = 0;
        iVar14 = 0;
        do {
          *(undefined2 *)((int)param_1 + iVar14 + 200) =
               *(undefined2 *)
                (DAT_005912a4 + 0x5e8 + (*(short *)((int)param_1 + 0x76) * 0x55e + (int)sVar6) * 2);
          sVar16 = *(short *)(DAT_005912a4 + 0x7e8 +
                             (*(short *)((int)param_1 + 0x76) * 0x55e + (int)sVar6) * 2);
          if (0 < sVar16) {
            sVar8 = *(short *)(DAT_005912b4 + 8 + iVar14);
            if (((sVar8 < 0) || (0xff < sVar8)) || (*(short *)(DAT_005912b4 + 6 + iVar14) == 99)) {
              *(short *)((int)param_1 + iVar14 + 0xd0) = sVar16;
            }
            else {
              *(short *)(param_1 + sVar8 * 0x32 + 0x34) = sVar16;
            }
          }
          *(undefined4 *)((int)param_1 + iVar14 + 0xf8) = 0;
          sVar6 = sVar6 + 1;
          *(undefined2 *)((int)param_1 + iVar14 + 0x17c) = 0;
          iVar14 = iVar14 + 200;
        } while (sVar6 < 0x100);
        FUN_00462ec0();
        sVar6 = 0;
        do {
          iVar14 = (int)sVar6 + *(short *)((int)param_1 + 0x76) * 0x55e;
          sVar16 = *(short *)(DAT_005912a4 + 0x24 + iVar14 * 2);
          if (0 < sVar16) {
            (&DAT_005993b4)[*(short *)(DAT_005912a4 + 0x14 + iVar14 * 2)] =
                 (&DAT_005993b4)[*(short *)(DAT_005912a4 + 0x14 + iVar14 * 2)] + sVar16;
          }
          sVar6 = sVar6 + 1;
        } while (sVar6 < 8);
        FUN_0046aad0(DAT_00591a80,0x32,(int)DAT_007353f2,(int)DAT_007353f2);
        sVar6 = FUN_004d6770();
        if (sVar6 != 0) {
          FUN_004d67d0();
        }
        sVar6 = FUN_004d6770();
        if (sVar6 != 0) {
          FUN_004d67d0();
        }
        param_1[0x14] = 0;
        param_1[0xf] = 0xbf800000;
      }
    }
  }
LAB_00451630:
  if (DAT_007cab1b == '\0') {
    fVar19 = (float10)FUN_004642e0();
    local_128 = (float)fVar19;
    fVar19 = (float10)FUN_004640a0();
    local_14 = (float)(fVar19 * (float10)_DAT_00575680);
    if (local_128 < DAT_005997bc) {
      DAT_005997bc = DAT_005997bc - local_14;
    }
    if (local_128 < _DAT_005997c0) {
      _DAT_005997c0 = _DAT_005997c0 - local_14;
    }
    if ((byte)(DAT_005997bc < local_128 |
              (byte)((ushort)((ushort)(NAN(DAT_005997bc) || NAN(local_128)) << 10) >> 8)) == 1) {
      DAT_005997bc = local_128;
    }
    if ((byte)(_DAT_005997c0 < local_128 |
              (byte)((ushort)((ushort)(NAN(_DAT_005997c0) || NAN(local_128)) << 10) >> 8)) == 1) {
      _DAT_005997c0 = local_128;
    }
    if (0x18 < *(short *)(param_1 + 0x3235)) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + -1;
    }
  }
  else {
    if (DAT_0073548c == '\0') {
      fVar19 = (float10)FUN_004642e0();
      DAT_005997bc = (float)(fVar19 * (float10)_DAT_00575610);
      local_14 = DAT_005997bc;
      fVar19 = (float10)FUN_004642e0();
      _DAT_005997c0 = (float)(fVar19 * (float10)_DAT_00575610);
      local_14 = _DAT_005997c0;
    }
    cVar5 = FUN_0046df70();
    if (cVar5 == '\0') {
      local_22c = 0.0;
      fStack_244 = 0.0;
      fStack_248 = 0.0;
      local_230 = 0.0;
      fVar19 = (float10)FUN_004640a0(param_1,&local_230);
      local_120 = (float)param_1[0x11];
      local_14 = (float)(int)ROUND(local_120);
      local_11c = local_120 - (float)(int)local_14;
      if ((int)local_120 < 0) {
        uVar12 = (ushort)(0 < (int)local_11c);
      }
      else {
        uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
      }
      FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar12),(float)(fVar19 * (float10)_DAT_00575648)
                  );
      fVar19 = (float10)FUN_004642e0(param_1,&fStack_248);
      local_120 = (float)param_1[0x11];
      local_14 = (float)(int)ROUND(local_120);
      local_11c = local_120 - (float)(int)local_14;
      if ((int)local_120 < 0) {
        uVar12 = (ushort)(0 < (int)local_11c);
      }
      else {
        uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
      }
      FUN_0043b4a0((int)(short)(SUB42(local_14,0) + uVar12),(float)(fVar19 * (float10)_DAT_00575610)
                  );
      if (((DAT_00575538 < local_22c) &&
          ((byte)((float)param_1[9] < fStack_244 |
                 (byte)((ushort)((ushort)(NAN((float)param_1[9]) || NAN(fStack_244)) << 10) >> 8))
           == 1)) || ((local_22c <= DAT_00575538 && (fStack_244 < (float)param_1[9])))) {
        param_1[9] = (float)param_1[9] + local_22c;
      }
      else {
        local_14 = (float)param_1[9] * (float)_DAT_00575678;
        param_1[9] = local_14;
      }
      if (((DAT_00575538 < local_230) &&
          ((byte)((float)param_1[8] < fStack_248 |
                 (byte)((ushort)((ushort)(NAN((float)param_1[8]) || NAN(fStack_248)) << 10) >> 8))
           == 1)) || ((local_230 <= DAT_00575538 && (fStack_248 < (float)param_1[8])))) {
        param_1[8] = (float)param_1[8] + local_230;
      }
      else {
        local_14 = (float)param_1[8] * (float)_DAT_00575678;
        param_1[8] = local_14;
      }
    }
    else {
      fVar19 = (float10)FUN_004640a0();
      local_14 = (float)(fVar19 * (float10)_DAT_00575648 + (float10)(float)param_1[0x12]);
      param_1[0x12] = local_14;
      fVar19 = (float10)FUN_004642e0();
      if (fVar19 * (float10)_DAT_00575610 < (float10)(float)param_1[0x12]) {
        fVar19 = (float10)FUN_004642e0();
        local_14 = (float)(fVar19 * (float10)_DAT_00575610);
        param_1[0x12] = local_14;
      }
    }
    fVar19 = (float10)FUN_0046e060();
    local_14 = (float)((float10)(float)param_1[0xe] -
                      fVar19 * (float10)(double)CONCAT44(_DAT_0073544c,_DAT_00735448));
    param_1[0xe] = local_14;
    if ((byte)((float)param_1[0xe] < (float)_DAT_00575540 |
              (byte)((ushort)((ushort)(NAN((float)param_1[0xe]) || NAN((float)_DAT_00575540)) << 10)
                    >> 8)) == 1) {
      param_1[0xe] = 0;
    }
    uVar9 = (int)DAT_00597992 >> 0x1f & 3;
    if (((int)DAT_00597992 + uVar9 & 3) == uVar9) {
      DAT_00596d24 = 1;
    }
    if (*(short *)(param_1 + 0x3235) < 0x20) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 1;
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + 1;
      }
    }
    if (0x20 < *(short *)(param_1 + 0x3235)) {
      *(short *)(param_1 + 0x3235) = *(short *)(param_1 + 0x3235) + -1;
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') goto LAB_00451907;
  }
  else {
LAB_00451907:
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') {
      DAT_007354a5 = 1;
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        FUN_00469ca0();
      }
      FUN_0041f330();
      DAT_00596d22 = 1;
      FUN_0046d4b0();
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') goto LAB_00451970;
  }
  else {
LAB_00451970:
    cVar5 = FUN_00469ca0();
    if (((cVar5 != '\0') &&
        ((byte)(_DAT_00735498 < DAT_00575538 |
               (byte)((ushort)((ushort)(NAN(_DAT_00735498) || NAN(DAT_00575538)) << 10) >> 8)) == 1)
        ) && (cStack_27b == '\0')) {
      DAT_007354a5 = 1;
      FUN_0046aad0(DAT_0059156c,0xf,(int)DAT_007353f2,(int)DAT_007353f2);
      acStack_114[0] = '\0';
      FUN_004cd1a0(acStack_114,0x7d2,0x181);
      FUN_004d6070(acStack_114,&DAT_0056c5e0);
      FUN_004cd1a0(acStack_114,0x7d2,0x182);
      FUN_0046d380();
      FUN_0047e2d0(acStack_114,0x28,0,0xc,&DAT_00733b44,0,0);
      _DAT_00735498 = 150.0;
    }
  }
  if (DAT_00575538 < _DAT_00735498) {
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00453e4e;
    }
    else {
LAB_00453e4e:
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        cStack_27a = '\x01';
        if ((float)_DAT_00575580 <= _DAT_00735498) {
          _DAT_00735498 = _DAT_00735498 - (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
        }
        local_14 = (float)(int)ROUND(_DAT_00735498);
        local_120 = _DAT_00735498;
        local_11c = _DAT_00735498 - (float)(int)local_14;
        if ((int)_DAT_00735498 < 0) {
          uVar12 = (ushort)(0 < (int)local_11c);
        }
        else {
          uVar12 = -(ushort)(0x80000000 < (uint)local_11c);
        }
        iVar14 = (int)(short)(SUB42(local_14,0) + uVar12);
        if ((iVar14 == (iVar14 / 0x1e) * 0x1e) && (_DAT_00735498 <= _DAT_00575688)) {
          FUN_004d6010(acStack_114,&DAT_0056c5dc);
          FUN_004cd1a0(acStack_114,0x7d2,0x181);
          FUN_004d6070(acStack_114,&DAT_0056c5e0);
          FUN_004cd1a0(acStack_114,0x7d2,0x18b);
          FUN_004d6070(acStack_114,&DAT_0056c5e0);
          local_120 = _DAT_00735498 / _DAT_005755a8;
          local_14 = (float)(int)ROUND(local_120);
          local_11c = local_120 - (float)(int)local_14;
          if ((int)local_120 < 0) {
            uVar9 = (uint)(0 < (int)local_11c);
          }
          else {
            uVar9 = -(uint)(0x80000000 < (uint)local_11c);
          }
          FUN_004bbce0((int)local_14 + uVar9,auStack_228);
          FUN_0046d250();
          FUN_004d6070(acStack_114,auStack_228);
          FUN_004d6070(acStack_114,&DAT_0056c5e0);
          FUN_004cd1a0(acStack_114,0x7d2,0x185);
          FUN_004d6070(acStack_114,&DAT_0056c624);
          FUN_0046d380();
          FUN_0046aad0(DAT_00591568,0xf,(int)DAT_007353f2,(int)DAT_007353f2);
          FUN_0047e2d0(acStack_114,0x46,0,0xc,&DAT_00733b44,0,0);
        }
        goto LAB_00451a77;
      }
    }
    FUN_0046aad0(DAT_00591564,0xf,(int)DAT_007353f2,(int)DAT_007353f2);
    FUN_004d6010(acStack_114,&DAT_0056c5dc);
    FUN_004cd1a0(acStack_114,0x7d2,0x181);
    FUN_004d6070(acStack_114,&DAT_0056c5e0);
    FUN_004cd1a0(acStack_114,0x7d2,0x183);
    FUN_0046d380();
    FUN_0047e2d0(acStack_114,0x28,0,0xc,&DAT_00733b44,0,0);
    cStack_27a = '\x01';
    _DAT_00735498 = -1.0;
  }
  else {
    cStack_27a = '\0';
  }
LAB_00451a77:
  if ((_DAT_00735498 <= _DAT_0057555c) && (cStack_27a != '\0')) {
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') goto LAB_00451ac1;
    }
    else {
LAB_00451ac1:
      cVar5 = FUN_00469ca0();
      if (cVar5 != '\0') {
        DAT_007354a5 = 1;
        FUN_0046aad0(DAT_00591564,0xf,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(acStack_114,0x7d2,0x186);
        FUN_0047e2d0(acStack_114,0x28,0,0xc,&DAT_00733b44,0,0);
        param_1[0x15] = 0;
        param_1[0x16] = 0xbf800000;
        *(undefined2 *)(param_1 + 0x1c) = 0xffff;
        DAT_00596d23 = 1;
        sVar6 = 1;
        iVar14 = 0xc948;
        do {
          if (*(char *)(DAT_005912a0 + 0xb8 + iVar14) != '\0') {
            cVar5 = FUN_00415b00(DAT_005912a0 + iVar14,param_1);
            if (cVar5 != '\0') {
              *(undefined4 *)(DAT_005912a0 + 0x58 + iVar14) = 0xbf800000;
            }
          }
          sVar6 = sVar6 + 1;
          iVar14 = iVar14 + 0xc948;
        } while (sVar6 < 0x40);
      }
    }
    _DAT_00735498 = -1.0;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab3f = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab3f == '\0') {
      DAT_007cab3f = '\x01';
      if ((((DAT_00575538 < (float)param_1[0x14]) || (0 < *(short *)(param_1 + 0x3242))) ||
          (DAT_00597992 < 0)) || (cStack_27b != '\0')) {
        FUN_0046aad0(DAT_0059156c,5,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        FUN_0046ef80();
        FUN_0046a870();
        FUN_0046ba10();
        FUN_00499c10();
        _DAT_0073544c = 0;
        _DAT_00735448 = 0;
        FUN_0045d0a0();
        FUN_0047e430();
        FUN_0045c7a0();
      }
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    DAT_007cab46 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab46 == '\0') {
      DAT_007cab46 = '\x01';
      FUN_00454910();
    }
  }
  cVar5 = FUN_00469ca0();
  if ((((cVar5 == '\0') || (DAT_00575538 < (float)param_1[0x14])) ||
      ((0 < *(short *)(param_1 + 0x3242) ||
       ((cStack_27b != '\0' || (DAT_00575538 < (float)param_1[0xf])))))) || (DAT_00597992 < 0)) {
    DAT_007cab45 = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab45 == '\0') {
      sVar6 = 0;
      DAT_007cab45 = '\x01';
      uStack_124 = 0;
      iVar14 = 0;
      do {
        if ((*(char *)(DAT_005914b8 + iVar14) != '\0') &&
           ((*(ushort *)(DAT_005914b8 + 4 + iVar14) & 0x400) == 0)) {
          uStack_124 = uStack_124 + 1;
        }
        sVar6 = sVar6 + 1;
        iVar14 = iVar14 + 0x14;
      } while (sVar6 < 0x10);
      if ((short)uStack_124 < 1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(acStack_114,0x7d2,0x162);
        FUN_0047e2d0(acStack_114,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
      else {
        FUN_0046ef80();
        FUN_0046a870();
        FUN_0046ba10();
        FUN_00446150();
        _DAT_0073544c = 0;
        _DAT_00735448 = 0;
        FUN_0045d0a0();
        FUN_0047e430();
        FUN_0045c7a0();
      }
    }
  }
  cVar5 = FUN_00469ca0();
  if ((((cVar5 == '\0') || (DAT_00575538 < (float)param_1[0xf])) ||
      (DAT_00575538 < (float)param_1[0x14])) || (local_251 != '\0')) {
    DAT_007cab3a = '\0';
  }
  else {
    DAT_007354a5 = 1;
    if (DAT_007cab3a == '\0') {
      DAT_007cab3a = '\x01';
      cVar5 = FUN_00467e80();
      if (cVar5 == '\0') {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else if ((DAT_00575538 < (float)param_1[0x19]) || (0 < *(short *)(param_1 + 0x3236))) {
        FUN_00468190();
      }
      else {
        FUN_004680d0();
      }
    }
  }
  cVar5 = FUN_0046c7a0();
  if (cVar5 != '\0') {
    cVar5 = FUN_00467e80();
    if ((cVar5 == '\0') || (local_251 != '\0')) {
      FUN_00468190();
    }
    uStack_124 = FUN_00464db0();
    if (0 < (short)uStack_124) {
      local_14 = (float)param_1[0xe] -
                 (float)(int)(short)uStack_124 * (float)_DAT_00575690 *
                 (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
      param_1[0xe] = local_14;
      if ((int)DAT_00597992 == ((int)DAT_00597992 / 10) * 10) {
        DAT_00596d24 = 1;
      }
      if ((float)param_1[0xe] <= DAT_00575538) {
        param_1[0xe] = 0;
      }
    }
    cVar5 = FUN_00464e30();
    if (cVar5 == '\0') {
      uStack_124 = FUN_00465090();
      sVar6 = (short)uStack_124;
      if ((0 < sVar6) &&
         (local_14 = (float)(int)sVar6, (float)(int)local_14 <= (float)param_1[0x15])) {
        local_14 = (float)param_1[0x15] -
                   (float)(int)sVar6 * (float)_DAT_00575690 *
                   (float)(double)CONCAT44(_DAT_0073544c,_DAT_00735448);
        param_1[0x15] = local_14;
        if ((int)DAT_00597992 == ((int)DAT_00597992 / 10) * 10) {
          DAT_00596d21 = 1;
        }
        if ((float)param_1[0x15] <= DAT_00575538) {
          param_1[0x15] = 0;
        }
      }
    }
    else {
      param_1[0x15] = 0;
      if ((int)DAT_00597992 == ((int)DAT_00597992 / 10) * 10) {
        DAT_00596d21 = 1;
      }
    }
  }
  if ((DAT_007356cf != '\0') && ((int)DAT_00597992 == ((int)DAT_00597992 / 0xfa) * 0xfa)) {
    iVar14 = FUN_0046a5d0();
    iVar18 = FUN_00469760();
    uStack_124 = iVar18 - iVar14;
    sVar6 = 0;
    iVar14 = 0;
    do {
      if ((((*(ushort *)(DAT_005914bc + 0x24 + iVar14) & 1) != 0) &&
          (0 < *(short *)(DAT_005914bc + 0x22 + iVar14))) && (0 < (short)uStack_124)) {
        psVar1 = (short *)(DAT_005914bc + 0x22 + iVar14);
        *psVar1 = *psVar1 + 1;
        DAT_00596d22 = 1;
      }
      sVar6 = sVar6 + 1;
      iVar14 = iVar14 + 0x526;
    } while (sVar6 < 0x80);
  }
  if ((DAT_007356d0 != '\0') && ((int)DAT_00597992 == ((int)DAT_00597992 / 0xfa) * 0xfa)) {
    sVar6 = 0;
    iVar14 = 0;
    do {
      if ((((*(ushort *)(DAT_005914bc + 0x24 + iVar14) & 2) != 0) &&
          (0 < *(short *)(DAT_005914bc + 0x22 + iVar14))) && (0 < (short)uStack_124)) {
        psVar1 = (short *)(DAT_005914bc + 0x22 + iVar14);
        *psVar1 = *psVar1 + -1;
        DAT_00596d22 = 1;
      }
      sVar6 = sVar6 + 1;
      iVar14 = iVar14 + 0x526;
    } while (sVar6 < 0x80);
  }
  if ((DAT_007cab1c < 2) && ((int)DAT_00597992 == ((int)DAT_00597992 / 0x3c) * 0x3c)) {
    uStack_260._4_4_ = 0;
    uStack_260._0_4_ = 0;
    fVar19 = (float10)FUN_0043b710(param_1 + 6,&uStack_260);
    local_14 = (float)ABS(fVar19);
    if ((DAT_007cab1c == -3) && ((DAT_0072e6cc != '\0' && (DAT_0072e7cc != '\0')))) {
      sVar6 = FUN_00462db0();
      if (sVar6 != -1) {
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
        if ((*(uint *)(sVar6 * 0x498 + 0x30 + DAT_005912a8) & 0x10) == 0) {
          uVar22 = CONCAT44(&DAT_0072e7cc,acStack_114);
        }
        else {
          uVar22 = CONCAT44(&DAT_0072e6cc,acStack_114);
        }
        FUN_0046eeb0(uVar22);
        FUN_0046d250();
        FUN_004d6070(acStack_114,&DAT_0056c5e0);
        FUN_0046eeb0(auStack_228,DAT_005912a8 + sVar6 * 0x498 + 0x48);
        FUN_0046d250();
        FUN_004d6070(acStack_114,auStack_228);
        FUN_004d6070(acStack_114,&DAT_0056c5e0);
        FUN_0046eeb0(auStack_228,&DAT_0072e8cc);
        FUN_0046d250();
        FUN_004d6070(acStack_114,auStack_228);
        FUN_004f1990(auStack_228,0x100,(int)DAT_005914f0);
        FUN_004d6070(acStack_114,auStack_228);
        FUN_0046eeb0(auStack_228,&DAT_0072e9cc);
        FUN_0046d250();
        FUN_004d6070(acStack_114,auStack_228);
        FUN_0046d380();
        FUN_0047e2d0(acStack_114,0x200,0,0xc,&DAT_00733b44,0,0);
      }
      DAT_007cab1c = -2;
    }
    if ((DAT_007cab1c == -1) && (DAT_0072eacc != '\0')) {
      sVar6 = FUN_00462db0();
      if (sVar6 != -1) {
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_0046eeb0(acStack_114,&DAT_0072eacc);
        FUN_0046d250();
        FUN_004f1990(auStack_228,0x100,(int)DAT_005914f8);
        FUN_004d6070(acStack_114,auStack_228);
        FUN_0046eeb0(auStack_228,&DAT_0072ebcc);
        FUN_0046d250();
        FUN_004d6070(acStack_114,auStack_228);
        FUN_004f1990(auStack_228,0x100,(int)DAT_00591502);
        FUN_004d6070(acStack_114,auStack_228);
        FUN_0046eeb0(auStack_228,&DAT_0072eccc);
        FUN_0046d250();
        FUN_004d6070(acStack_114,auStack_228);
        FUN_0046d380();
        FUN_0047e2d0(acStack_114,0x200,0,0xc,&DAT_00733b44,0,0);
      }
      DAT_007cab1c = 0;
    }
    if ((local_14 <= (float)_DAT_00575650) || (0 < DAT_007cab1c)) {
      uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
      if (((float)_DAT_00575658 < local_14) &&
         (((uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260), DAT_007cab1c == 1 &&
           (uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260), local_251 == '\0')) &&
          (uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260), DAT_0072efcc != '\0'))))
      {
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_0047e2d0(&DAT_0072efcc,0x200,0,0xc,&DAT_00733b44,0,0);
        DAT_007cab1c = 2;
        uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
      }
    }
    else {
      uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260);
      if ((local_251 == '\0') &&
         (uStack_260 = CONCAT44(uStack_260._4_4_,(undefined4)uStack_260), DAT_0072eecc != '\0')) {
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_0047e2d0(&DAT_0072eecc,0x200,0,0xc,&DAT_00733b44,0,0);
        DAT_007cab1c = 1;
      }
    }
  }
  if ((int)param_1[0x28] < 0) {
    param_1[0x28] = 0;
    DAT_00596d22 = 1;
  }
  if ((byte)((float)param_1[0xe] < DAT_00575538 |
            (byte)((ushort)((ushort)(NAN((float)param_1[0xe]) || NAN(DAT_00575538)) << 10) >> 8)) ==
      1) {
    param_1[0xe] = 0;
    DAT_00596d24 = 1;
  }
  sVar6 = FUN_0046b9b0();
  if (*(short *)(sVar6 * 0x1fc + 0x90 + DAT_005912b0) < 1) {
    *(undefined2 *)(sVar6 * 0x1fc + 0x90 + DAT_005912b0) = 1;
  }
  if (*(short *)(*(short *)(param_1 + 0x1d) * 0x1fc + 0x90 + DAT_005912b0) < 1) {
    *(undefined2 *)(*(short *)(param_1 + 0x1d) * 0x1fc + 0x90 + DAT_005912b0) = 1;
  }
  if ((byte)((byte)((ushort)((ushort)(NAN((float)param_1[0x11]) || NAN(local_28c)) << 10) >> 8) |
            (byte)((ushort)((ushort)((float)param_1[0x11] == local_28c) << 0xe) >> 8)) != 0x40) {
    DAT_007cab19 = 1;
  }
  if (DAT_007354b2 < 1) {
    return;
  }
  if (DAT_007354ab != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 != '\0') {
    return;
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    cVar5 = FUN_00469ca0();
    if (cVar5 != '\0') goto LAB_004521f9;
  }
  else {
LAB_004521f9:
    if ((DAT_007cab47 == '\0') &&
       ((byte)(_DAT_005759e0 < _DAT_00575618 |
              (byte)((ushort)((ushort)(NAN(_DAT_005759e0) || NAN(_DAT_00575618)) << 10) >> 8)) == 1)
       ) {
      _DAT_005759e0 = _DAT_005759e0 * _DAT_00575660;
      DAT_00597970 = FUN_004d5e10();
      FUN_004a99f0();
      FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
    }
  }
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') goto LAB_004522c6;
  }
  if ((DAT_007cab47 == '\0') && (_DAT_00575598 < _DAT_005759e0)) {
    _DAT_005759e0 = _DAT_005759e0 * _DAT_00575640;
    DAT_00597970 = FUN_004d5e10();
    FUN_004a99f0();
    FUN_0046aad0(DAT_00591560,1,(int)DAT_007353f2,(int)DAT_007353f2);
  }
LAB_004522c6:
  cVar5 = FUN_00469ca0();
  if (cVar5 == '\0') {
    cVar5 = FUN_00469ca0();
    if (cVar5 == '\0') {
      cVar5 = FUN_00469ca0();
      if (cVar5 == '\0') {
        cVar5 = FUN_00469ca0();
        if (cVar5 == '\0') {
          DAT_007cab47 = 0;
          return;
        }
      }
    }
  }
  DAT_007cab47 = 1;
  return;
}

