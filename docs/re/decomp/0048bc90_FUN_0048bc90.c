/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0048bc90
 * Entry: 0048bc90
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048bc90(void)

{
  ushort uVar1;
  float fVar2;
  float fVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined2 *puVar7;
  short sVar8;
  undefined2 *local_24;
  short local_14;
  short local_12;
  
  cVar4 = FUN_004b4e10(0x25e,&local_12,0,&DAT_007d2520,&DAT_007d2522,&local_14,&DAT_007d2548);
  if (cVar4 != '\0') {
    if (local_14 != 1) {
      FUN_00470390("warning: logo animation image has wrong dimensions");
    }
    uVar5 = FUN_004f2a50(0,(int)local_12);
    FUN_0046f850(&DAT_007d24e4,uVar5);
  }
  sVar8 = 0;
  local_24 = &DAT_007d254a;
  puVar7 = &DAT_007d252c;
  puVar6 = &DAT_007d24f0;
  do {
    cVar4 = FUN_004b4e10((int)(short)(sVar8 + 0x260),&local_12,0,puVar7,puVar7 + 1,&local_14,
                         local_24);
    if (cVar4 != '\0') {
      if (local_14 != 1) {
        FUN_00470390("warning: button slide animation image has wrong dimensions");
      }
      uVar5 = FUN_004f2a50(0,(int)local_12);
      FUN_0046f850(puVar6,uVar5);
    }
    if (DAT_00735489 == '\0') {
      if (sVar8 == 0) {
        DAT_007d2518 = 0xffff;
      }
      else {
        fVar2 = (float)(int)(short)(&DAT_007d2518)[sVar8 + -1] -
                (float)(int)(short)(&DAT_007d254a)[sVar8 + -1] * (float)_DAT_00575938;
        fVar3 = fVar2 - (float)(int)ROUND(fVar2);
        if ((int)fVar2 < 0) {
          uVar1 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar1 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        (&DAT_007d2518)[sVar8] = (short)(int)ROUND(fVar2) + uVar1;
      }
    }
    else {
      (&DAT_007d2518)[sVar8] = (&DAT_007d254a)[sVar8];
    }
    sVar8 = sVar8 + 1;
    local_24 = local_24 + 1;
    puVar7 = puVar7 + 2;
    puVar6 = puVar6 + 3;
  } while (sVar8 < 3);
  if (DAT_00735489 == '\0') {
    DAT_007d251e = 0;
  }
  else {
    if (DAT_00596c60 == 0) {
      DAT_007d2516 = 0;
    }
    else {
      DAT_007d2516 = *(short *)(DAT_00596c60 + 0x54) + -1;
    }
    DAT_007d251e = 0x20;
  }
  _DAT_007d1f7a = DAT_007d2544 + _DAT_007d2524;
  _DAT_007d1f78 = DAT_007d2546 + _DAT_007d2526;
  DAT_007d1f82 = DAT_007d2544 + _DAT_007d2528;
  DAT_007d1f80 = DAT_007d2546 + _DAT_007d252a;
  DAT_007d1f8a = DAT_007d2544 + _DAT_007d2538;
  DAT_007d1f88 = DAT_007d2546 + _DAT_007d253a;
  _DAT_007d1f92 = DAT_007d2544 + _DAT_007d253c;
  _DAT_007d1f90 = DAT_007d2546 + _DAT_007d253e;
  _DAT_007d1f9a = DAT_007d2544 + _DAT_007d2540;
  _DAT_007d1f98 = DAT_007d2546 + _DAT_007d2542;
  DAT_007d2558 = FUN_004d5e10();
  DAT_007d2550 = DAT_007d2558;
  DAT_007d2554 = 0;
  return;
}

