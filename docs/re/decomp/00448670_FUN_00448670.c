/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00448670
 * Entry: 00448670
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_00448670(short param_1)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  
  if (param_1 != DAT_00774ae2) {
    if (param_1 != 3) {
      sVar3 = 0;
      do {
        (&DAT_00773eed)[sVar3] = 0;
        (&DAT_00773eed)[(short)(sVar3 + 1)] = 0;
        (&DAT_00773eed)[(short)(sVar3 + 2)] = 0;
        (&DAT_00773eed)[(short)(sVar3 + 3)] = 0;
        sVar6 = sVar3 + 6;
        sVar5 = sVar3 + 7;
        (&DAT_00773eed)[(short)(sVar3 + 4)] = 0;
        (&DAT_00773eed)[(short)(sVar3 + 5)] = 0;
        sVar3 = sVar3 + 8;
        (&DAT_00773eed)[sVar6] = 0;
        (&DAT_00773eed)[sVar5] = 0;
      } while (sVar3 < 1000);
    }
    DAT_00774ae2 = param_1;
  }
  if ((DAT_00598be4 < 0) || (999 < DAT_00598be4)) {
    return 0;
  }
  sVar3 = 0;
  do {
    sVar6 = (&DAT_00598be4)[sVar3];
    if ((((sVar6 != -1) && (param_1 == (&DAT_0077f62e)[sVar6 * 0x96])) &&
        ((&DAT_00773eed)[sVar6] == '\0')) &&
       (cVar2 = FUN_00441b40((int)sVar6,1), sVar6 = sVar3, cVar2 != '\0')) break;
    sVar3 = sVar3 + 1;
    sVar6 = -1;
  } while (sVar3 < 1000);
  if (sVar6 == -1) {
    return 0;
  }
  sVar3 = FUN_00442510((int)(&DAT_00598be4)[sVar6]);
  if (sVar3 == -1) {
    (&DAT_00773eed)[(&DAT_00598be4)[sVar6]] = 1;
  }
  else if (sVar6 < 999) {
    if (8 < (short)(999 - sVar6)) {
      bVar1 = false;
      if ((sVar6 < 1000) && (sVar6 != 0x7fff)) {
        bVar1 = true;
      }
      sVar3 = sVar6;
      if (bVar1) {
        do {
          (&DAT_00598be4)[sVar3] = (&DAT_00598be4)[sVar3 + 1];
          (&DAT_00598be6)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 1) + 1];
          (&DAT_00598be8)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 2) + 1];
          (&DAT_00598bea)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 3) + 1];
          (&DAT_00598bec)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 4) + 1];
          (&DAT_00598bee)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 5) + 1];
          (&DAT_00598bf0)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 6) + 1];
          sVar6 = sVar3 + 8;
          (&DAT_00598bf2)[sVar3] = (&DAT_00598be4)[(short)(sVar3 + 7) + 1];
          sVar3 = sVar6;
        } while (sVar6 < 0x3df);
      }
    }
    for (; sVar6 < 999; sVar6 = sVar6 + 1) {
      (&DAT_00598be4)[sVar6] = (&DAT_00598be4)[sVar6 + 1];
    }
  }
  sVar3 = FUN_004683b0(0x1e);
  iVar4 = FUN_004d5e10();
  DAT_00776af4 = sVar3 + iVar4 + 0x1e;
  return 1;
}

