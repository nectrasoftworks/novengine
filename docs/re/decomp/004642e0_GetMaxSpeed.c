/* FUN_004642e0 (GetMaxSpeed) — reference only */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float10 FUN_004642e0(int param_1)

{
  short sVar1;
  int iVar2;
  short sVar3;
  float10 fVar4;
  
  iVar2 = *(short *)(param_1 + 0x76) * 0xabc;
  fVar4 = (float10)*(float *)(iVar2 + 0x40 + DAT_005912a4);
  if (*(short *)(param_1 + 0x86) == 0) {
    if (_DAT_00575744 <= _DAT_007356a4) {
      fVar4 = (float10)_DAT_007356a4;
    }
    else {
      sVar3 = 0;
      iVar2 = 0;
      do {
        if (0 < (short)(&DAT_005993b4)[sVar3]) {
          sVar1 = 0;
          do {
            if (*(short *)(DAT_005912c8 + iVar2 * 2 + 4 + sVar1 * 2) == 8) {
              fVar4 = (float10)(int)(short)(&DAT_005993b4)[sVar3] *
                      (float10)((float)(int)*(short *)(DAT_005912c8 + iVar2 * 2 + 0xc + sVar1 * 2) /
                               (float)_DAT_005757b0) + fVar4;
            }
            sVar1 = sVar1 + 1;
          } while (sVar1 < 4);
        }
        sVar3 = sVar3 + 1;
        iVar2 = iVar2 + 0x1be;
      } while (sVar3 < 0x200);
      if ((byte)(fVar4 < (float10)_DAT_00575744 |
                (byte)((ushort)((ushort)(NAN(fVar4) || NAN((float10)_DAT_00575744)) << 10) >> 8)) ==
          1) {
        fVar4 = (float10)0;
      }
      _DAT_007356a4 = (float)fVar4;
    }
  }
  else {
    if ((*(ushort *)(iVar2 + 0x9e8 + DAT_005912a4) & 0x400) != 0) {
      return (float10)0;
    }
    fVar4 = fVar4 * (float10)*(float *)(param_1 + 0x40);
    if (*(short *)(param_1 + 0x98) != -1) {
      fVar4 = fVar4 * (float10)*(float *)(DAT_005912d0 + 100 + *(short *)(param_1 + 0x98) * 0x88);
    }
    if ((*(short *)(param_1 + 0xc8dc) != -1) &&
       (*(short *)(param_1 + 0xc8dc) != *(short *)(param_1 + 0x86))) {
      fVar4 = (float10)(float)(fVar4 * (float10)_DAT_00575788);
    }
  }
  if (*(short *)(param_1 + 0xc8d0) == 0x3ff) {
    fVar4 = (float10)(float)(fVar4 * (float10)_DAT_005757a8);
  }
  if (((*(short *)(param_1 + 0x86) == 0) || (*(short *)(param_1 + 0x9a) == 0)) &&
     (DAT_00596d2f == '\0')) {
    fVar4 = (float10)(float)(fVar4 * (float10)_DAT_005757b8);
  }
  if ((byte)(fVar4 < (float10)_DAT_00575744 |
            (byte)((ushort)((ushort)(NAN(fVar4) || NAN((float10)_DAT_00575744)) << 10) >> 8)) == 1)
  {
    fVar4 = (float10)0;
  }
  return fVar4;
}

