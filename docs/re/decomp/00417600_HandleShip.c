/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00417600
 * Entry: 00417600
 * Hint: HandleShip
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00417600(void)

{
  float fVar1;
  char *pcVar2;
  undefined4 uVar3;
  float fVar4;
  bool bVar5;
  char cVar6;
  short sVar7;
  byte bVar11;
  ushort uVar8;
  uint uVar9;
  int iVar10;
  byte bVar12;
  undefined4 uVar13;
  undefined1 local_278 [259];
  undefined2 uStack_175;
  undefined1 uStack_173;
  bool bStack_172;
  uint local_170;
  undefined4 uStack_16c;
  undefined1 local_168 [2];
  short sStack_166;
  short sStack_164;
  uint uStack_158;
  byte bStack_151;
  uint uStack_150;
  undefined1 local_14c [256];
  undefined4 uStack_4c;
  byte bStack_48;
  byte bStack_47;
  char cStack_46;
  byte bStack_45;
  byte bStack_44;
  byte bStack_43;
  char cStack_42;
  char cStack_41;
  char cStack_40;
  byte bStack_3f;
  byte bStack_3e;
  char cStack_3d;
  char cStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined1 uStack_28;
  uint local_24;
  float local_20;
  float local_1c;
  uint uStack_18;
  int iStack_14;
  
  FUN_004bbb10(local_168);
  FUN_0045d0a0(1);
  FUN_0047e430(0);
  FUN_00448090();
  FUN_00432470();
  DAT_00596d3b = 1;
  DAT_00596d3c = 1;
  FUN_004186b0(1);
  DAT_00596d3b = 0;
  DAT_00596d3c = 0;
  _DAT_007354a0 = 0xbf800000;
  DAT_007354be = 0;
  DAT_007354aa = 0;
  FUN_00419210();
  FUN_00497df0();
  FUN_00477fa0(DAT_00596d10,1);
  FUN_0046a870();
  FUN_00467e20();
  _DAT_00597988 = 0;
  FUN_0046e850();
  _DAT_00591294 = FUN_004d5e10();
  _DAT_0059129c = FUN_004d5e10();
  _DAT_00591298 = FUN_004d5e10();
  FUN_0046ab60();
  FUN_0046fbf0();
  FUN_0046fde0(0,"game loop");
  FUN_0046fde0(1,"pre draw tasks");
  FUN_0046fde0(2,"drawing");
  FUN_0046fde0(3,"post draw tasks");
  FUN_0046fde0(4,"HandleShip");
  FUN_0046fde0(5,"HandleShipDisplay");
  FUN_0046fde0(6,"AI routines");
  FUN_0046fde0(7,"HandleShot");
  FUN_0046fde0(8,"misc handlers");
  FUN_0046fde0(9,"collisions");
  FUN_0046fde0(10,"player");
  FUN_0046fde0(0xb,"misc handlers2");
  FUN_0046fde0(0xc,"DrawStatus");
  FUN_0046fde0(0xd,"ProcessSpriteWorld");
  FUN_0046fde0(0xe,"AnimateSpriteWorld");
  FUN_0046fde0(0xf,"PostAnimate");
  FUN_0046fde0(0x10,"locking");
  FUN_0046fde0(0x11,"erase");
  FUN_0046fde0(0x12,&DAT_0056b810);
  FUN_0046fde0(0x13,"update");
  FUN_0046fde0(0x14,"calc AI odds");
  *(undefined1 *)(DAT_00596d10 + 0xec) = 1;
  DAT_00735489 = '\0';
  DAT_00596d38 = '\0';
  FUN_004b68d0(8,0);
  FUN_004b68d0(0xf,0);
  while( true ) {
    if ((DAT_00596d39 != '\0') || (DAT_00596d38 != '\0')) break;
    FUN_0046fe20(0);
    FUN_00432ea0();
    DAT_007354a5 = '\0';
    if (DAT_00735489 == '\0') {
      if (*(char *)(DAT_00596d10 + 0xec) == '\0') {
        FUN_00477fa0(DAT_00596d10,0);
        FUN_00497500(3);
        if (*(char *)(DAT_00596d10 + 0xec) != '\0') {
          FUN_0046a870();
          FUN_0045d0a0(1);
        }
      }
      else {
        FUN_0046fe20(1);
        _DAT_005997c4 = *(float *)(DAT_005912a0 + 0x18);
        _DAT_005997c8 = *(float *)(DAT_005912a0 + 0x1c);
        if ((int)DAT_00597992 == ((int)DAT_00597992 / 3) * 3) {
          DAT_00596d3d = 1;
          _DAT_00591294 = FUN_004d5e10();
        }
        else {
          DAT_00596d3d = 0;
        }
        FUN_004186b0(1);
        DAT_007354bc = DAT_007354bc + 1;
        if (DAT_0073548d == '\0') {
          DAT_00597984 = FUN_004d5e10();
        }
        else {
          uVar9 = FUN_004d5e10();
          if (DAT_00597984 + 0x78U < uVar9) {
            if (DAT_00597984 == 0) {
              FUN_004b8ca0(local_14c,0x7d2,0x11a);
              uVar13 = 100;
            }
            else {
              iVar10 = FUN_004d5e10(local_278);
              local_170 = iVar10 - DAT_00597984;
              uStack_16c = 0;
              local_20 = ((float)(int)DAT_007354bc * (float)_DAT_005751f0) / (float)local_170;
              local_24 = (uint)ROUND(local_20);
              local_1c = local_20 - (float)(int)local_24;
              if ((int)local_20 < 0) {
                uVar9 = (uint)(0 < (int)local_1c);
              }
              else {
                uVar9 = -(uint)(0x80000000 < (uint)local_1c);
              }
              FUN_004bbce0(local_24 + uVar9);
              FUN_0046d250(local_278);
              FUN_004d6010(local_14c,local_278);
              FUN_004d6070(local_14c,&DAT_0056b830);
              FUN_004cd1a0(local_14c,0x7d2,0x11b);
              FUN_0046d380(local_14c);
              uVar13 = 999;
            }
            FUN_0047e2d0(local_14c,uVar13,0,0xc,&DAT_00733b44,0,0);
            DAT_00597984 = FUN_004d5e10();
            DAT_007354bc = 0;
          }
        }
        fVar1 = _DAT_005997c4 - *(float *)(DAT_005912a0 + 0x18);
        fVar4 = _DAT_005997c8 - *(float *)(DAT_005912a0 + 0x1c);
        if (DAT_00596d34 != '\0') {
          fVar1 = fVar1 * _DAT_005751f8;
          fVar4 = _DAT_005751f8 * fVar4;
        }
        FUN_0046ee50(fVar1,fVar4);
        FUN_00438f40();
        FUN_0046fe80(1);
        FUN_0046fe20(2);
        FUN_0046fe20(0xd);
        FUN_004781f0(DAT_00596d10);
        FUN_0046fe80(0xd);
        FUN_0046fe20(0xe);
        FUN_00478480(DAT_00596d10);
        FUN_0046fe80(0xe);
        FUN_0046fe20(0xf);
        FUN_00439d40();
        FUN_0046fe80(0xf);
        FUN_004b6850();
        FUN_0046fe80(2);
        FUN_0046fe20(3);
        cVar6 = FUN_00469d10((int)DAT_00591514);
        if (cVar6 == '\0') {
          DAT_007cab53 = '\0';
        }
        else if ((((DAT_007cab53 == '\0') && (DAT_00596d38 == '\0')) &&
                 (DAT_007cab53 = '\x01', *(float *)(DAT_005912a0 + 0x50) <= _DAT_005751fc)) &&
                (((*(short *)(DAT_005912a0 + 0x76) != 0x2ff &&
                  (fVar1 = *(float *)(DAT_005912a0 + 0x3c), fVar1 <= _DAT_005751fc)) &&
                 ((*(short *)(DAT_005912a0 + 0xc908) < 1 &&
                  ((*(char *)(DAT_005912a0 + 0xb8) != '\0' ||
                   ((byte)(fVar1 < _DAT_00575200 |
                          (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575200)) << 10) >> 8))
                    == 1)))))))) {
          DAT_00596d38 = '\x01';
        }
        if (DAT_00596d34 != '\0') {
          FUN_004186b0(0);
        }
        DAT_00597992 = DAT_00597992 + 1;
        if (0x400 < DAT_00597992) {
          DAT_00597992 = 0;
          if (((sStack_164 == 0x1e) && (sStack_166 == 6)) && (DAT_00597a12 < 1)) {
            FUN_0047e2d0(&DAT_0056b834,5,3,9,&DAT_00733b5c,0,0);
          }
          uStack_4c._0_1_ = s_EV_NovaEV_NovaEV_0056b70f[0];
          uStack_4c._1_1_ = s_EV_NovaEV_NovaEV_0056b70f[1];
          uStack_4c._2_1_ = s_EV_NovaEV_NovaEV_0056b70f[2];
          uStack_4c._3_1_ = s_EV_NovaEV_NovaEV_0056b70f[3];
          bStack_48 = s_EV_NovaEV_NovaEV_0056b70f[4];
          bStack_47 = s_EV_NovaEV_NovaEV_0056b70f[5];
          cStack_46 = s_EV_NovaEV_NovaEV_0056b70f[6];
          bStack_45 = s_EV_NovaEV_NovaEV_0056b70f[7];
          bStack_44 = s_EV_NovaEV_NovaEV_0056b70f[8];
          bStack_43 = s_EV_NovaEV_NovaEV_0056b70f[9];
          cStack_42 = s_EV_NovaEV_NovaEV_0056b70f[10];
          cStack_41 = s_EV_NovaEV_NovaEV_0056b70f[0xb];
          uStack_175 = DAT_0056b70c;
          cStack_40 = s_EV_NovaEV_NovaEV_0056b70f[0xc];
          bStack_3f = s_EV_NovaEV_NovaEV_0056b70f[0xd];
          bStack_3e = s_EV_NovaEV_NovaEV_0056b70f[0xe];
          cStack_3d = s_EV_NovaEV_NovaEV_0056b70f[0xf];
          uStack_173 = DAT_0056b70e;
          cStack_3c = s_EV_NovaEV_NovaEV_0056b70f[0x10];
          uStack_38 = 0;
          uStack_34 = 0;
          uStack_30 = 0;
          uStack_2c = 0;
          uStack_28 = 0;
          iStack_14 = *(int *)(DAT_005912a0 + 0x1d1760);
          pcVar2 = *(char **)(DAT_005912a0 + 0xe26f8);
          uVar13 = *(undefined4 *)(DAT_005912a0 + 0x4b7a0);
          uVar3 = *(undefined4 *)(DAT_005912a0 + 0x4b7a4);
          bStack_151 = 0;
          if (pcVar2 != (char *)0x0) {
            while ((iVar10 = FUN_004eb76d(&uStack_38), iVar10 + 1U < 0x11 && (*pcVar2 != '\0'))) {
              FUN_004eb81d(&uStack_38,pcVar2,0x11);
            }
          }
          bVar11 = (uStack_38._3_1_ ^ bStack_3e) - 0xf ^ uStack_30._2_1_ ^ (byte)uStack_30 ^
                   uStack_2c._3_1_;
          bVar12 = bVar11 << 4 | (byte)((int)(uint)bVar11 >> 4);
          bVar11 = (byte)((int)(uint)bVar12 >> 6);
          bVar11 = (bVar11 << 7 | (byte)((int)(uint)(byte)(bVar12 << 2 | bVar11) >> 1)) ^
                   uStack_38._1_1_;
          bVar11 = bVar11 << 2 | (byte)((int)(uint)bVar11 >> 6);
          bVar11 = (bVar11 * '\x02' | (byte)((int)(uint)bVar11 >> 7)) + 0x5f;
          uStack_150 = (uint)bStack_3f;
          local_24 = (uint)bStack_47;
          bVar11 = (((bVar11 * '\x10' | (byte)((int)(uint)bVar11 >> 4)) ^ bStack_3f ^ bStack_47 ^
                    (byte)iStack_14) + 0x42 ^ bStack_3f ^ (byte)iStack_14) + 0x95;
          bVar11 = ((bVar11 * '\x02' | (byte)((int)(uint)bVar11 >> 7)) ^ uStack_34._3_1_) + 0x1e ^
                   (byte)uStack_2c;
          bVar11 = ((bVar11 << 6 | (byte)((int)(uint)bVar11 >> 2)) ^ uStack_4c._3_1_) + 0xac ^
                   uStack_38._3_1_ ^ uStack_2c._1_1_;
          uVar8 = FUN_004d5a00(uVar13,uVar3);
          bVar11 = (bVar11 << 6 | (byte)((int)(uint)bVar11 >> 2)) ^ (byte)iStack_14;
          bVar12 = (bVar11 << 2 | (byte)((int)(uint)bVar11 >> 6)) ^ (byte)uStack_34;
          bVar11 = (byte)((int)(uint)bVar12 >> 5);
          bStack_151 = (bVar11 << 5 | (byte)((int)(uint)(byte)(bVar12 << 3 | bVar11) >> 3)) ^
                       (byte)iStack_14;
          cVar6 = FUN_004160e0(&bStack_151);
          bVar12 = ((cVar6 + 0x19U) * '\b' | (byte)((int)(uint)(byte)(cVar6 + 0x19U) >> 5)) ^
                   uStack_2c._3_1_;
          FUN_004160a0(bVar12);
          bVar11 = (byte)((int)(uint)bVar12 >> 2);
          FUN_004160d0();
          uStack_18._0_1_ = (byte)uStack_4c;
          bVar11 = ((bVar11 << 5 | (byte)((int)(uint)(byte)(bVar12 << 6 | bVar11) >> 3)) ^
                    (byte)iStack_14 ^ uStack_2c._2_1_ ^ (byte)uStack_18 ^ (byte)local_24) + 7 ^
                   (byte)uStack_30;
          bVar11 = (bVar11 << 4 | (byte)((int)(uint)(byte)(bVar11 + 0xa0) >> 4)) - 0x23;
          bVar11 = (bVar11 * '\x02' | (byte)((int)(uint)bVar11 >> 7)) ^ uStack_2c._1_1_;
          uStack_18 = uStack_4c & 0xff;
          FUN_004160a0(bVar11);
          uStack_158 = (uint)uStack_4c._1_1_;
          bVar11 = bVar11 + 0x3e ^ (byte)iStack_14 ^ uStack_4c._1_1_;
          if ((int)(uint)bVar11 < (int)uStack_34._2_1_) {
            bVar11 = bVar11 << 3 | (byte)((int)(uint)bVar11 >> 5);
          }
          bVar12 = (bVar11 ^ (byte)iStack_14) - 0x1f ^ bStack_45;
          bVar11 = FUN_004160f0();
          uStack_150._0_1_ = bVar12 ^ bVar11 ^ (byte)uStack_18 ^ (byte)uStack_30 ^ (byte)uStack_150;
          bVar11 = (byte)((int)(uint)(byte)uStack_150 >> 5);
          bVar12 = (byte)uStack_150 << 3 | bVar11;
          uStack_150 = (uint)bStack_43;
          if ((int)(char)bStack_43 < (int)(uint)bVar12) {
            bVar12 = bVar11 << 7 | (byte)((int)(uint)bVar12 >> 1);
          }
          bVar11 = (bVar12 << 5 | (byte)((int)(uint)bVar12 >> 3)) ^ bStack_44 ^ uStack_34._3_1_ ^
                   (byte)iStack_14;
          if (0x5f < bVar11) {
            bStack_151 = bVar11;
            bVar11 = FUN_004160e0(&bStack_151);
          }
          bVar11 = (bVar11 << 6 | (byte)((int)(uint)bVar11 >> 2)) + 0xad;
          uStack_18._0_1_ =
               ((bVar11 * -0x80 | (byte)((int)(uint)bVar11 >> 1)) ^ uStack_38._2_1_) + 0x5b ^
               (byte)uStack_18;
          bVar11 = ((byte)uStack_18 << 6 | (byte)((int)(uint)(byte)uStack_18 >> 2)) - 0x3e ^
                   uStack_2c._2_1_;
          if (bVar11 < 0x94) {
            bVar11 = bVar11 << 6 | (byte)((int)(uint)bVar11 >> 2);
          }
          bVar11 = (bVar11 ^ (byte)iStack_14) * '\x02' |
                   (byte)((int)(uint)(bVar11 ^ (byte)iStack_14) >> 7);
          bVar11 = (bVar11 << 2 | (byte)((int)(uint)bVar11 >> 6)) + 0x45;
          bVar11 = bVar11 * '\x10' | (byte)((int)(uint)bVar11 >> 4);
          bVar11 = (bVar11 << 2 | (byte)((int)(uint)bVar11 >> 6)) + 0x62 ^ uStack_30._2_1_;
          if ((int)(uint)bVar11 < (int)(char)uStack_38._1_1_) {
            bVar11 = bVar11 << 5 | (byte)((int)(uint)bVar11 >> 3);
          }
          uStack_18 = (uint)uStack_30._1_1_;
          if ((int)(char)uStack_30._1_1_ < (int)(uint)bVar11) {
            bVar11 = bVar11 ^ uStack_30._1_1_;
          }
          bVar11 = (((bVar11 ^ (byte)iStack_14) << 6 |
                    (byte)((int)(uint)(byte)((bVar11 ^ (byte)iStack_14) + 0x6c) >> 2)) + 3 ^
                   uStack_30._1_1_) + 0x93;
          bVar11 = bVar11 * '\b' | (byte)((int)(uint)bVar11 >> 5);
          bVar11 = ((bVar11 * '\x02' | (byte)((int)(uint)bVar11 >> 7)) ^ uStack_2c._3_1_ ^
                   (byte)uStack_34) + 0x99;
          if (0x47 < bVar11) {
            bVar11 = bVar11 ^ (byte)uStack_38;
          }
          if (bVar11 < 3) {
            bVar11 = *(byte *)((int)&uStack_175 + (uint)bVar11);
          }
          if (bVar11 <= uVar8) {
            do {
              uVar8 = uVar8 - bVar11;
            } while (bVar11 <= uVar8);
          }
          bStack_172 = iStack_14 != 0 && uVar8 == 0;
          bVar11 = (bVar11 ^ (byte)iStack_14) - 0x27;
          FUN_004160b0(bVar11);
          bVar11 = bVar11 ^ (byte)local_24;
          cVar6 = (((bVar11 << 6 | (byte)((int)(uint)bVar11 >> 2)) + 10 ^ (byte)iStack_14 ^
                    (byte)uStack_158 ^ uStack_30._2_1_) + 0x96 ^ uStack_4c._2_1_ ^ bStack_48 ^
                  (byte)uStack_150) + 0xb;
          if (cVar6 != '\0') {
            FUN_00416090(cVar6);
          }
          iVar10 = DAT_005912a0;
          if ((*(int *)(DAT_005912a0 + 0x1d1760) == 0) || (bStack_172 != false)) {
            bVar5 = false;
          }
          else {
            bVar5 = true;
          }
          if (bVar5) {
            local_20 = (float)*(int *)(DAT_005912a0 + 0xa0) * (float)_DAT_00575208;
            *(int *)(DAT_005912a0 + 0xa0) = (int)ROUND(local_20);
            local_1c = local_20 - (float)*(int *)(iVar10 + 0xa0);
            if ((int)local_20 < 0) {
              uVar9 = (uint)(0 < (int)local_1c);
            }
            else {
              uVar9 = -(uint)(0x80000000 < (uint)local_1c);
            }
            *(uint *)(iVar10 + 0xa0) = *(int *)(iVar10 + 0xa0) + uVar9;
            DAT_00596d22 = 1;
          }
        }
        if ((DAT_00734c1a != -1) && (DAT_00591a94 == 0)) {
          DAT_00591a94 = FUN_004bc2a0((int)DAT_00734c1a);
          if (DAT_00591a94 != 0) {
            FUN_0046aad0(DAT_00591a94,0x32,(int)DAT_007353f2,(int)DAT_007353f2);
          }
          DAT_00734c1a = -1;
        }
        if ((DAT_00591a94 != 0) && (sVar7 = FUN_004d6770(DAT_00591a94), sVar7 == 0)) {
          FUN_004d64d0(DAT_00591a94);
          DAT_00591a94 = 0;
        }
        DAT_00596d29 = 0;
        DAT_00596d2a = 0;
        DAT_00596d2b = 0;
        DAT_00596d2d = 0;
        DAT_00596d2c = 0;
        DAT_00734c1a = -1;
        sVar7 = FUN_004d6770(DAT_00591554);
        if (sVar7 == 0) {
          uVar8 = FUN_00872375(0x14);
          if ((uVar8 & 1) == 0) {
            DAT_00596d34 = '\0';
            DAT_00596d3b = 0;
          }
          else {
            local_20 = *(float *)(DAT_005912a0 + 0x44);
            local_24 = (uint)ROUND(local_20);
            local_1c = local_20 - (float)(int)local_24;
            if ((int)local_20 < 0) {
              uVar8 = (ushort)(0 < (int)local_1c);
            }
            else {
              uVar8 = -(ushort)(0x80000000 < (uint)local_1c);
            }
            sVar7 = FUN_0046b210((int)(short)((short)local_24 + uVar8),
                                 (int)*(short *)(DAT_005912a0 + 0x68));
            uVar9 = (int)sVar7 >> 0x1f;
            if (((int)(((int)sVar7 ^ uVar9) - uVar9) < 0xb) &&
               (sVar7 = FUN_004d6770(DAT_00591550), sVar7 != 0)) {
              DAT_00596d34 = '\0';
            }
            else {
              DAT_00596d34 = '\x01';
            }
          }
        }
        else {
          DAT_00596d34 = '\x01';
        }
        if (DAT_00596d3a == '\0') {
          DAT_00596d3b = 0;
        }
        if (DAT_007354a5 != '\0') {
          _DAT_00591298 = FUN_004d5e10();
        }
        fVar1 = *(float *)(DAT_005912a0 + 0x50);
        bVar11 = fVar1 < _DAT_005751fc |
                 (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_005751fc)) << 10) >> 8) |
                 (byte)((ushort)((ushort)(fVar1 == _DAT_005751fc) << 0xe) >> 8);
        if (((bVar11 == 1) || (bVar11 == 0x40)) || (*(char *)(DAT_005912a0 + 0xb8) == '\0')) {
          iVar10 = FUN_004d5e10();
          if (0x1e < (uint)(iVar10 - _DAT_0059129c)) {
            FUN_00497500(1);
            _DAT_0059129c = FUN_004d5e10();
          }
        }
        else {
          FUN_0046e840();
        }
        FUN_0046fe80(3);
      }
    }
    else {
      FUN_00497500(0xffffffff);
      if (DAT_00735489 == '\0') {
        FUN_00497df0();
      }
    }
    if (DAT_007354d0 != '\0') {
      FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_0047e2d0(&DAT_007354d0,500,0,0xc,&DAT_00733b44,0,0);
      FUN_0047e430(1);
      DAT_007354d0 = '\0';
    }
    FUN_0046fe80(0);
  }
  FUN_0046ff00("profile.txt");
  FUN_00467de0();
  FUN_0046ba10();
  DAT_007354aa = 0;
  FUN_004b68d0(0xff7f,0);
  FUN_00477c70(DAT_00596d10);
  FUN_004b6990(PTR_DAT_00575acc);
  uVar13 = FUN_004bba90(DAT_00596d1c);
  FUN_004b6b90(uVar13);
  return;
}

