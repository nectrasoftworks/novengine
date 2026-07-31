/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00403de0
 * Entry: 00403de0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00403de0(int param_1)

{
  ushort uVar1;
  float fVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  short sVar9;
  float10 fVar10;
  undefined1 local_218 [256];
  int local_118;
  uint local_114;
  undefined1 local_110 [256];
  
  cVar3 = FUN_004687b0(param_1);
  if (cVar3 != '\0') {
    return;
  }
  sVar4 = *(short *)(param_1 + 0xc8c8);
  if (sVar4 == 0x16) {
    return;
  }
  if (*(short *)(param_1 + 0xc8d0) == 0x3ff) {
    if (_DAT_00575000 < *(float *)(param_1 + 0x50)) {
      return;
    }
    if (_DAT_00575000 < *(float *)(param_1 + 0x4c)) {
      return;
    }
    if (*(short *)(param_1 + 0x90) == 0) {
      if (sVar4 == 4) {
        return;
      }
      cVar3 = FUN_00415b80(param_1);
      if (cVar3 == '\0') {
        *(undefined2 *)(param_1 + 0xc8c8) = 6;
        return;
      }
    }
    else {
      cVar3 = FUN_004688e0(DAT_005912a0);
      if (cVar3 == '\0') {
        if (0x1e < (int)((uint)(*(short *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) == 0) *
                        (int)DAT_0059799e)) {
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
          *(undefined2 *)(param_1 + 0x70) = 0;
          *(undefined2 *)(param_1 + 0x6c) = 0xffff;
          *(undefined2 *)(param_1 + 0x96) = 1;
          return;
        }
        *(undefined2 *)(param_1 + 0xc8c8) = 7;
        *(undefined2 *)(param_1 + 0x70) = 0;
        return;
      }
      cVar3 = FUN_00415b80(param_1);
      if (cVar3 == '\0') {
        *(undefined2 *)(param_1 + 0xc8c8) = 6;
        return;
      }
    }
    FUN_00410670(param_1);
    return;
  }
  if ((sVar4 == 9) || (sVar4 == 0xf)) {
    return;
  }
  if (((*(short *)(param_1 + 0x98) != -1) && (_DAT_00575004 < *(float *)(param_1 + 0x50))) &&
     (*(float *)(param_1 + 0x50) <= _DAT_00575000)) {
    uVar1 = *(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88);
    if ((uVar1 & 4) == 0) {
      if (((uVar1 & 0x40) != 0) && (cVar3 = FUN_0040f6d0(param_1), cVar3 != '\0')) {
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
      }
    }
    else {
      cVar3 = FUN_0040f6d0(param_1);
      if ((cVar3 == '\0') && (cVar3 = FUN_00464a90(DAT_005912a0,param_1), cVar3 != '\0')) {
        FUN_00410700(param_1);
        *(undefined2 *)(param_1 + 0x70) = 0;
        *(undefined2 *)(param_1 + 0x96) = 1;
      }
    }
  }
  if ((((0 < *(short *)(param_1 + 0x96)) && (*(short *)(param_1 + 0x70) != -1)) &&
      (sVar4 = *(short *)(param_1 + 0xc8c8), sVar4 != 3)) &&
     (((sVar4 != 7 && (sVar4 != 9)) &&
      ((sVar4 != 0xf && (*(float *)(param_1 + 0x50) <= _DAT_00575000)))))) {
    *(undefined2 *)(param_1 + 0xc8c8) = 4;
  }
  sVar4 = 0;
  iVar6 = 0;
  do {
    if ((*(char *)(DAT_005912a0 + 0xb8 + iVar6) == '\0') && (sVar4 == *(short *)(param_1 + 0x90))) {
      *(undefined2 *)(param_1 + 0x90) = 0xffff;
    }
    sVar4 = sVar4 + 1;
    iVar6 = iVar6 + 0xc948;
  } while (sVar4 < 0x40);
  sVar4 = *(short *)(param_1 + 0xc8c8);
  if ((((sVar4 == 0) || (sVar4 == 1)) || (sVar4 == 0x14)) &&
     (*(float *)(param_1 + 0x4c) <= _DAT_00575000)) {
    if (*(short *)(param_1 + 0x70) == -1) {
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      FUN_0040e020(param_1);
      if ((*(short *)(param_1 + 0x70) != -1) && (*(float *)(param_1 + 0x50) <= _DAT_00575000)) {
        *(undefined2 *)(param_1 + 0xc8c8) = 4;
      }
    }
    else if (((*(float *)(param_1 + 0x50) <= _DAT_00575000) &&
             (*(char *)(DAT_005912a0 + 0xb8 + *(short *)(param_1 + 0x70) * 0xc948) != '\0')) &&
            (0 < *(short *)(param_1 + 0x96))) {
      *(undefined2 *)(param_1 + 0xc8c8) = 4;
    }
    if (*(short *)(param_1 + 0x70) == -1) {
      sVar9 = 0;
      sVar4 = 0;
      iVar6 = 0;
      do {
        if (((((sVar4 != *(short *)(param_1 + 0x86)) &&
              (*(char *)(DAT_005912a0 + 0xb8 + iVar6) != '\0')) &&
             (sVar4 != *(short *)(param_1 + 0x90))) &&
            ((*(short *)(DAT_005912a0 + 0x88 + iVar6) != 4 &&
             (cVar3 = FUN_00464a90(iVar6 + DAT_005912a0,param_1), cVar3 != '\0')))) &&
           (*(short *)(param_1 + 0x74) == *(short *)(DAT_005912a0 + 0x74 + iVar6))) {
          sVar9 = sVar9 + 1;
        }
        sVar4 = sVar4 + 1;
        iVar6 = iVar6 + 0xc948;
      } while (sVar4 < 0x40);
      if (0 < sVar9) {
        sVar4 = *(short *)(param_1 + 0x70);
        while (sVar4 == -1) {
          sVar4 = FUN_004683b0(0x40);
          if (((sVar4 != *(short *)(param_1 + 0x86)) &&
              (iVar6 = sVar4 * 0xc948, *(char *)(DAT_005912a0 + 0xb8 + iVar6) != '\0')) &&
             ((sVar4 != *(short *)(param_1 + 0x90) &&
              (((*(short *)(DAT_005912a0 + 0x88 + iVar6) != 4 &&
                (cVar3 = FUN_00464a90(iVar6 + DAT_005912a0,param_1), cVar3 != '\0')) &&
               (*(short *)(param_1 + 0x74) == *(short *)(DAT_005912a0 + 0x74 + iVar6))))))) {
            *(short *)(param_1 + 0x70) = sVar4;
            *(short *)(param_1 + 0x90) = sVar4;
            *(undefined2 *)(param_1 + 0xc8c8) = 7;
            if (sVar4 == 0) {
              local_118 = -1;
              uVar1 = *(ushort *)(param_1 + 0x98);
              local_114 = (uint)uVar1;
              iVar6 = local_118;
              if (uVar1 != 0xffff) {
                iVar8 = 0;
                iVar5 = 0;
                iVar7 = 0;
                do {
                  if (((*(char *)(DAT_005914b8 + iVar5) != '\0') &&
                      (*(char *)(DAT_005914b4 + 0x33 + iVar7) != '\0')) &&
                     (iVar6 = iVar8,
                     (*(ushort *)(DAT_005914b4 + 0x1a + iVar7) &
                     *(ushort *)(DAT_005912d0 + 0x24 + (short)uVar1 * 0x88)) != 0)) break;
                  iVar8 = iVar8 + 1;
                  iVar5 = iVar5 + 0x14;
                  iVar7 = iVar7 + 0x8e6;
                  iVar6 = local_118;
                } while ((short)iVar8 < 0x10);
              }
              local_118 = iVar6;
              if (((short)local_118 != -1) && (DAT_00597a12 < 0)) {
                FUN_004d6030(local_110,*(short *)(param_1 + 0x76) * 0xabc + DAT_005912a4 + 0x6c,0x3f
                            );
                FUN_0046d250(local_110);
                FUN_004d6070(local_110,&DAT_0056b000);
                FUN_004d6030(local_218,&DAT_00599acc,0x3f);
                FUN_0046d250(local_218);
                FUN_004d6070(local_110,local_218);
                FUN_004d6070(local_110,&DAT_0056b004);
                sVar4 = FUN_004683b0(3);
                FUN_004cd1a0(local_110,0x7d2,(int)(short)(sVar4 + 0x17d));
                FUN_004d6070(local_110,&DAT_0056b00c);
                FUN_0046d380(local_110);
                FUN_004d64f0(DAT_00591570,1,DAT_007353f2);
                FUN_0047e2d0(local_110,400,0,0xc,&DAT_00733b44,0,0);
              }
            }
          }
          sVar4 = *(short *)(param_1 + 0x70);
        }
      }
    }
    if ((*(short *)(param_1 + 0x70) == -1) && (*(short *)(param_1 + 0xc8c8) == 0)) {
      *(undefined2 *)(param_1 + 0x92) = 0xfffe;
      sVar4 = FUN_0040c790(param_1,0,1);
      if (sVar4 == -1) {
        cVar3 = FUN_00415b80(param_1);
        if (cVar3 == '\0') {
          *(undefined2 *)(param_1 + 0xc8c8) = 6;
        }
        else {
          FUN_00410670(param_1);
        }
      }
      else {
        cVar3 = FUN_0046e3c0(sVar4 * 0x498 + DAT_005912a8);
        if (cVar3 == '\0') {
          *(short *)(param_1 + 0x6c) = sVar4;
          *(undefined2 *)(param_1 + 0xc8c8) = 1;
        }
        else {
          *(undefined2 *)(param_1 + 0xc8c8) = 6;
        }
      }
    }
  }
  if (((((*(short *)(param_1 + 0x70) != -1) && (*(short *)(param_1 + 0x98) != -1)) &&
       (*(short *)(param_1 + 0xc8c8) == 4)) &&
      (((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88) & 0x100) != 0 &&
       (fVar10 = (float10)FUN_00463550(param_1),
       (byte)((float10)*(float *)(param_1 + 0x54) < fVar10 * (float10)_DAT_00575038 |
             (byte)((ushort)((ushort)(NAN((float10)*(float *)(param_1 + 0x54)) ||
                                     NAN(fVar10 * (float10)_DAT_00575038)) << 10) >> 8)) == 1)))) &&
     (_DAT_00575000 <= *(float *)(param_1 + 0xc914))) {
    sVar4 = *(short *)(DAT_005912b0 + 0xbe + *(short *)(param_1 + 0x74) * 0x1fc);
    if (sVar4 == -1) {
      if (*(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) <
          *(float *)(param_1 + 0xc914)) {
        *(undefined2 *)(param_1 + 0xc8c8) = 3;
      }
    }
    else {
      cVar3 = FUN_0046bc90((int)*(short *)(param_1 + 0x98),
                           (int)*(short *)(DAT_005914a4 + 2 + sVar4 * 0x124));
      if (cVar3 == '\0') {
        if (*(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) <
            *(float *)(param_1 + 0xc914)) {
          *(undefined2 *)(param_1 + 0xc8c8) = 3;
        }
      }
      else if (*(float *)(DAT_005912b0 + 200 + *(short *)(param_1 + 0x74) * 0x1fc) <= _DAT_00575000)
      {
        if (*(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) <
            *(float *)(param_1 + 0xc914)) {
          *(undefined2 *)(param_1 + 0xc8c8) = 3;
        }
      }
      else {
        fVar2 = *(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) * _DAT_00575040;
        if ((byte)(fVar2 < *(float *)(param_1 + 0xc914) |
                  (byte)((ushort)((ushort)(NAN(fVar2) || NAN(*(float *)(param_1 + 0xc914))) << 10)
                        >> 8)) == 1) {
          *(undefined2 *)(param_1 + 0xc8c8) = 3;
        }
      }
    }
  }
  if (((*(short *)(param_1 + 0x70) != -1) && (*(short *)(param_1 + 0xc8c8) == 4)) &&
     ((cVar3 = FUN_004687b0(*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0), cVar3 != '\0' &&
      (cVar3 = FUN_00415c10(param_1), cVar3 == '\0')))) {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    *(undefined2 *)(param_1 + 0xc8c8) = 0;
  }
  if (((((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc) & 0x80) != 0) &&
       (sVar4 = FUN_004138a0(param_1), sVar4 != 0)) &&
      (sVar4 = *(short *)(param_1 + 0xc8c8), sVar4 != 2)) && ((sVar4 != 3 && (sVar4 != 0xb)))) {
    *(undefined2 *)(param_1 + 0xc8c8) = 3;
  }
  if (((*(short *)(param_1 + 0x70) != -1) && (*(short *)(param_1 + 0xc8c8) == 7)) &&
     (cVar3 = FUN_00464a90(*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0,param_1),
     cVar3 == '\0')) {
    *(undefined2 *)(param_1 + 0x70) = 0xffff;
    *(undefined2 *)(param_1 + 0x6c) = 0xffff;
    *(undefined2 *)(param_1 + 0xc8c8) = 0;
    *(undefined2 *)(param_1 + 0xc8ca) = 0;
  }
  sVar4 = *(short *)(param_1 + 0x70);
  if ((((sVar4 != -1) && (*(short *)(param_1 + 0x98) != -1)) && (*(short *)(param_1 + 0xc8c8) == 7))
     && (FUN_0040e020(param_1), *(short *)(param_1 + 0x70) == -1)) {
    *(short *)(param_1 + 0x70) = sVar4;
    *(undefined2 *)(param_1 + 0xc8c8) = 7;
  }
  return;
}

