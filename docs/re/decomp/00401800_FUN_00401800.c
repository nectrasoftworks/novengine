/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00401800
 * Entry: 00401800
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00401800(int param_1)

{
  float fVar1;
  float fVar2;
  double dVar3;
  char cVar4;
  short sVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined1 *puVar9;
  undefined *puVar10;
  undefined1 local_210 [256];
  undefined1 local_110 [256];
  
  if ((*(short *)(param_1 + 0x88) != 3) && (*(short *)(param_1 + 0x88) != 4)) {
    return;
  }
  if (*(short *)(param_1 + 0x98) == -1) {
    return;
  }
  if (*(short *)(DAT_005912d0 + 0x48 + *(short *)(param_1 + 0x98) * 0x88) == 0) {
    return;
  }
  if ((_DAT_0057501c < ABS(*(float *)(param_1 + 0x18) - *(float *)(DAT_005912a0 + 0x18))) ||
     (_DAT_0057501c < ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912a0 + 0x1c)))) {
    return;
  }
  cVar4 = FUN_00464a90(DAT_005912a0,param_1);
  if (cVar4 == '\0') {
    return;
  }
  sVar5 = FUN_004683b0(100);
  if (0x4b < sVar5) {
    return;
  }
  if ((_DAT_00575000 < *(float *)(DAT_005912a0 + 0x50)) &&
     (cVar4 = FUN_004687b0(DAT_005912a0), cVar4 == '\0')) {
    sVar5 = FUN_0046efb0();
    dVar3 = (double)(int)sVar5 * _DAT_00575020;
    fVar1 = *(float *)(DAT_005912a4 + 0x44 + *(short *)(DAT_005912a0 + 0x76) * 0xabc);
    iVar6 = FUN_004d5e10();
    fVar2 = ((float)(uint)(iVar6 - *(int *)(DAT_005912a0 + 0xa4)) * fVar1) / (float)dVar3;
    if ((byte)((byte)((ushort)((ushort)NAN(fVar1) << 10) >> 8) |
              (byte)((ushort)((ushort)(fVar1 == 0.0) << 0xe) >> 8)) != 0x40) {
      fVar2 = fVar2 - (float)_DAT_00575028 / fVar1;
    }
    if ((float)_DAT_00575008 < fVar2) {
      return;
    }
  }
  if (*(short *)(param_1 + 0x98) != -1) {
    sVar5 = 0;
    iVar8 = 0;
    iVar6 = 0;
    do {
      if ((((*(char *)(DAT_005914b8 + iVar8) != '\0') &&
           ((*(ushort *)(DAT_005914b4 + 0x1a + iVar6) &
            *(ushort *)(DAT_005912d0 + 0x24 + *(short *)(param_1 + 0x98) * 0x88)) != 0)) &&
          (*(char *)(DAT_005914b4 + 0x33 + iVar6) != '\0')) &&
         (*(short *)(DAT_005914b4 + 0x12 + iVar6) != -1)) {
        iVar8 = (int)sVar5;
        iVar6 = iVar8 * 0x8e6;
        if (((*(ushort *)(iVar6 + 0x55 + DAT_005914b4) & 0x20) == 0) ||
           (*(char *)(DAT_005914b8 + 3 + iVar8 * 0x14) != '\0')) {
          if (*(char *)(iVar6 + 0x6d + DAT_005914b4) < '\x01') {
            FUN_0046eeb0(local_110,*(short *)(param_1 + 0x76) * 0xabc + DAT_005912a4 + 0x6c);
          }
          else {
            FUN_0046eeb0(local_110,iVar6 + 0x6d + DAT_005914b4);
          }
          FUN_0046d250(local_110);
          FUN_004d6070(local_110,&DAT_0056b000);
          FUN_004d6030(local_210,&DAT_00599acc,0x40);
          FUN_0046d250(local_210);
          FUN_004d6070(local_110,local_210);
          FUN_004d6070(local_110,&DAT_0056b004);
          FUN_004cd1a0(local_110,0x7d2,0x178);
          FUN_004d6070(local_110,&DAT_0056b008);
          FUN_004cd1a0(local_110,0x7d2,0x179);
          FUN_004d6070(local_110,&DAT_0056b008);
          FUN_004cd1a0(local_110,0x7d2,0x17a);
          FUN_004d6070(local_110,&DAT_0056b008);
          FUN_004cd1a0(local_110,0x7d2,0x17b);
          FUN_004d6070(local_110,&DAT_0056b00c);
          *(undefined2 *)(param_1 + 0x70) = 0;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
          if (*(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88) != 0) {
            FUN_004d6070(local_110,&DAT_0056b008);
            FUN_004cd1a0(local_110,0x7d2,0x17c);
            FUN_004d6070(local_110,&DAT_0056b008);
            sVar5 = *(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88);
            if (sVar5 < 1) {
              fVar1 = (float)*(int *)(DAT_005912a0 + 0xa0) *
                      (float)-(int)sVar5 * (float)_DAT_00575030;
              fVar2 = fVar1 - (float)(int)ROUND(fVar1);
              if ((int)fVar1 < 0) {
                uVar7 = (uint)(0 < (int)fVar2);
              }
              else {
                uVar7 = -(uint)(0x80000000 < (uint)fVar2);
              }
              iVar6 = ((int)ROUND(fVar1) + uVar7) * 100;
              if (iVar6 < 1) {
                iVar6 = 1;
              }
            }
            else {
              iVar6 = (int)sVar5;
            }
            FUN_00465c10(iVar6,local_110);
            FUN_004d6070(local_110,&DAT_0056b008);
            if (iVar6 < 2) {
              puVar10 = &DAT_0072f2cc;
            }
            else {
              puVar10 = &DAT_0072f2ec;
            }
            FUN_004d6070(local_110,puVar10);
            FUN_004d6070(local_110,&DAT_0056b00c);
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - iVar6;
            if (*(int *)(DAT_005912a0 + 0xa0) < 0) {
              *(undefined4 *)(DAT_005912a0 + 0xa0) = 0;
            }
            DAT_00596d22 = 1;
          }
          FUN_0046d380(local_110);
          FUN_004d64f0(DAT_00591570,1,DAT_007353f2);
          FUN_0047e2d0(local_110,400,0,0xc,&DAT_00733b44,0,0);
        }
        else {
          *(undefined1 *)(iVar8 * 0x14 + 3 + DAT_005914b8) = 1;
          if ((*(ushort *)(iVar8 * 0x14 + 4 + DAT_005914b8) & 0x400) == 0) {
            FUN_004d64f0(DAT_00591564,1,DAT_007353f2);
            FUN_004b8ca0(local_110,0x7d2,0x11e);
            FUN_0047e2d0(local_110,400,0,0xc,&DAT_00733b44,0,0);
          }
          FUN_00440bf0((int)sVar5);
          *(undefined2 *)(param_1 + 0x70) = 0;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
        }
        break;
      }
      sVar5 = sVar5 + 1;
      iVar8 = iVar8 + 0x14;
      iVar6 = iVar6 + 0x8e6;
    } while (sVar5 < 0x10);
    if (DAT_007356cc == '\0') {
      if (((DAT_007356cd != '\0') &&
          (ABS(*(float *)(param_1 + 0x18) - *(float *)(DAT_005912a0 + 0x18)) <= _DAT_0057501c)) &&
         (ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912a0 + 0x1c)) <= _DAT_0057501c)) {
        sVar5 = 0;
        iVar6 = 0;
        do {
          iVar8 = (int)sVar5;
          if ((0 < (short)(&DAT_005993b4)[iVar8]) &&
             ((*(ushort *)(DAT_005912c8 + 0x28 + iVar6) &
              *(ushort *)(DAT_005912d0 + 0x24 + *(short *)(param_1 + 0x98) * 0x88)) != 0)) {
            FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),(int)*(short *)(param_1 + 0x98),0,
                         0xffffffff);
            if (*(short *)(param_1 + 0xc8d0) == -1) {
              FUN_0046eeb0(local_110,*(short *)(param_1 + 0x76) * 0xabc + DAT_005912a4 + 0x6c);
            }
            else {
              FUN_0046eeb0(local_110,*(short *)(param_1 + 0xc8d0) * 0x794 + DAT_005912d4 + 0x624);
            }
            FUN_0046d250(local_110);
            FUN_004d6070(local_110,&DAT_0056b000);
            FUN_004d6030(local_210,&DAT_00599acc,0x40);
            FUN_0046d250(local_210);
            FUN_004d6070(local_110,local_210);
            FUN_004d6070(local_110,&DAT_0056b004);
            FUN_004cd1a0(local_110,0x7d2,0x177);
            FUN_004d6070(local_110,&DAT_0056b008);
            if ((&DAT_005993b4)[iVar8] == 1) {
              cVar4 = FUN_004d6230((&DAT_0063cccd)[iVar8 * 0x100]);
              if (((cVar4 == 'a') || (cVar4 == 'e')) ||
                 ((cVar4 == 'i' || ((cVar4 == 'o' || (cVar4 == 'u')))))) {
                FUN_004cd1a0(local_110,0x7d2,0x18a);
              }
              else {
                FUN_004cd1a0(local_110,0x7d2,0x189);
              }
              FUN_004d6070(local_110,&DAT_0056b008);
              puVar9 = &DAT_0063cccc + iVar8 * 0x100;
            }
            else {
              puVar9 = &DAT_0065cccc + iVar8 * 0x100;
            }
            FUN_0046eeb0(local_210,puVar9);
            FUN_0046d250(local_210);
            FUN_004d6070(local_110,local_210);
            FUN_004d6070(local_110,&DAT_0056b008);
            FUN_004cd1a0(local_110,0x7d2,0x17b);
            FUN_004d6070(local_110,&DAT_0056b00c);
            *(undefined2 *)(param_1 + 0x70) = 0;
            *(undefined2 *)(param_1 + 0x6c) = 0xffff;
            *(undefined2 *)(param_1 + 0xc8c8) = 4;
            if (0 < *(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88)) {
              FUN_004d6070(local_110,&DAT_0056b008);
              FUN_004cd1a0(local_110,0x7d2,0x17c);
              FUN_004d6070(local_110,&DAT_0056b008);
              FUN_00465c10((int)*(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88),
                           local_110);
              FUN_004d6070(local_110,&DAT_0056b008);
              if (*(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88) < 2) {
                puVar10 = &DAT_0072f2cc;
              }
              else {
                puVar10 = &DAT_0072f2ec;
              }
              FUN_004d6070(local_110,puVar10);
              FUN_004d6070(local_110,&DAT_0056b00c);
              *(int *)(DAT_005912a0 + 0xa0) =
                   *(int *)(DAT_005912a0 + 0xa0) -
                   (int)*(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88);
              if (*(int *)(DAT_005912a0 + 0xa0) < 0) {
                *(undefined4 *)(DAT_005912a0 + 0xa0) = 0;
              }
              DAT_00596d22 = 1;
            }
            FUN_0046d380(local_110);
            FUN_004d64f0(DAT_00591570,1,DAT_007353f2);
            FUN_0047e2d0(local_110,400,0,0xc,&DAT_00733b44,0,0);
            DAT_007356cd = 0;
            return;
          }
          sVar5 = sVar5 + 1;
          iVar6 = iVar6 + 0x37c;
        } while (sVar5 < 0x200);
      }
    }
    else if ((ABS(*(float *)(param_1 + 0x18) - *(float *)(DAT_005912a0 + 0x18)) <= _DAT_0057501c) &&
            (ABS(*(float *)(param_1 + 0x1c) - *(float *)(DAT_005912a0 + 0x1c)) <= _DAT_0057501c)) {
      sVar5 = 0;
      iVar6 = 0;
      do {
        if ((0 < *(short *)(DAT_005914bc + 0x22 + iVar6)) &&
           ((*(ushort *)(DAT_005914bc + 0x26 + iVar6) &
            *(ushort *)(DAT_005912d0 + 0x24 + *(short *)(param_1 + 0x98) * 0x88)) != 0)) {
          FUN_00466fc0((int)*(short *)(DAT_005912a0 + 0x74),(int)*(short *)(param_1 + 0x98),0,
                       0xffffffff);
          if (*(short *)(param_1 + 0xc8d0) == -1) {
            FUN_0046eeb0(local_110,*(short *)(param_1 + 0x76) * 0xabc + DAT_005912a4 + 0x6c);
          }
          else {
            FUN_0046eeb0(local_110,*(short *)(param_1 + 0xc8d0) * 0x794 + DAT_005912d4 + 0x624);
          }
          FUN_0046d250(local_110);
          FUN_004d6070(local_110,&DAT_0056b000);
          FUN_004d6030(local_210,&DAT_00599acc,0x40);
          FUN_0046d250(local_210);
          FUN_004d6070(local_110,local_210);
          FUN_004d6070(local_110,&DAT_0056b004);
          FUN_004cd1a0(local_110,0x7d2,0x178);
          FUN_004d6070(local_110,&DAT_0056b008);
          FUN_004d6070(local_110,sVar5 * 0x526 + DAT_005914bc + 0x228);
          FUN_004d6070(local_110,&DAT_0056b008);
          FUN_004cd1a0(local_110,0x7d2,0x17a);
          FUN_004d6070(local_110,&DAT_0056b008);
          FUN_004cd1a0(local_110,0x7d2,0x17b);
          FUN_004d6070(local_110,&DAT_0056b00c);
          *(undefined2 *)(param_1 + 0x70) = 0;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
          if (*(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88) != 0) {
            FUN_004d6070(local_110,&DAT_0056b008);
            FUN_004cd1a0(local_110,0x7d2,0x17c);
            FUN_004d6070(local_110,&DAT_0056b008);
            sVar5 = *(short *)(DAT_005912d0 + 0x54 + *(short *)(param_1 + 0x98) * 0x88);
            if (sVar5 < 1) {
              fVar1 = (float)*(int *)(DAT_005912a0 + 0xa0) *
                      (float)-(int)sVar5 * (float)_DAT_00575030;
              fVar2 = fVar1 - (float)(int)ROUND(fVar1);
              if ((int)fVar1 < 0) {
                uVar7 = (uint)(0 < (int)fVar2);
              }
              else {
                uVar7 = -(uint)(0x80000000 < (uint)fVar2);
              }
              iVar6 = ((int)ROUND(fVar1) + uVar7) * 100;
              if (iVar6 < 1) {
                iVar6 = 1;
              }
            }
            else {
              iVar6 = (int)sVar5;
            }
            FUN_00465c10(iVar6,local_110);
            FUN_004d6070(local_110,&DAT_0056b008);
            if (iVar6 < 2) {
              puVar10 = &DAT_0072f2cc;
            }
            else {
              puVar10 = &DAT_0072f2ec;
            }
            FUN_004d6070(local_110,puVar10);
            FUN_004d6070(local_110,&DAT_0056b00c);
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - iVar6;
            if (*(int *)(DAT_005912a0 + 0xa0) < 0) {
              *(undefined4 *)(DAT_005912a0 + 0xa0) = 0;
            }
            DAT_00596d22 = 1;
          }
          FUN_0046d380(local_110);
          FUN_004d64f0(DAT_00591570,1,DAT_007353f2);
          FUN_0047e2d0(local_110,400,0,0xc,&DAT_00733b44,0,0);
          DAT_007356cc = 0;
          return;
        }
        sVar5 = sVar5 + 1;
        iVar6 = iVar6 + 0x526;
      } while (sVar5 < 0x80);
    }
  }
  return;
}

