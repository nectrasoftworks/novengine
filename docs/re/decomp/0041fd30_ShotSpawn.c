/* shot spawn / exit points auto-export 0041fd30 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0041fd30(short param_1,short param_2,short param_3,char param_4)

{
  float fVar1;
  float fVar2;
  undefined1 uVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  byte bVar11;
  undefined2 uVar8;
  int iVar9;
  uint uVar10;
  int iVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  float10 fVar16;
  undefined4 uVar17;
  undefined1 *puVar18;
  int local_3c;
  char local_36;
  short local_30;
  int local_2c;
  short local_28;
  
  if ((param_3 < 0) || (0xff < param_3)) {
    return -1;
  }
  iVar9 = param_3 * 200;
  sVar7 = *(short *)(iVar9 + 10 + DAT_005912b4);
  if ((sVar7 < 0) || (0xff < sVar7)) {
    return -1;
  }
  iVar13 = 0;
  local_2c = -1;
  iVar12 = 0;
  do {
    fVar1 = *(float *)(DAT_005914b0 + 0x14 + iVar12);
    iVar15 = iVar13;
    if ((byte)(fVar1 < _DAT_00575210 |
              (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575210)) << 10) >> 8)) == 1) break;
    iVar13 = iVar13 + 1;
    iVar12 = iVar12 + 0x48;
    iVar15 = local_2c;
  } while ((short)iVar13 < 0x80);
  local_2c = iVar15;
  if ((short)local_2c == -1) {
    return -1;
  }
  sVar7 = 0;
  local_30 = 0;
  if (((param_1 < 0) || (0x3f < param_1)) || (param_4 != '\0')) {
    local_3c = (short)local_2c * 0x48;
    *(undefined4 *)(local_3c + 4 + DAT_005914b0) = 0;
    *(undefined4 *)(local_3c + 8 + DAT_005914b0) = 0;
    *(undefined4 *)(local_3c + 0xc + DAT_005914b0) = 0;
    *(undefined4 *)(local_3c + 0x10 + DAT_005914b0) = 0;
    local_28 = 0;
  }
  else {
    iVar12 = (int)(short)local_2c;
    iVar13 = param_1 * 0xc948;
    local_3c = iVar12 * 0x48;
    *(undefined4 *)(local_3c + 4 + DAT_005914b0) = *(undefined4 *)(iVar13 + 0x18 + DAT_005912a0);
    *(undefined4 *)(local_3c + 8 + DAT_005914b0) = *(undefined4 *)(iVar13 + 0x1c + DAT_005912a0);
    *(undefined4 *)(local_3c + 0xc + DAT_005914b0) = *(undefined4 *)(iVar13 + 0x20 + DAT_005912a0);
    *(undefined4 *)(local_3c + 0x10 + DAT_005914b0) = *(undefined4 *)(iVar13 + 0x24 + DAT_005912a0);
    fVar1 = *(float *)(iVar13 + 0x44 + DAT_005912a0);
    fVar2 = fVar1 - (float)(int)ROUND(fVar1);
    if ((int)fVar1 < 0) {
      uVar5 = (ushort)(0 < (int)fVar2);
    }
    else {
      uVar5 = -(ushort)(0x80000000 < (uint)fVar2);
    }
    local_28 = (short)(int)ROUND(fVar1) + uVar5;
    local_36 = '\0';
    sVar6 = *(short *)(iVar9 + 6 + DAT_005912b4);
    if ((sVar6 == 4) || ((ushort)(sVar6 - 7U) < 2)) {
      if (param_2 == -1) {
        if (sVar6 == 7) {
          fVar2 = fVar1 - (float)(int)ROUND(fVar1);
          if ((int)fVar1 < 0) {
            uVar5 = (ushort)(0 < (int)fVar2);
          }
          else {
            uVar5 = -(ushort)(0x80000000 < (uint)fVar2);
          }
          local_28 = (short)(int)ROUND(fVar1) + uVar5;
        }
      }
      else {
        local_28 = FUN_0043b670(DAT_005912a0 + iVar13 + 0x18,param_2 * 0xc948 + DAT_005912a0 + 0x18)
        ;
        local_36 = '\x01';
      }
    }
    if (param_1 == 0) {
      sVar6 = *(short *)(iVar9 + 6 + DAT_005912b4);
      if (((sVar6 != 4) && (sVar6 != 7)) && (sVar6 != 8)) {
        *(undefined4 *)(iVar12 * 0x48 + 0xc + DAT_005914b0) = *(undefined4 *)(DAT_005912a0 + 0x20);
        *(undefined4 *)(iVar12 * 0x48 + 0x10 + DAT_005914b0) = *(undefined4 *)(DAT_005912a0 + 0x24);
      }
      if (*(short *)(iVar9 + 6 + DAT_005912b4) == 5) {
        iVar12 = iVar12 * 0x48;
        *(float *)(iVar12 + 0xc + DAT_005914b0) =
             *(float *)(iVar12 + 0xc + DAT_005914b0) * (float)_DAT_005752a0;
        *(float *)(iVar12 + 0x10 + DAT_005914b0) =
             *(float *)(iVar12 + 0x10 + DAT_005914b0) * (float)_DAT_005752a0;
      }
    }
  }
  iVar12 = DAT_005914b0;
  iVar15 = (int)(short)local_2c;
  iVar13 = iVar15 * 0x48;
  *(short *)(iVar13 + 0x28 + DAT_005914b0) = param_3;
  *(short *)(iVar13 + 0x2c + iVar12) = param_1;
  *(short *)(iVar13 + 0x2a + iVar12) = param_2;
  uVar3 = FUN_0046c2f0((int)param_3);
  *(undefined1 *)(iVar13 + 0x44 + DAT_005914b0) = uVar3;
  iVar12 = DAT_005914b0;
  *(float *)(iVar13 + 0x14 + DAT_005914b0) = (float)(int)*(short *)(DAT_005912b4 + iVar9);
  *(undefined2 *)(iVar13 + 0x36 + iVar12) = 0;
  *(undefined4 *)(iVar13 + 0x24 + iVar12) = 0;
  if ((((*(char *)(iVar13 + 0x44 + iVar12) == '\0') && (0 < param_1)) && (param_1 < 0x40)) &&
     (param_2 != -1)) {
    cVar4 = FUN_004687b0(DAT_005912a0 + param_2 * 0xc948);
    if ((cVar4 == '\0') &&
       (cVar4 = FUN_004124f0(param_1 * 0xc948 + DAT_005912a0,DAT_005912a0 + param_2 * 0xc948),
       cVar4 != '\0')) {
      *(undefined1 *)(local_3c + 0x44 + DAT_005914b0) = 1;
    }
  }
  if (((-1 < param_1) && (param_1 < 0x40)) && (param_4 == '\0')) {
    sVar6 = *(short *)(iVar9 + 6 + DAT_005912b4);
    if ((sVar6 == 4) || (sVar6 == 9)) {
      sVar6 = *(short *)(DAT_005912a4 + 0xa10 +
                        *(short *)(DAT_005912a0 + 0x76 + param_1 * 0xc948) * 0xabc);
      if (sVar6 < 1) {
        sVar6 = FUN_004683b0(100);
        *(short *)(local_3c + 0x42 + DAT_005914b0) = sVar6 + 1;
      }
      else {
        sVar6 = FUN_004683b0((int)sVar6);
        *(short *)(local_3c + 0x42 + DAT_005914b0) = sVar6 + 1;
      }
    }
    else {
      *(undefined2 *)(local_3c + 0x42 + DAT_005914b0) = 0xffff;
    }
  }
  if ((*(ushort *)(iVar9 + 0x20 + DAT_005912b4) & 4) == 0) {
    uVar8 = FUN_004683b0(0x24);
    *(undefined2 *)(local_3c + 0x34 + DAT_005914b0) = uVar8;
  }
  else {
    *(undefined2 *)(local_3c + 0x34 + DAT_005914b0) = 0;
  }
  iVar12 = DAT_005914b0;
  *(undefined4 *)(iVar13 + 0x1c + DAT_005914b0) = 0;
  *(undefined2 *)(iVar13 + 0x32 + iVar12) = 0;
  if (*(short *)(iVar9 + 0x1a + DAT_005912b4) < 1) {
    *(undefined4 *)(local_3c + 0x18 + DAT_005914b0) = 0xbf800000;
  }
  else {
    *(undefined4 *)(local_3c + 0x18 + iVar12) = 0;
  }
  if (((0 < param_1) && (param_1 < 0x40)) &&
     (cVar4 = FUN_004115a0(param_1 * 0xc948 + DAT_005912a0), cVar4 != '\0')) {
    *(undefined1 *)(local_3c + 0x44 + DAT_005914b0) = 1;
  }
  if ((param_1 < 0) || (0x3f < param_1)) {
    *(undefined2 *)(local_3c + 0x2e + DAT_005914b0) = *(undefined2 *)(DAT_005912a0 + 0x74);
  }
  else {
    *(undefined2 *)(local_3c + 0x2e + DAT_005914b0) =
         *(undefined2 *)(DAT_005912a0 + 0x74 + param_1 * 0xc948);
  }
  *(float *)(iVar13 + 0x20 + DAT_005914b0) = (float)(int)local_28;
  *(undefined2 *)(iVar13 + 0x30 + DAT_005914b0) = 0;
  if ((*(short *)(iVar9 + 6 + DAT_005912b4) == 1) &&
     ((*(ushort *)(iVar9 + 0x26 + DAT_005912b4) & 8) != 0)) {
    if (_DAT_00735448 <= _DAT_00575260) {
      sVar6 = 100;
    }
    else {
      fVar16 = (float10)_DAT_00575288 / (float10)_DAT_00735448;
      fVar1 = (float)(fVar16 - (float10)(int)ROUND(fVar16));
      sVar6 = (short)(int)ROUND(fVar16);
      if ((int)(float)fVar16 < 0) {
        sVar6 = sVar6 + (ushort)(0 < (int)fVar1);
      }
      else {
        sVar6 = sVar6 - (ushort)(0x80000000 < (uint)fVar1);
      }
    }
    if (sVar6 < 1) {
      sVar6 = 1;
    }
    sVar6 = FUN_004683b0((int)sVar6);
    if (sVar6 + 1 <= (int)*(short *)(DAT_005912b0 + 0x96 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc))
    {
      *(undefined2 *)(local_3c + 0x30 + DAT_005914b0) = 999;
    }
  }
  sVar6 = *(short *)(iVar9 + 0x6e + DAT_005912b4);
  if (sVar6 < 1) {
    *(undefined2 *)(local_3c + 0x40 + DAT_005914b0) = 0;
  }
  else {
    *(short *)(local_3c + 0x40 + DAT_005914b0) = sVar6;
  }
  if (((-1 < param_1) && (param_1 < 0x40)) && (param_4 == '\0')) {
    if (param_2 == -1) {
      iVar12 = param_1 * 0xc948;
      sVar6 = FUN_0046c320(DAT_005912a0 + iVar12,DAT_005914b0 + local_3c + 4,(int)param_3,0);
    }
    else {
      iVar12 = param_1 * 0xc948;
      sVar6 = FUN_0046c320(DAT_005912a0 + iVar12,DAT_005914b0 + local_3c + 4,(int)param_3,
                           param_2 * 0xc948 + DAT_005912a0 + 0x18);
    }
    local_30 = sVar7;
    if (((*(short *)(iVar9 + 0xc + DAT_005912b4) < 0) && (sVar6 != -1)) &&
       ((sVar7 = *(short *)(iVar9 + 0x6c + DAT_005912b4), -1 < sVar7 && (sVar7 < 4)))) {
      sVar7 = *(short *)(DAT_005912a4 + 0xa42 + *(short *)(iVar12 + 0x76 + DAT_005912a0) * 0xabc +
                        (sVar7 * 4 + (int)sVar6) * 4);
      if (sVar7 < 0) {
        local_30 = -1;
      }
      else if (0 < sVar7) {
        local_30 = 1;
      }
    }
    if (local_36 != '\0') {
      sVar7 = FUN_0043b740(DAT_005912a0 + iVar12,param_2 * 0xc948 + DAT_005912a0,(int)param_3,
                           DAT_005914b0 + iVar13 + 4);
      *(float *)(iVar13 + 0x20 + DAT_005914b0) = (float)(int)sVar7;
    }
  }
  iVar12 = *(short *)(local_3c + 0x28 + DAT_005914b0) * 200;
  sVar7 = *(short *)(iVar12 + 0xc + DAT_005912b4);
  if ((0 < sVar7) && (*(short *)(iVar12 + 6 + DAT_005912b4) != 5)) {
    sVar7 = FUN_004683b0((int)(short)(sVar7 * 2));
    iVar12 = DAT_005914b0;
    *(float *)(iVar13 + 0x20 + DAT_005914b0) =
         (float)((int)sVar7 -
                (int)*(short *)(DAT_005912b4 + 0xc + *(short *)(iVar13 + 0x28 + DAT_005914b0) * 200)
                ) + *(float *)(iVar13 + 0x20 + DAT_005914b0);
    fVar1 = *(float *)(iVar13 + 0x20 + iVar12);
    if ((byte)(fVar1 < _DAT_005751fc |
              (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_005751fc)) << 10) >> 8)) == 1) {
      *(float *)(local_3c + 0x20 + DAT_005914b0) =
           *(float *)(local_3c + 0x20 + DAT_005914b0) + _DAT_005752a8;
    }
    if (_DAT_005752a8 <= *(float *)(local_3c + 0x20 + DAT_005914b0)) {
      *(float *)(local_3c + 0x20 + DAT_005914b0) =
           *(float *)(local_3c + 0x20 + DAT_005914b0) - _DAT_005752a8;
    }
  }
  iVar12 = *(short *)(local_3c + 0x28 + DAT_005914b0) * 200;
  sVar7 = *(short *)(iVar12 + 6 + DAT_005912b4);
  if (((sVar7 != 5) && (sVar7 != 6)) || (0 < param_1)) {
    if (((param_1 < 0) || (0x3f < param_1)) || (local_30 == 0)) {
      fVar1 = *(float *)(iVar13 + 0x20 + DAT_005914b0);
      fVar2 = fVar1 - (float)(int)ROUND(fVar1);
      if ((int)fVar1 < 0) {
        uVar5 = (ushort)(0 < (int)fVar2);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)fVar2);
      }
      FUN_0043b4a0((int)(short)((short)(int)ROUND(fVar1) + uVar5),
                   *(undefined4 *)(iVar9 + 0x2c + DAT_005912b4),DAT_005914b0 + iVar13 + 0xc);
    }
    else {
      if (local_30 == 1) {
        uVar10 = (uint)*(short *)(iVar12 + 0xc + DAT_005912b4);
        uVar14 = (int)uVar10 >> 0x1f;
        fVar1 = (float)(int)((uVar10 ^ uVar14) - uVar14) +
                *(float *)(DAT_005912a0 + 0x44 + param_1 * 0xc948);
      }
      else {
        uVar10 = (uint)*(short *)(iVar12 + 0xc + DAT_005912b4);
        uVar14 = (int)uVar10 >> 0x1f;
        fVar1 = *(float *)(DAT_005912a0 + 0x44 + param_1 * 0xc948) -
                (float)(int)((uVar10 ^ uVar14) - uVar14);
      }
      bVar11 = fVar1 < (float)_DAT_00575260 |
               (byte)((ushort)((ushort)(NAN(fVar1) || NAN((float)_DAT_00575260)) << 10) >> 8);
      while (bVar11 == 1) {
        fVar1 = fVar1 + (float)_DAT_005752b0;
        bVar11 = fVar1 < (float)_DAT_00575260 |
                 (byte)((ushort)((ushort)(NAN(fVar1) || NAN((float)_DAT_00575260)) << 10) >> 8);
      }
      if ((float)_DAT_005752b0 <= fVar1) {
        do {
          fVar1 = fVar1 - (float)_DAT_005752b0;
        } while ((float)_DAT_005752b0 <= fVar1);
      }
      fVar2 = fVar1 - (float)(int)ROUND(fVar1);
      if ((int)fVar1 < 0) {
        uVar5 = (ushort)(0 < (int)fVar2);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)fVar2);
      }
      FUN_0043b4a0((int)(short)((short)(int)ROUND(fVar1) + uVar5),
                   *(undefined4 *)(iVar9 + 0x2c + DAT_005912b4),DAT_005914b0 + local_3c + 0xc);
    }
  }
  iVar12 = *(short *)(local_3c + 0x28 + DAT_005914b0) * 200;
  sVar7 = *(short *)(iVar12 + 0xc + DAT_005912b4);
  if ((0 < sVar7) && (*(short *)(iVar12 + 6 + DAT_005912b4) == 5)) {
    sVar7 = FUN_004683b0((int)(short)(sVar7 * 2));
    iVar12 = DAT_005914b0;
    *(float *)(iVar13 + 0x20 + DAT_005914b0) =
         (float)((int)sVar7 -
                (int)*(short *)(DAT_005912b4 + 0xc + *(short *)(iVar13 + 0x28 + DAT_005914b0) * 200)
                ) + *(float *)(iVar13 + 0x20 + DAT_005914b0);
    fVar1 = *(float *)(iVar13 + 0x20 + iVar12);
    if ((byte)(fVar1 < _DAT_005751fc |
              (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_005751fc)) << 10) >> 8)) == 1) {
      *(float *)(local_3c + 0x20 + DAT_005914b0) =
           *(float *)(local_3c + 0x20 + DAT_005914b0) + _DAT_005752a8;
    }
    if (_DAT_005752a8 <= *(float *)(local_3c + 0x20 + DAT_005914b0)) {
      *(float *)(local_3c + 0x20 + DAT_005914b0) =
           *(float *)(local_3c + 0x20 + DAT_005914b0) - _DAT_005752a8;
    }
  }
  if ((((*(short *)(DAT_005912b4 + 8 + *(short *)(local_3c + 0x28 + DAT_005914b0) * 200) == -999) &&
       (-1 < param_1)) && (param_1 < 0x40)) && (param_4 == '\0')) {
    *(undefined4 *)(param_1 * 0xc948 + 0x54 + DAT_005912a0) = 0;
    *(undefined4 *)(param_1 * 0xc948 + 0x58 + DAT_005912a0) = 0;
    DAT_00596d26 = 1;
  }
  sVar7 = 0;
  do {
    iVar12 = (int)sVar7;
    sVar6 = *(short *)(DAT_005912b4 + 0xba +
                      (*(short *)(local_3c + 0x28 + DAT_005914b0) * 100 + iVar12) * 2);
    if (sVar6 < 1) {
      *(undefined2 *)(iVar15 * 0x48 + DAT_005914b0 + 0x38 + iVar12 * 2) = 0;
    }
    else {
      uVar8 = FUN_004683b0((int)(short)(sVar6 + 1));
      *(undefined2 *)(iVar15 * 0x48 + DAT_005914b0 + 0x38 + iVar12 * 2) = uVar8;
    }
    sVar7 = sVar7 + 1;
  } while (sVar7 < 4);
  sVar7 = *(short *)(iVar9 + 6 + DAT_005912b4);
  if (sVar7 == 1) {
    FUN_0046cc60(*(undefined4 *)(DAT_005914b0 + local_3c),DAT_00596ce8);
  }
  else if (sVar7 == 9) {
    FUN_0046cc60(*(undefined4 *)(DAT_005914b0 + local_3c),DAT_00596cec);
  }
  else if (sVar7 == 4) {
    if ((param_1 < 0) || (0x3f < param_1)) {
      FUN_0046cc60(*(undefined4 *)(DAT_005914b0 + local_3c),DAT_00596ce4);
    }
    else if ((*(ushort *)
               (DAT_005912a4 + 0x9ec + *(short *)(DAT_005912a0 + 0x76 + param_1 * 0xc948) * 0xabc) &
             0x40) == 0) {
      FUN_0046cc60(*(undefined4 *)(DAT_005914b0 + local_3c),DAT_00596ce4);
    }
    else {
      FUN_0046cc60(*(undefined4 *)(DAT_005914b0 + local_3c),DAT_00596d08);
    }
  }
  else {
    FUN_0046cc60(*(undefined4 *)(DAT_005914b0 + local_3c),DAT_00596ce4);
  }
  if (*(short *)(iVar9 + 6 + DAT_005912b4) == 9) {
    puVar18 = &LAB_00438630;
    uVar17 = *(undefined4 *)(DAT_005914b0 + local_3c);
  }
  else {
    puVar18 = (undefined1 *)0x0;
    uVar17 = *(undefined4 *)(DAT_005914b0 + local_3c);
  }
  FUN_00475940(uVar17,puVar18);
  FUN_00475f70(*(undefined4 *)(DAT_005914b0 + iVar13),
               (&DAT_00596800)
               [*(short *)(DAT_005912b4 + 10 + *(short *)(iVar13 + 0x28 + DAT_005914b0) * 200)]);
  return local_2c;
}

