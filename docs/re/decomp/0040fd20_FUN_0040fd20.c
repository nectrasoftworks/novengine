/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0040fd20
 * Entry: 0040fd20
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_0040fd20(int param_1)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  int iVar5;
  
  cVar4 = FUN_0040f780(param_1);
  if (cVar4 != '\0') {
    return 0;
  }
  if (*(short *)(param_1 + 0x9a) == 0) {
    return 1;
  }
  cVar4 = FUN_0046e860((int)*(short *)(param_1 + 0x98),0);
  if (cVar4 != '\0') {
    return 1;
  }
  sVar1 = *(short *)(param_1 + 0xc8d2);
  if (sVar1 == -1) {
    sVar1 = *(short *)(param_1 + 0x98);
    if (sVar1 == -1) {
      return 0xff01;
    }
    uVar2 = *(ushort *)(sVar1 * 0x88 + 0x20 + DAT_005912d0);
    if ((uVar2 & 1) != 0) {
      iVar5 = (int)*(short *)(DAT_005912a0 + 0x74);
      sVar3 = *(short *)(DAT_005912b0 + 8 + iVar5 * 0x1fc);
      if (sVar1 == sVar3) {
        if (*(short *)(DAT_005912d0 + 0x46 + sVar3 * 0x88) < (short)(&DAT_00733bc8)[iVar5]) {
          return 1;
        }
      }
      else if (sVar3 < 0) {
        if (*(short *)(DAT_005912d0 + 0x46) < (short)(&DAT_00733bc8)[iVar5]) {
          return 0;
        }
      }
      else if (*(short *)(DAT_005912d0 + 0x46 + sVar3 * 0x88) < (short)(&DAT_00733bc8)[iVar5]) {
        return 0;
      }
    }
    sVar3 = *(short *)(DAT_005912b0 + 8 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc);
    if (sVar3 < 0) {
      if ((uVar2 & 2) == 0) {
        return 1;
      }
      if (-(int)*(short *)(sVar1 * 0x88 + 0x46 + DAT_005912d0) <=
          (int)(short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)]) {
        return 1;
      }
    }
    else {
      cVar4 = FUN_0046bc90((int)sVar3,(int)sVar1);
      if (cVar4 == '\0') {
        cVar4 = FUN_0046bdf0((int)*(short *)(DAT_005912b0 + 8 +
                                            *(short *)(DAT_005912a0 + 0x74) * 0x1fc),
                             (int)*(short *)(param_1 + 0x98));
        if (cVar4 == '\0') {
          if ((uVar2 & 2) == 0) {
            return 1;
          }
          if (-(int)*(short *)(DAT_005912d0 + 0x46 +
                              *(short *)(DAT_005912b0 + 8 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc)
                              * 0x88) <=
              (int)(short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)]) {
            return 1;
          }
        }
        else if ((int)(short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)] <
                 -(int)*(short *)(DAT_005912d0 + 0x46 +
                                 *(short *)(DAT_005912b0 + 8 +
                                           *(short *)(DAT_005912a0 + 0x74) * 0x1fc) * 0x88)) {
          return 1;
        }
      }
      else if (-(int)*(short *)(DAT_005912d0 + 0x46 +
                               *(short *)(DAT_005912b0 + 8 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc
                                         ) * 0x88) <=
               (int)(short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)]) {
        return 1;
      }
    }
    if (*(char *)(DAT_005912d0 + 0x83 + *(short *)(param_1 + 0x98) * 0x88) != '\0') {
      return 1;
    }
  }
  else if (*(char *)(DAT_005914b8 + sVar1 * 0x14) != '\0') {
    iVar5 = sVar1 * 0x8e6;
    sVar1 = *(short *)(iVar5 + 10 + DAT_005914b4);
    if ((sVar1 != 3) && (sVar1 != 4)) {
      return 0;
    }
    sVar1 = *(short *)(iVar5 + 0xc + DAT_005914b4);
    if (sVar1 != -1) {
      if (sVar1 == 1) {
        return 1;
      }
      return 0;
    }
  }
  return 0;
}

