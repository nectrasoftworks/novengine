/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00457580
 * Entry: 00457580
 * Hint: TryLandOrDock
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00457580(void)

{
  char *pcVar1;
  float fVar2;
  float fVar3;
  ushort uVar4;
  ushort uVar5;
  bool bVar6;
  byte bVar7;
  char cVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  int iVar12;
  uint uVar13;
  byte bVar14;
  int iVar15;
  ushort uVar16;
  ushort uVar17;
  int iVar18;
  undefined4 uVar19;
  undefined2 local_262;
  undefined1 local_260;
  byte local_25f;
  bool local_25e;
  undefined4 local_25c;
  undefined1 local_258 [256];
  uint local_158;
  uint local_154;
  undefined4 local_150;
  undefined4 local_14c;
  byte local_148;
  byte bStack_147;
  byte bStack_146;
  byte local_144;
  byte bStack_143;
  byte bStack_142;
  char local_140;
  byte bStack_13f;
  byte bStack_13d;
  byte local_13c;
  byte bStack_13b;
  byte bStack_13a;
  char local_138;
  undefined4 local_134;
  undefined4 local_130;
  undefined4 local_12c;
  undefined4 uStack_128;
  undefined1 uStack_124;
  float local_120;
  float local_11c;
  int local_118;
  undefined1 local_114 [256];
  int local_14;
  
  _local_148 = s_EV_NovaEV_NovaEV_0056c667._0_4_;
  local_118 = DAT_005912a0;
  _local_144 = s_EV_NovaEV_NovaEV_0056c667._4_4_;
  local_262 = DAT_0056c664;
  _local_140 = s_EV_NovaEV_NovaEV_0056c667._8_4_;
  local_260 = DAT_0056c666;
  _local_13c = s_EV_NovaEV_NovaEV_0056c667._12_4_;
  local_138 = s_EV_NovaEV_NovaEV_0056c667[0x10];
  local_134 = 0;
  local_130 = 0;
  local_12c = 0;
  uStack_128 = 0;
  uStack_124 = 0;
  local_14 = *(int *)(DAT_005912a0 + 0x1d1760);
  pcVar1 = *(char **)(DAT_005912a0 + 0xe26f8);
  local_150 = *(undefined4 *)(DAT_005912a0 + 0x4b7a0);
  local_14c = *(undefined4 *)(DAT_005912a0 + 0x4b7a4);
  local_25f = 0;
  if ((pcVar1 != (char *)0x0) && (*pcVar1 != '\0')) {
    while ((iVar12 = FUN_004eb76d(pcVar1), iVar12 != 0 &&
           (iVar12 = FUN_004eb76d(&local_134), iVar12 + 1U < 0x11))) {
      FUN_004eb81d(&local_134,pcVar1,0x11);
    }
  }
  bVar14 = (byte)local_14 - 0x19 ^ (byte)local_14;
  bVar14 = ((bVar14 << 3 | (byte)((int)(uint)bVar14 >> 5)) ^ bStack_143) + 0x31;
  bVar14 = (bVar14 * -0x80 | (byte)((int)(uint)bVar14 >> 1)) ^ (byte)local_134;
  local_158 = (uint)bStack_146;
  bVar14 = ((((bVar14 << 4 | (byte)((int)(uint)bVar14 >> 4)) + 0xb ^ bStack_146 ^ uStack_128._1_1_ ^
             bStack_13b) + 0xa6 ^ (byte)local_14 ^ local_13c ^ (byte)local_14 ^ local_134._1_1_ ^
             (byte)local_14 ^ (byte)local_134 ^ (byte)local_130) + 0x67 ^ bStack_142 ^
           (byte)local_14) + 0x58;
  if ((int)(char)local_134._1_1_ < (int)(uint)bVar14) {
    bVar14 = bVar14 ^ (byte)local_14;
  }
  bVar7 = FUN_0044aa60();
  bVar14 = ((bVar14 << 2 | (byte)((int)(uint)bVar14 >> 6)) ^ bVar7) + 0x1d ^ (byte)local_14;
  bVar14 = ((bVar14 << 7 | (byte)((int)(uint)(byte)(bVar14 + 0x5a) >> 1)) ^ (byte)local_14) + 0x93 ^
           (byte)local_14;
  bVar14 = bVar14 << 4 | (byte)((int)(uint)bVar14 >> 4);
  bVar14 = (bVar14 << 2 | (byte)((int)(uint)bVar14 >> 6)) ^ bStack_13f;
  local_154 = FUN_004d5990(local_150,local_14c);
  bVar14 = bVar14 + 0x78;
  bVar7 = (bVar14 * '\x04' | (byte)((int)(uint)bVar14 >> 6)) ^ local_134._2_1_ ^ (byte)local_158;
  bVar14 = (byte)((int)(uint)bVar7 >> 3);
  bVar7 = bVar14 << 5 | (byte)((int)(uint)(byte)(bVar7 << 5 | bVar14) >> 3);
  bVar14 = bVar7 ^ (byte)local_14;
  if ((int)(uint)bVar14 < (int)(char)uStack_128._2_1_) {
    bVar14 = bVar7;
  }
  if ((int)(char)(byte)local_130 < (int)(uint)bVar14) {
    bVar14 = bVar14 ^ local_144;
  }
  bVar14 = ((bVar14 ^ (byte)local_14) << 4 | (byte)((int)(uint)(bVar14 ^ (byte)local_14) >> 4)) ^
           uStack_128._3_1_ ^ bStack_13a;
  bVar14 = (bVar14 << 2 | (byte)((int)(uint)bVar14 >> 6)) + 0x75;
  FUN_0044aa30(bVar14);
  bVar14 = bVar14 * '\x02' | (byte)((int)(uint)bVar14 >> 7);
  bVar14 = bVar14 << 4 | (byte)((int)(uint)bVar14 >> 4);
  bVar14 = (bVar14 * '\x02' | (byte)((int)(uint)bVar14 >> 7)) + 0x9b;
  cVar8 = FUN_0044aa10(((bVar14 * '\x02' | (byte)((int)(uint)bVar14 >> 7)) ^ (byte)local_14) + 0x58
                       ^ uStack_128._3_1_);
  bVar14 = cVar8 + 0x9f;
  FUN_0044aa20(bVar14);
  FUN_0044aa30(bVar14);
  local_25f = (bVar14 * ' ' | (byte)((int)(uint)bVar14 >> 3)) ^ local_134._3_1_;
  cVar8 = FUN_0044aa50(&local_25f);
  bVar14 = (cVar8 + 0xa4U ^ local_134._1_1_ ^ uStack_128._2_1_) + 0x29;
  bVar14 = (((bVar14 * '\x04' | (byte)((int)(uint)bVar14 >> 6)) - 0x2f ^ (byte)local_14) + 0x82 ^
            local_148 ^ bStack_147 ^ (byte)local_14) + 0x84;
  FUN_0044aa20(bVar14);
  bVar14 = (bVar14 * ' ' | (byte)((int)(uint)bVar14 >> 3)) + 0xb2;
  bVar14 = (bVar14 * '\x02' | (byte)((int)(uint)bVar14 >> 7)) ^ (byte)local_14;
  bVar14 = (bVar14 << 5 | (byte)((int)(uint)bVar14 >> 3)) + 0x5a ^ bStack_13d ^ (byte)local_14;
  bVar14 = (((bVar14 << 5 | (byte)((int)(uint)bVar14 >> 3)) ^ (byte)local_14) - 0x18 ^
           local_130._3_1_) - 0x23 ^ local_134._2_1_ ^ local_130._1_1_;
  bVar7 = (byte)((int)(uint)bVar14 >> 7);
  bVar14 = (byte)((int)(uint)(byte)(bVar14 * '\x02' | bVar7) >> 1);
  bVar14 = ((bVar14 * '\x02' | (byte)((int)(uint)(byte)(bVar7 << 7 | bVar14) >> 7)) ^ (byte)local_14
           ) + 0x36 ^ (byte)local_14;
  if (bVar14 < 0x23) {
    bVar14 = bVar14 << 4 | (byte)((int)(uint)bVar14 >> 4);
  }
  bVar14 = bVar14 ^ local_12c._3_1_;
  if (bVar14 < 3) {
    bVar14 = *(byte *)((int)&local_262 + (uint)bVar14);
  }
  if ((uint)bVar14 <= (local_154 & 0xffff)) {
    do {
      local_154 = local_154 - bVar14;
    } while ((uint)bVar14 <= (local_154 & 0xffff));
  }
  local_25e = local_14 != 0;
  if (local_25e) {
    local_25e = (short)local_154 == 0;
  }
  bVar14 = (bVar14 ^ local_12c._2_1_) + 0x4d;
  bVar14 = bVar14 * '\b' | (byte)((int)(uint)bVar14 >> 5);
  bVar7 = (bVar14 << 4 | (byte)((int)(uint)bVar14 >> 4)) - 0x12 ^ local_12c._1_1_;
  bVar14 = FUN_0044aa60();
  bVar14 = (bVar7 ^ bVar14) + 0xb4;
  bVar7 = (byte)((int)(uint)bVar14 >> 4);
  bVar14 = (bVar7 << 4 | (byte)((int)(uint)(byte)(bVar14 * '\x10' | bVar7) >> 4)) ^ (byte)local_12c;
  bVar14 = (bVar14 << 6 | (byte)((int)(uint)bVar14 >> 2)) ^ local_134._2_1_;
  cVar8 = (bVar14 << 7 | (byte)((int)(uint)bVar14 >> 1)) + 0x57;
  if (cVar8 != '\0') {
    FUN_0044aa30(cVar8);
  }
  if ((*(int *)(DAT_005912a0 + 0x1d1760) == 0) || (local_25e != false)) {
    bVar6 = false;
  }
  else {
    bVar6 = true;
  }
  if ((bVar6) && (uVar13 = FUN_004d3a85(), 0x4b0 < uVar13)) {
    FUN_004da738(0xfffffffd,"EV Nova License.lcs");
  }
  cVar8 = FUN_0046e3f0(*(short *)(local_118 + 0x6c) * 0x498 + DAT_005912a8);
  if (((cVar8 == '\0') ||
      (iVar12 = *(short *)(local_118 + 0x6c) * 0x498,
      *(short *)(local_118 + 0x74) != *(short *)(iVar12 + 0x14 + DAT_005912a8))) ||
     (*(char *)(iVar12 + 0x44 + DAT_005912a8) == '\0')) {
    FUN_004d6010(local_114,&DAT_0056c5dc);
    FUN_004cd1a0(local_114,0x7d2,0x54);
    FUN_004d6070(local_114,&DAT_0056c5e0);
    iVar12 = *(short *)(local_118 + 0x6c) * 0x498;
    uVar16 = *(ushort *)(iVar12 + 0x34 + DAT_005912a8);
    if ((uVar16 & 0x1000) == 0) {
      if ((uVar16 & 0x2000) == 0) {
        if ((*(uint *)(iVar12 + 0x30 + DAT_005912a8) & 0x10) == 0) {
          FUN_004cd1a0(local_114,0x7d2,0x58);
        }
        else {
          FUN_004cd1a0(local_114,0x7d2,0x57);
        }
      }
      else {
        FUN_004cd1a0(local_114,0x7d2,0x56);
      }
    }
    else {
      FUN_004cd1a0(local_114,0x7d2,0x55);
    }
    if ((*(ushort *)(DAT_005912a8 + 0x34 + *(short *)(local_118 + 0x6c) * 0x498) & 0x3000) == 0) {
      FUN_004d6070(local_114,&DAT_0056c5e0);
      FUN_0046eeb0(local_258,*(short *)(local_118 + 0x6c) * 0x498 + DAT_005912a8 + 0x48);
      FUN_0046d250(local_258);
      FUN_004d6070(local_114,local_258);
      FUN_004d6070(local_114,&DAT_0056c6a4);
      if ((*(uint *)(DAT_005912a8 + 0x30 + *(short *)(local_118 + 0x6c) * 0x498) & 0x10) == 0) {
        uVar19 = 0x5a;
      }
      else {
        uVar19 = 0x59;
      }
      FUN_004cd1a0(local_114,0x7d2,uVar19);
    }
    FUN_0046d380(local_114);
    FUN_0047e2d0(local_114,0xfa,0,0xc,&DAT_00733b44,0,0);
    FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
    return;
  }
  iVar15 = *(int *)(iVar12 + 0x38 + DAT_005912a8);
  if (((0 < iVar15) && (*(char *)(iVar12 + 0x46 + DAT_005912a8) == '\0')) &&
     (*(int *)(DAT_005912a0 + 0xa0) < iVar15)) {
    local_114[0] = DAT_0056c5dc;
    FUN_004cd1a0(local_114,0x7d2,0x3d);
    FUN_004d6070(local_114,&DAT_0056c5e0);
    FUN_004d6070(local_114,&DAT_0072f2ec);
    FUN_004d6070(local_114,&DAT_0056c5e0);
    iVar12 = *(short *)(local_118 + 0x6c) * 0x498;
    if ((*(ushort *)(iVar12 + 0x34 + DAT_005912a8) & 0x1000) == 0) {
      if ((*(uint *)(iVar12 + 0x30 + DAT_005912a8) & 0x10) == 0) {
        FUN_004cd1a0(local_114,0x7d2,0x40);
      }
      else {
        FUN_004cd1a0(local_114,0x7d2,0x3f);
      }
    }
    else {
      FUN_004cd1a0(local_114,0x7d2,0x3e);
    }
    FUN_0046d380(local_114);
    FUN_0047e2d0(local_114,0xfa,0,0xc,&DAT_00733b44,0,0);
    DAT_00597a0e = 0xffff;
    DAT_00597a10 = 0xffff;
    return;
  }
  cVar8 = FUN_0046c7a0(local_118);
  if (cVar8 != '\0') {
    FUN_004b8ca0(local_114,0x7d2,0x49);
    FUN_0047e2d0(local_114,0xfa,0,0xc,&DAT_00733b44,0,0);
    FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
    return;
  }
  cVar8 = FUN_004687b0(local_118);
  if (cVar8 != '\0') {
    return;
  }
  cVar8 = FUN_004688e0(local_118);
  if (cVar8 != '\0') {
    return;
  }
  DAT_007cab28 = *(byte *)(DAT_005912a8 + 0x30 + *(short *)(local_118 + 0x6c) * 0x498) & 0x10;
  if ((*(uint *)(DAT_005912a8 + 0x30 + *(short *)(local_118 + 0x6c) * 0x498) & 0x20) != 0) {
    DAT_00597a0e = 0x2ee;
    *(undefined4 *)(local_118 + 0x4c) = 0;
    DAT_00597a10 = *(short *)(local_118 + 0x6c);
    FUN_004b8ca0(local_114,0x7d2,0x35);
    FUN_0047e2d0(local_114,0xfa,0,0xc,&DAT_00733b44,0,0);
  }
  sVar9 = *(short *)(local_118 + 0x6c);
  if (DAT_00597a10 == sVar9) {
    if (((DAT_00597a0e < 0x2ee) || (DAT_00575538 < *(float *)(local_118 + 0x4c))) ||
       (((float)_DAT_00575640 < ABS(*(float *)(local_118 + 0x20)) ||
        ((float)_DAT_00575640 < ABS(*(float *)(local_118 + 0x24)))))) {
      FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      sVar9 = *(short *)(local_118 + 0x6c);
      if (sVar9 < 0) {
        return;
      }
      if (0x7ff < sVar9) {
        return;
      }
      if (*(int *)(*(int *)(DAT_005912a8 + sVar9 * 0x498) + 0x50) == 0) {
        sVar9 = 0x4b;
      }
      else {
        sVar9 = FUN_00462410((int)sVar9);
        fVar2 = (float)(int)sVar9 * (float)_DAT_005756a0;
        fVar3 = fVar2 - (float)(int)ROUND(fVar2);
        sVar9 = (short)(int)ROUND(fVar2);
        if ((int)fVar2 < 0) {
          sVar9 = sVar9 + (ushort)(0 < (int)fVar3);
        }
        else {
          sVar9 = sVar9 - (ushort)(0x80000000 < (uint)fVar3);
        }
      }
      iVar12 = *(short *)(local_118 + 0x6c) * 0x498;
      fVar2 = *(float *)(local_118 + 0x18) - (float)(int)*(short *)(iVar12 + 4 + DAT_005912a8);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar16 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar16 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      uVar16 = (short)(int)ROUND(fVar2) + uVar16;
      uVar5 = (short)uVar16 >> 0xf;
      local_120 = *(float *)(local_118 + 0x1c) - (float)(int)*(short *)(iVar12 + 6 + DAT_005912a8);
      local_14 = (int)ROUND(local_120);
      local_11c = local_120 - (float)local_14;
      if ((int)local_120 < 0) {
        uVar17 = (ushort)(0 < (int)local_11c);
      }
      else {
        uVar17 = -(ushort)(0x80000000 < (uint)local_11c);
      }
      uVar17 = (short)local_14 + uVar17;
      uVar4 = (short)uVar17 >> 0xf;
      if ((((short)((uVar16 ^ uVar5) - uVar5) < sVar9) &&
          ((short)((uVar17 ^ uVar4) - uVar4) < sVar9)) && (0x2ed < DAT_00597a0e)) {
        uVar16 = *(ushort *)(iVar12 + 0x34 + DAT_005912a8);
        if ((uVar16 & 0x1000) == 0) {
          if ((uVar16 & 0x2000) == 0) {
            if (DAT_007cab28 == 0) {
              FUN_004b8ca0(local_114,0x7d2,0x48);
            }
            else {
              FUN_004b8ca0(local_114,0x7d2,0x47);
            }
          }
          else {
            FUN_004b8ca0(local_114,0x7d2,0x46);
          }
        }
        else {
          FUN_004b8ca0(local_114,0x7d2,0x45);
        }
        FUN_0047e2d0(local_114,0x168,0,0xc,&DAT_00733b44,0,0);
        return;
      }
      uVar16 = *(ushort *)(iVar12 + 0x34 + DAT_005912a8);
      if ((uVar16 & 0x1000) == 0) {
        if ((uVar16 & 0x2000) == 0) {
          if (DAT_007cab28 == 0) {
            FUN_004b8ca0(local_114,0x7d2,0x44);
          }
          else {
            FUN_004b8ca0(local_114,0x7d2,0x43);
          }
        }
        else {
          FUN_004b8ca0(local_114,0x7d2,0x42);
        }
      }
      else {
        FUN_004b8ca0(local_114,0x7d2,0x41);
      }
      FUN_0047e2d0(local_114,0x168,0,0xc,&DAT_00733b44,0,0);
      return;
    }
    iVar12 = sVar9 * 0x498;
    fVar2 = *(float *)(local_118 + 0x18) - (float)(int)*(short *)(iVar12 + 4 + DAT_005912a8);
    fVar3 = fVar2 - (float)(int)ROUND(fVar2);
    if ((int)fVar2 < 0) {
      uVar16 = (ushort)(0 < (int)fVar3);
    }
    else {
      uVar16 = -(ushort)(0x80000000 < (uint)fVar3);
    }
    uVar13 = (uint)(short)((short)(int)ROUND(fVar2) + uVar16);
    local_158 = (int)uVar13 >> 0x1f;
    local_158 = (uVar13 ^ local_158) - local_158;
    local_120 = *(float *)(local_118 + 0x1c) - (float)(int)*(short *)(iVar12 + 6 + DAT_005912a8);
    local_14 = (int)ROUND(local_120);
    local_11c = local_120 - (float)local_14;
    if ((int)local_120 < 0) {
      uVar16 = (ushort)(0 < (int)local_11c);
    }
    else {
      uVar16 = -(ushort)(0x80000000 < (uint)local_11c);
    }
    uVar16 = (short)local_14 + uVar16;
    uVar5 = (short)uVar16 >> 0xf;
    if (*(int *)(*(int *)(DAT_005912a8 + iVar12) + 0x50) == 0) {
      sVar9 = 0x4b;
    }
    else {
      sVar9 = FUN_00462410((int)sVar9);
      local_120 = (float)(int)sVar9 * (float)_DAT_005756a0;
      local_14 = (int)ROUND(local_120);
      local_11c = local_120 - (float)local_14;
      if ((int)local_120 < 0) {
        sVar9 = (short)local_14 + (ushort)(0 < (int)local_11c);
      }
      else {
        sVar9 = (short)local_14 - (ushort)(0x80000000 < (uint)local_11c);
      }
    }
    if ((sVar9 <= (short)local_158) || (sVar9 <= (short)((uVar16 ^ uVar5) - uVar5))) {
      FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      if (*(short *)(local_118 + 0x6c) < 0) {
        return;
      }
      uVar16 = *(ushort *)(DAT_005912a8 + 0x34 + *(short *)(local_118 + 0x6c) * 0x498);
      if ((uVar16 & 0x1000) == 0) {
        if ((uVar16 & 0x2000) == 0) {
          if (DAT_007cab28 == 0) {
            FUN_004b8ca0(local_114,0x7d2,0x44);
          }
          else {
            FUN_004b8ca0(local_114,0x7d2,0x43);
          }
        }
        else {
          FUN_004b8ca0(local_114,0x7d2,0x42);
        }
      }
      else {
        FUN_004b8ca0(local_114,0x7d2,0x41);
      }
      FUN_0047e2d0(local_114,0x168,0,0xc,&DAT_00733b44,0,0);
      return;
    }
    DAT_00773eea = 0;
    DAT_005912ac = *(short *)(local_118 + 0x6c) * 0x498 + DAT_005912a8;
    if ((DAT_00734c1e != *(short *)(local_118 + 0x6c)) || (DAT_00734c1e < 0)) {
      sVar9 = 0;
      do {
        sVar10 = FUN_004683b0(100);
        iVar12 = (int)sVar9;
        sVar9 = sVar9 + 1;
        (&DAT_00734c20)[iVar12] = sVar10 + 1;
      } while (sVar9 < 1000);
      FUN_0043cf00();
    }
    DAT_00734c1e = *(undefined2 *)(local_118 + 0x6c);
    DAT_00597a12 = 0;
    FUN_00475b80(DAT_00591af4,0);
    DAT_00734c18 = 0;
    FUN_0042f1b0();
    FUN_0045d320();
    FUN_004313c0();
    FUN_0046ab60();
    iVar12 = *(int *)(DAT_00597a10 * 0x498 + 0x38 + DAT_005912a8);
    if (((0 < iVar12) && (*(char *)(DAT_00597a10 * 0x498 + 0x46 + DAT_005912a8) == '\0')) &&
       (*(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - iVar12,
       *(int *)(DAT_005912a0 + 0xa0) < 0)) {
      *(undefined4 *)(DAT_005912a0 + 0xa0) = 0;
    }
    local_120 = -NAN;
    local_150 = 0xffffffff;
    FUN_00470120("landing on spob ");
    FUN_004701f0(*(short *)(local_118 + 0x6c) + 0x80);
    FUN_00470120(&DAT_0056c61c);
    FUN_00470150(*(short *)(local_118 + 0x6c) * 0x498 + DAT_005912a8 + 0x48);
    FUN_00470120(&DAT_0056c620);
    FUN_004b68d0(1,0);
    FUN_004b68d0(2,0);
    FUN_004b68d0(3,0);
    FUN_004b68d0(4,0);
    FUN_004b68d0(5,0);
    uVar16 = *(ushort *)(DAT_005912a8 + 0x34 + *(short *)(local_118 + 0x6c) * 0x498);
    if ((uVar16 & 0x1000) == 0) {
      if ((uVar16 & 0x2000) == 0) {
        FUN_00455e10();
        bVar6 = true;
      }
      else {
        local_150 = FUN_00456ca0();
        bVar6 = true;
      }
    }
    else {
      local_120 = (float)FUN_00456480();
      if (SUB42(local_120,0) == -1) {
        DAT_00597a10 = -1;
        bVar6 = false;
        DAT_00597a0e = 0;
      }
      else {
        bVar6 = true;
      }
    }
    if (!bVar6) {
      return;
    }
    iVar12 = *(short *)(local_118 + 0x76) * 0xabc;
    uVar16 = *(ushort *)(iVar12 + 0xa24 + DAT_005912a4);
    if (((uVar16 & 2) == 0) || ((uVar16 & 0x80) == 0)) {
      *(undefined2 *)(local_118 + 0xc8fc) = 0;
      *(undefined2 *)(local_118 + 0xc8fa) = 1;
    }
    else {
      *(short *)(local_118 + 0xc8fc) = *(short *)(iVar12 + 0xa00 + DAT_005912a4) + -1;
      *(undefined2 *)(local_118 + 0xc8fa) = 0;
    }
    sVar9 = 0;
    iVar12 = 0;
    do {
      if (*(ushort *)(DAT_005912c4 + 0x10 + iVar12) < 0x8000) {
        *(undefined2 *)(DAT_005912c4 + 0x10 + iVar12) = 0xffff;
      }
      sVar9 = sVar9 + 1;
      iVar12 = iVar12 + 0x22;
    } while (sVar9 < 0x40);
    *(undefined4 *)(local_118 + 0xc8e4) = 0;
    *(undefined2 *)(local_118 + 0xc8d4) = 0;
    *(undefined4 *)(local_118 + 0xc8f0) = 0;
    *(undefined4 *)(local_118 + 0xc8e8) = 0;
    *(undefined1 *)(local_118 + 0xb9) = 0;
    *(undefined4 *)(local_118 + 0x5c) = 0;
    *(undefined4 *)(local_118 + 0xb0) = 0;
    DAT_00596d25 = 1;
    DAT_00596d26 = 1;
    DAT_00596d23 = 1;
    DAT_00596d20 = 1;
    DAT_00596d21 = 1;
    DAT_00596d22 = 1;
    DAT_00596d29 = 1;
    DAT_00596d2a = 1;
    DAT_00596d2b = 1;
    DAT_00596d2d = 1;
    DAT_00596d2c = 1;
    DAT_007354b4 = 0;
    DAT_00597a0e = 0;
    *(undefined2 *)(local_118 + 0x70) = 0xffff;
    sVar9 = FUN_004683b0(0x1e);
    DAT_007353f4 = sVar9 + 0x1e;
    FUN_0041ad50(0,1);
    FUN_0046d4b0();
    if (*(short *)(DAT_005912b0 + 0xbc + *(short *)(local_118 + 0x74) * 0x1fc) < 0) {
      FUN_0046ede0();
    }
    FUN_004cda50();
    FUN_00477c10(DAT_00596d10);
    FUN_0046bbf0();
    FUN_004b6b90(DAT_00596d10 + 0x34);
    FUN_004b6990(PTR_DAT_00575acc);
    FUN_00477c70(DAT_00596d10);
    FUN_00478d70(DAT_00596d10,DAT_00596d10 + 0x34);
    FUN_0047e430(1);
    if ((local_120._0_2_ == -1) && ((short)local_150 == -1)) {
      FUN_0041af90((int)*(short *)(local_118 + 0x74),1);
    }
    else {
      FUN_00448910();
      sVar9 = 0;
      iVar15 = 0;
      iVar12 = 0;
      do {
        if (((*(char *)(DAT_005914b8 + iVar15) != '\0') &&
            (*(short *)(DAT_005914b4 + 0x10 + iVar12) == -6)) &&
           (0 < *(short *)(DAT_005914b4 + 6 + iVar12))) {
          if (*(short *)(DAT_005914b4 + 0xc + iVar12) == 1) {
            *(undefined2 *)(DAT_005914b4 + 0x4b + iVar12) = 0xffff;
            *(undefined2 *)(DAT_005914b4 + 0x2c + iVar12) = 0;
          }
          else {
            *(undefined2 *)(DAT_005914b4 + 0x4b + iVar12) = 0x7fff;
            *(undefined2 *)(DAT_005914b4 + 0x2c + iVar12) =
                 *(undefined2 *)(DAT_005914b4 + 6 + iVar12);
            if ((*(short *)(DAT_005914b4 + 0xc + iVar12) == 0) &&
               (sVar10 = *(short *)(DAT_005912cc + 2 + *(short *)(DAT_005914b4 + 8 + iVar12) * 0x4a)
               , sVar10 != -1)) {
              if ((local_120._0_2_ == -1) ||
                 (uVar16 = *(ushort *)(DAT_005912d0 + 0x22 + sVar10 * 0x88), (uVar16 & 0x20) != 0))
              {
                if (((short)local_150 != -1) &&
                   (((*(ushort *)(DAT_005912d0 + 0x22 + sVar10 * 0x88) & 0x80) != 0 ||
                    (sVar10 = FUN_004683b0(4), sVar10 == 0)))) {
                  *(undefined2 *)(DAT_005914b4 + 0x4b + iVar12) = 0;
                  *(undefined2 *)(DAT_005914b4 + 0x2c + iVar12) = 0;
                }
              }
              else if (((uVar16 & 0x40) != 0) || (sVar10 = FUN_004683b0(2), sVar10 == 0)) {
                *(undefined2 *)(DAT_005914b4 + 0x4b + iVar12) = 0;
                *(undefined2 *)(DAT_005914b4 + 0x2c + iVar12) = 0;
              }
            }
          }
        }
        if (*(short *)(DAT_005914b4 + 0x65 + iVar12) == -1) {
          *(undefined2 *)(DAT_005914b4 + 0x69 + iVar12) = 0x7fff;
        }
        sVar9 = sVar9 + 1;
        iVar15 = iVar15 + 0x14;
        iVar12 = iVar12 + 0x8e6;
      } while (sVar9 < 0x10);
      FUN_0041af90((int)*(short *)(local_118 + 0x74),0);
      FUN_0041d6e0((int)*(short *)(local_118 + 0x74));
      if (local_120._0_2_ == -1) {
        local_25c = local_150;
      }
      else {
        local_25c = local_120;
      }
      iVar12 = (int)(short)local_25c;
      sVar9 = 0;
      local_158 = 0;
      local_154 = 0;
      do {
        if ((((*(char *)(DAT_005914b8 + local_158) != '\0') &&
             (*(short *)(DAT_005914b4 + 0x10 + local_154) == -6)) &&
            (0 < *(short *)(DAT_005914b4 + 6 + local_154))) &&
           ((*(short *)(DAT_005914b4 + 0xc + local_154) == 0 &&
            (*(short *)(DAT_005914b4 + 0x4b + local_154) == -1)))) {
          sVar10 = 1;
          iVar15 = 0xc948;
          do {
            if ((*(char *)(DAT_005912a0 + 0xb8 + iVar15) != '\0') &&
               (sVar9 == *(short *)(DAT_005912a0 + 0xc8d2 + iVar15))) {
              *(undefined4 *)(DAT_005912a0 + 0x20 + iVar15) = 0;
              *(undefined4 *)(DAT_005912a0 + 0x24 + iVar15) = 0;
              *(undefined4 *)(DAT_005912a0 + 0x48 + iVar15) = 0;
              *(undefined2 *)(DAT_005912a0 + 0x96 + iVar15) = 0xffff;
              FUN_004159e0(DAT_005912a0 + iVar15,(int)(short)local_25c);
              *(float *)(DAT_005912a0 + 0x18 + iVar15) =
                   (float)(int)*(short *)(iVar12 * 0x498 + 4 + DAT_005912a8);
              local_14 = (int)*(short *)(iVar12 * 0x498 + 6 + DAT_005912a8);
              *(float *)(DAT_005912a0 + 0x1c + iVar15) = (float)local_14;
              *(undefined4 *)(DAT_005912a0 + 0x44 + iVar15) = *(undefined4 *)(local_118 + 0x44);
              sVar11 = FUN_004683b0(0x32);
              local_14 = sVar11 + 100;
              *(float *)(DAT_005912a0 + 0x4c + iVar15) = (float)local_14;
            }
            sVar10 = sVar10 + 1;
            iVar15 = iVar15 + 0xc948;
          } while (sVar10 < 0x40);
        }
        sVar9 = sVar9 + 1;
        local_158 = local_158 + 0x14;
        local_154 = local_154 + 0x8e6;
      } while (sVar9 < 0x10);
    }
    FUN_00432470();
    *(undefined2 *)(local_118 + 0x6c) = 0xffff;
    FUN_004a8080();
    FUN_00426dd0();
    if ((local_120._0_2_ != -1) || ((short)local_150 != -1)) {
      if (local_120._0_2_ != -1) {
        local_150 = local_120;
      }
      iVar15 = (int)(short)local_150;
      sVar9 = 1;
      iVar12 = 0xc948;
      do {
        if ((*(char *)(DAT_005912a0 + 0xb8 + iVar12) != '\0') &&
           (*(short *)(DAT_005912a0 + 0x9a + iVar12) == 0)) {
          FUN_004159e0(DAT_005912a0 + iVar12,(int)(short)local_150);
          *(float *)(DAT_005912a0 + 0x18 + iVar12) =
               (float)(int)*(short *)(iVar15 * 0x498 + 4 + DAT_005912a8);
          local_14 = (int)*(short *)(iVar15 * 0x498 + 6 + DAT_005912a8);
          *(float *)(DAT_005912a0 + 0x1c + iVar12) = (float)local_14;
          *(undefined4 *)(DAT_005912a0 + 0x44 + iVar12) = *(undefined4 *)(local_118 + 0x44);
          sVar10 = FUN_004683b0(0x14);
          local_14 = sVar10 + 0xf;
          *(float *)(DAT_005912a0 + 0x4c + iVar12) = (float)local_14;
        }
        sVar9 = sVar9 + 1;
        iVar12 = iVar12 + 0xc948;
      } while (sVar9 < 0x40);
    }
    sVar9 = 0;
    iVar12 = 0;
    do {
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar12) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar12) = 0;
      iVar15 = (short)(sVar9 + 1) * 0x498;
      iVar12 = iVar12 + 0x24c0;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15) = 0;
      iVar15 = (short)(sVar9 + 2) * 0x498;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15) = 0;
      iVar15 = (short)(sVar9 + 3) * 0x498;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15) = 0;
      iVar15 = DAT_005912a8;
      iVar18 = (short)(sVar9 + 4) * 0x498;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar18) = 0;
      *(undefined2 *)(iVar15 + 0x478 + iVar18) = 0;
      iVar15 = (short)(sVar9 + 5) * 0x498;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15) = 0;
      iVar15 = (short)(sVar9 + 6) * 0x498;
      sVar10 = sVar9 + 7;
      sVar9 = sVar9 + 8;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) = 0;
      iVar18 = sVar10 * 0x498;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x476 + iVar18) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x478 + iVar18) = 0;
    } while (sVar9 < 0x800);
    if (local_120._0_2_ != -1) {
      iVar12 = local_120._0_2_ * 0x498;
      *(short *)(iVar12 + 0x476 + DAT_005912a8) = *(short *)(iVar12 + 0x474 + DAT_005912a8) + -1;
      *(undefined2 *)(iVar12 + 0x478 + DAT_005912a8) =
           *(undefined2 *)(iVar12 + 0x476 + DAT_005912a8);
      local_14 = -(int)*(short *)(iVar12 + 0x470 + DAT_005912a8);
      *(float *)(iVar12 + 0x490 + DAT_005912a8) = (float)local_14;
    }
    FUN_00419210();
    FUN_00432470();
    FUN_00419210();
    FUN_0046a870();
    FUN_0045d0a0(1);
    FUN_0046ab60();
    DAT_00597992 = 0xfff1;
    FUN_0046e850();
    return;
  }
  iVar12 = sVar9 * 0x498;
  fVar2 = *(float *)(local_118 + 0x18) - (float)(int)*(short *)(iVar12 + 4 + DAT_005912a8);
  fVar3 = fVar2 - (float)(int)ROUND(fVar2);
  if ((int)fVar2 < 0) {
    uVar16 = (ushort)(0 < (int)fVar3);
  }
  else {
    uVar16 = -(ushort)(0x80000000 < (uint)fVar3);
  }
  uVar13 = (uint)(short)((short)(int)ROUND(fVar2) + uVar16);
  local_158 = (int)uVar13 >> 0x1f;
  local_158 = (uVar13 ^ local_158) - local_158;
  local_120 = *(float *)(local_118 + 0x1c) - (float)(int)*(short *)(iVar12 + 6 + DAT_005912a8);
  local_14 = (int)ROUND(local_120);
  local_11c = local_120 - (float)local_14;
  if ((int)local_120 < 0) {
    uVar16 = (ushort)(0 < (int)local_11c);
  }
  else {
    uVar16 = -(ushort)(0x80000000 < (uint)local_11c);
  }
  uVar16 = (short)local_14 + uVar16;
  uVar5 = (short)uVar16 >> 0xf;
  sVar10 = *(short *)(iVar12 + 0xc + DAT_005912a8);
  bVar6 = false;
  if (((sVar10 <= (short)(&DAT_00733bc8)[*(short *)(local_118 + 0x74)]) || (sVar10 == -0x7fff)) &&
     (sVar10 != 0x7fff)) {
    bVar6 = true;
  }
  if (*(char *)(iVar12 + 0x46 + DAT_005912a8) != '\0') {
    bVar6 = true;
  }
  if (0x2ed < DAT_00597a0e) {
    bVar6 = true;
  }
  DAT_00597a10 = sVar9;
  if ((*(short *)(iVar12 + 10 + DAT_005912a8) != -1) &&
     (iVar12 = *(short *)(iVar12 + 10 + DAT_005912a8) * 0x88,
     cVar8 = FUN_0046cd80(*(undefined4 *)(iVar12 + 0x68 + DAT_005912d0),
                          *(undefined4 *)(iVar12 + 0x6c + DAT_005912d0)), cVar8 == '\0')) {
    bVar6 = false;
  }
  if (!bVar6) {
    sVar9 = 0;
    iVar15 = 0;
    iVar12 = 0;
    do {
      if (*(char *)(DAT_005914b8 + iVar12) != '\0') {
        if (*(short *)(DAT_005912a0 + 0x6c) == *(short *)(DAT_005914b4 + iVar15)) {
          bVar6 = true;
        }
        if (*(short *)(DAT_005912a0 + 0x6c) == *(short *)(DAT_005914b4 + 4 + iVar15)) {
          bVar6 = true;
        }
      }
      sVar9 = sVar9 + 1;
      iVar12 = iVar12 + 0x14;
      iVar15 = iVar15 + 0x8e6;
    } while (sVar9 < 0x10);
  }
  if (((!bVar6) && (sVar9 = *(short *)(DAT_005912a8 + 10 + DAT_00597a10 * 0x498), sVar9 != -1)) &&
     (cVar8 = FUN_0046e860((int)sVar9,1), cVar8 != '\0')) {
    bVar6 = true;
  }
  if (!bVar6) {
    FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
    if ((*(ushort *)(DAT_00597a10 * 0x498 + 0x34 + DAT_005912a8) & 0x1000) == 0) {
      if ((*(uint *)(DAT_00597a10 * 0x498 + 0x30 + DAT_005912a8) & 0x10) == 0) {
        FUN_004b8ca0(local_114,0x7d2,0x53);
      }
      else {
        FUN_004b8ca0(local_114,0x7d2,0x52);
      }
    }
    else {
      FUN_004b8ca0(local_114,0x7d2,0x51);
    }
    FUN_0047e2d0(local_114,0xfa,0,0xc,&DAT_00733b44,0,0);
    DAT_00597a0e = 0xffff;
    DAT_00597a10 = 0xffff;
    return;
  }
  if (((short)local_158 < 0xfa) && ((short)((uVar16 ^ uVar5) - uVar5) < 0xfa)) {
    DAT_00597a0e = 0x2ed;
    return;
  }
  DAT_00597a0e = 0;
  FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
  local_114[0] = DAT_0056c5dc;
  if ((*(ushort *)(DAT_00597a10 * 0x498 + 0x34 + DAT_005912a8) & 0x1000) == 0) {
    if ((*(uint *)(DAT_00597a10 * 0x498 + 0x30 + DAT_005912a8) & 0x10) == 0) {
      sVar9 = FUN_004683b0(3);
      if (sVar9 == 0) {
        FUN_004d6030(local_114,*(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8 + 0x48,0x1f);
        FUN_0046d250(local_114);
        FUN_004d6070(local_114,&DAT_0056c5e0);
        FUN_004cd1a0(local_114,0x7d2,0x4e);
        goto LAB_00459547;
      }
      uVar19 = 0x4f;
    }
    else {
      sVar9 = FUN_004683b0(3);
      if (sVar9 == 0) {
        FUN_004d6030(local_114,*(short *)(DAT_005912a0 + 0x6c) * 0x498 + DAT_005912a8 + 0x48,0x1f);
        FUN_0046d250(local_114);
        FUN_004d6070(local_114,&DAT_0056c5e0);
        FUN_004cd1a0(local_114,0x7d2,0x4c);
        goto LAB_00459547;
      }
      uVar19 = 0x4d;
    }
    FUN_004cd1a0(local_114,0x7d2,uVar19);
  }
  else {
    sVar9 = FUN_004683b0(2);
    FUN_004cd1a0(local_114,0x7d2,(int)(short)(sVar9 + 0x4a));
  }
LAB_00459547:
  sVar9 = FUN_004683b0(2);
  if (sVar9 == 0) {
    FUN_004d6030(local_258,&DAT_00599acc,0x40);
    FUN_0046d250(local_258);
    FUN_004d6070(local_114,&DAT_0056c6a0);
    FUN_004d6070(local_114,local_258);
  }
  FUN_004d6070(local_114,&DAT_0056c6a4);
  FUN_004cd1a0(local_114,0x7d2,0x50);
  FUN_0046d380(local_114);
  FUN_0047e2d0(local_114,0xfa,0,0xc,&DAT_00733b44,0,0);
  return;
}

