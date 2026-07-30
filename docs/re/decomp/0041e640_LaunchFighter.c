/* fighter-bay launch auto-export 0041e640 */
/* DO NOT paste into novengine */

undefined4 FUN_0041e640(int param_1,short param_2)

{
  float fVar1;
  float fVar2;
  ushort uVar3;
  bool bVar4;
  undefined1 uVar5;
  short sVar6;
  undefined2 uVar7;
  short sVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  float10 fVar13;
  int local_30;
  
  if ((param_2 < 0) || (0x100 < param_2)) {
    return 0;
  }
  sVar6 = FUN_004254b0((int)*(short *)(param_1 + 0x74),8);
  if (sVar6 == -1) {
    return 0;
  }
  iVar9 = (int)sVar6;
  iVar11 = iVar9 * 0xc948;
  *(undefined1 *)(iVar11 + 0xb8 + DAT_005912a0) = 1;
  *(undefined2 *)(iVar11 + 0x74 + DAT_005912a0) = *(undefined2 *)(param_1 + 0x74);
  *(undefined4 *)(iVar11 + 0x18 + DAT_005912a0) = *(undefined4 *)(param_1 + 0x18);
  *(undefined4 *)(iVar11 + 0x1c + DAT_005912a0) = *(undefined4 *)(param_1 + 0x1c);
  *(undefined4 *)(iVar11 + 0x20 + DAT_005912a0) = *(undefined4 *)(param_1 + 0x20);
  *(undefined4 *)(iVar11 + 0x24 + DAT_005912a0) = *(undefined4 *)(param_1 + 0x24);
  *(undefined4 *)(iVar11 + 0x48 + DAT_005912a0) = *(undefined4 *)(param_1 + 0x48);
  iVar10 = param_2 * 200;
  *(short *)(iVar11 + 0x76 + DAT_005912a0) = *(short *)(iVar10 + 8 + DAT_005912b4) + -0x80;
  *(undefined2 *)(iVar11 + 0x8c + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0xc8dc + DAT_005912a0) = 0xffff;
  *(undefined1 *)(iVar11 + 0xbc + DAT_005912a0) = 0;
  uVar5 = FUN_0046b260(DAT_005912a0 + iVar11);
  *(undefined1 *)(iVar11 + 0xbd + DAT_005912a0) = uVar5;
  uVar5 = FUN_0046cb90(DAT_005912a0 + iVar11);
  *(undefined1 *)(iVar11 + 0xc3 + DAT_005912a0) = uVar5;
  *(undefined1 *)(iVar11 + 0xbb + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0x8a + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0x88 + DAT_005912a0) = 5;
  *(undefined2 *)(iVar11 + 0x98 + DAT_005912a0) = *(undefined2 *)(param_1 + 0x98);
  *(undefined2 *)(iVar11 + 0x6a + DAT_005912a0) = 0xffff;
  *(undefined4 *)(iVar11 + 0x50 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8c8 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8ca + DAT_005912a0) = 0;
  *(undefined1 *)(iVar11 + 0xb9 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8de + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0xc8d8 + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 100 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0x96 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0x92 + DAT_005912a0) = 0xfffe;
  *(undefined2 *)(iVar11 + 0x94 + DAT_005912a0) = 0xfffe;
  *(float *)(iVar11 + 0x54 + DAT_005912a0) =
       (float)*(int *)(DAT_005912a4 + 0x5c + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc);
  *(float *)(iVar11 + 0x58 + DAT_005912a0) =
       (float)*(int *)(DAT_005912a4 + 0x60 + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc);
  *(float *)(iVar11 + 0x4c + DAT_005912a0) = (float)(int)*(short *)(DAT_005912b4 + iVar10);
  *(undefined2 *)(iVar11 + 0x9a + DAT_005912a0) = *(undefined2 *)(param_1 + 0x86);
  *(undefined4 *)(iVar11 + 0x44 + DAT_005912a0) = *(undefined4 *)(param_1 + 0x44);
  *(undefined2 *)(iVar11 + 0xc8d0 + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0x78 + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0xc8d2 + DAT_005912a0) = 0xffff;
  *(undefined4 *)(iVar11 + 0x5c + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0xb0 + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0x60 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8d6 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8f4 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8f6 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc908 + DAT_005912a0) =
       *(undefined2 *)(DAT_005912a4 + 0xa20 + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc);
  *(short *)(iVar11 + 0xc8fc + DAT_005912a0) =
       *(short *)(DAT_005912a4 + 0xa00 + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc) + -1;
  *(undefined2 *)(iVar11 + 0xc8fa + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0xc8e4 + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0xc8f0 + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0xc8e8 + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0xc910 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc8f8 + DAT_005912a0) = 0;
  *(undefined4 *)(iVar11 + 0xc8e0 + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc91c + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0xc91e + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0xc920 + DAT_005912a0) = 0xffff;
  *(undefined2 *)(iVar11 + 0xc90a + DAT_005912a0) = 0xffff;
  *(undefined1 *)(iVar11 + 0xbe + DAT_005912a0) = 0;
  *(undefined1 *)(iVar11 + 0xbf + DAT_005912a0) = 0;
  *(undefined2 *)(iVar11 + 0xc924 + DAT_005912a0) = 0xffff;
  *(undefined1 *)(iVar11 + 0xc4 + DAT_005912a0) = 0;
  uVar7 = FUN_004683b0(2);
  *(undefined2 *)(iVar11 + 0xc922 + DAT_005912a0) = uVar7;
  fVar13 = (float10)FUN_00463550(DAT_005912a0 + iVar11);
  *(float *)(iVar11 + 0x54 + DAT_005912a0) = (float)fVar13;
  fVar13 = (float10)FUN_004637a0(DAT_005912a0 + iVar11);
  *(float *)(iVar11 + 0x58 + DAT_005912a0) = (float)fVar13;
  sVar8 = *(short *)(DAT_005912a4 + 0x9f6 + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc);
  if ((sVar8 != -1) && (sVar8 = *(short *)(DAT_005912d0 + 0x40 + sVar8 * 0x88), sVar8 != -1)) {
    *(short *)(DAT_005912a0 + 0xc922 + iVar9 * 0xc948) = sVar8;
  }
  *(undefined2 *)(DAT_005912a0 + 0xc926 + iVar9 * 0xc948) = 0xffff;
  *(undefined2 *)(DAT_005912a0 + 0xc928 + iVar9 * 0xc948) = 0xffff;
  *(undefined2 *)(DAT_005912a0 + 0xc92a + iVar9 * 0xc948) = 0xffff;
  iVar12 = DAT_005912a0;
  *(undefined2 *)(DAT_005912a0 + 0xc92c + iVar9 * 0xc948) = 0xffff;
  sVar8 = *(short *)(DAT_005912a4 + 0xa00 + *(short *)(iVar11 + 0x76 + iVar12) * 0xabc);
  if (0 < sVar8) {
    uVar7 = FUN_004683b0((int)sVar8);
    *(undefined2 *)(DAT_005912a0 + 0xc8f6 + iVar9 * 0xc948) = uVar7;
  }
  sVar8 = *(short *)(DAT_005912a4 + 0x9fe + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc);
  if (0 < sVar8) {
    sVar8 = FUN_004683b0((int)sVar8);
    *(float *)(DAT_005912a0 + 0xc8e0 + iVar9 * 0xc948) = (float)(int)sVar8;
  }
  if ((*(short *)(iVar11 + 0x9a + DAT_005912a0) == 0) &&
     (*(short *)(DAT_005912a4 + 0xe + *(short *)(iVar11 + 0x76 + DAT_005912a0) * 0xabc) == 0)) {
    bVar4 = false;
    sVar8 = 1;
    iVar12 = 0xc948;
    do {
      if (((sVar8 != sVar6) && (*(char *)(DAT_005912a0 + 0xb8 + iVar12) != '\0')) &&
         (*(short *)(DAT_005912a0 + 0x9a + iVar12) == *(short *)(DAT_005912a0 + 0x9a + iVar11))) {
        bVar4 = true;
        break;
      }
      sVar8 = sVar8 + 1;
      iVar12 = iVar12 + 0xc948;
    } while (sVar8 < 0x40);
    if ((!bVar4) && (DAT_007354c4 == 3)) {
      DAT_007354c4 = -1;
    }
  }
  else {
    sVar8 = 1;
    iVar12 = 0xc948;
    do {
      if ((((sVar8 != sVar6) && (*(char *)(DAT_005912a0 + 0xb8 + iVar12) != '\0')) &&
          (*(short *)(DAT_005912a0 + 0x9a + iVar12) == *(short *)(DAT_005912a0 + 0x9a + iVar11))) &&
         ((*(short *)(DAT_005912a4 + 0xe + *(short *)(DAT_005912a0 + 0x76 + iVar12) * 0xabc) ==
           *(short *)(DAT_005912a4 + 0xe + *(short *)(DAT_005912a0 + 0x76 + iVar11) * 0xabc) &&
          (*(short *)(DAT_005912a0 + 0xc90a + iVar12) != -1)))) {
        *(undefined2 *)(iVar11 + 0xc90a + DAT_005912a0) =
             *(undefined2 *)(DAT_005912a0 + 0xc90a + sVar8 * 0xc948);
        break;
      }
      sVar8 = sVar8 + 1;
      iVar12 = iVar12 + 0xc948;
    } while (sVar8 < 0x40);
  }
  if (*(short *)(param_1 + 0x86) == 0) {
    *(undefined2 *)(iVar11 + 0x70 + DAT_005912a0) = 0xffff;
  }
  else {
    *(undefined2 *)(iVar11 + 0x70 + DAT_005912a0) = *(undefined2 *)(param_1 + 0x70);
  }
  sVar6 = *(short *)(iVar10 + 0xc + DAT_005912b4);
  if (0 < sVar6) {
    sVar8 = FUN_004683b0((int)(short)(sVar6 * 2));
    *(float *)(iVar11 + 0x44 + DAT_005912a0) =
         (float)((int)sVar8 - (int)sVar6) + *(float *)(iVar11 + 0x44 + DAT_005912a0);
  }
  iVar9 = iVar9 * 0xc948;
  fVar13 = (float10)GetMaxSpeed(DAT_005912a0 + iVar9);
  fVar1 = *(float *)(iVar9 + 0x44 + DAT_005912a0);
  fVar2 = fVar1 - (float)(int)ROUND(fVar1);
  if ((int)fVar1 < 0) {
    uVar3 = (ushort)(0 < (int)fVar2);
  }
  else {
    uVar3 = -(ushort)(0x80000000 < (uint)fVar2);
  }
  FUN_0043b4e0((int)(short)((short)(int)ROUND(fVar1) + uVar3),
               *(undefined4 *)(iVar10 + 0x2c + DAT_005912b4),DAT_005912a0 + iVar9 + 0x20,
               (float)fVar13);
  sVar6 = 0;
  local_30 = 0;
  do {
    iVar12 = (int)sVar6;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + local_30) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5e8 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + local_30) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7e8 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 1) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5ea + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7ea + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 2) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5ec + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7ec + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 3) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5ee + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7ee + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 4) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5f0 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7f0 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 5) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5f2 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7f2 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 6) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5f4 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7f4 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    iVar10 = (short)(sVar6 + 7) * 200;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 200 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x5f6 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    sVar6 = sVar6 + 8;
    *(undefined2 *)(iVar11 + DAT_005912a0 + 0xd0 + iVar10) =
         *(undefined2 *)
          (DAT_005912a4 + 0x7f6 + (*(short *)(iVar11 + 0x76 + DAT_005912a0) * 0x55e + iVar12) * 2);
    local_30 = local_30 + 0x640;
  } while (sVar6 < 0x100);
  sVar6 = *(short *)(iVar11 + 0x70 + DAT_005912a0);
  if ((sVar6 != -1) &&
     ((sVar8 = *(short *)(iVar9 + 0x9a + DAT_005912a0), sVar8 == sVar6 ||
      ((sVar8 == *(short *)(DAT_005912a0 + 0x9a + sVar6 * 0xc948) && (sVar8 != -1)))))) {
    *(undefined2 *)(iVar11 + 0x70 + DAT_005912a0) = 0xffff;
  }
  FUN_00402810(DAT_005912a0 + iVar11);
  return 1;
}

