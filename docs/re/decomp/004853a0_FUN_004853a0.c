/* FindDialogIds auto-export 004853a0 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004853a0(int param_1)

{
  short sVar1;
  bool bVar2;
  char cVar3;
  undefined4 uVar4;
  short local_6;
  
  if (param_1 == 0) {
    return;
  }
  DAT_007d1808 = param_1;
  FUN_0046eeb0(&DAT_007d1b0c,&DAT_006bd2cc + *(short *)(param_1 + 0x76) * 0x100);
  FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
  DAT_007d17f8 = FUN_004b9050((int)*(short *)(DAT_005912a4 + 0xa0a +
                                             *(short *)(DAT_007d1808 + 0x76) * 0xabc));
  FUN_0046ba10();
  DAT_007d17b8 = 0;
  DAT_007d17b8 = FUN_004cf760(0x3fe,FUN_00485970,&LAB_00485840);
  if (DAT_007d17b8 != 0) {
    DAT_007d17fc = FUN_004b9050(0x2141);
    uVar4 = FUN_004d17b0(DAT_007d17b8,DAT_00596d1c);
    FUN_00461bc0(uVar4);
    DAT_007d17f6 = '\0';
    DAT_007d17f7 = *(char *)(DAT_007d1808 + 0xbb) == '\0';
    sVar1 = *(short *)(DAT_005912a4 + 0xa22 + *(short *)(DAT_007d1808 + 0x76) * 0xabc);
    if (((-1 < sVar1) && (sVar1 < 0x300)) &&
       (cVar3 = FUN_00447f20(sVar1 * 0xabc + DAT_005912a4 + 0xec), cVar3 != '\0')) {
      DAT_007d17f6 = '\x01';
    }
    bVar2 = false;
    _DAT_007d1e0c = 2;
    uVar4 = FUN_004d17b0(DAT_007d17b8);
    FUN_0046e8b0(uVar4);
    FUN_004d17a0(DAT_007d17b8);
    FUN_004b68d0(0xff7f,0);
    FUN_004cfdb0(DAT_007d17b8);
    FUN_00485970();
    FUN_004d17b0(DAT_007d17b8);
    FUN_004d17b0(DAT_007d17b8);
    FUN_004b68d0(1,0);
    FUN_004b68d0(2,0);
    FUN_004b68d0(3,0);
    FUN_004b68d0(4,0);
    FUN_004b68d0(5,0);
    do {
      if (DAT_00596d39 != '\0') {
        bVar2 = true;
      }
      FUN_00492f10(DAT_007d17b8,&LAB_00485840,&local_6,0);
      if (local_6 == 1) {
        bVar2 = true;
      }
      else if (local_6 == 2) {
        FUN_00469810((int)*(short *)(DAT_007d1808 + 0x86));
        *(undefined2 *)(DAT_007d1808 + 0x9a) = 0xffff;
        *(undefined2 *)(DAT_007d1808 + 0xc8de) = 0xffff;
        *(undefined1 *)(DAT_007d1808 + 0xb9) = 1;
        *(undefined2 *)(DAT_007d1808 + 0x88) =
             *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(DAT_007d1808 + 0x76) * 0xabc);
        FUN_00402810(DAT_007d1808);
        FUN_00410670(DAT_007d1808);
        DAT_00596d22 = 1;
        bVar2 = true;
      }
      else if (local_6 == 3) {
        if ((DAT_007d17f6 != '\0') &&
           (*(bool *)(DAT_007d1808 + 0xbf) = *(char *)(DAT_007d1808 + 0xbf) == '\0',
           *(char *)(DAT_007d1808 + 0xbf) != '\0')) {
          *(undefined1 *)(DAT_007d1808 + 0xbe) = 0;
        }
      }
      else if (((local_6 == 4) && (DAT_007d17f7 != '\0')) &&
              (*(bool *)(DAT_007d1808 + 0xbe) = *(char *)(DAT_007d1808 + 0xbe) == '\0',
              *(char *)(DAT_007d1808 + 0xbe) != '\0')) {
        *(undefined1 *)(DAT_007d1808 + 0xbf) = 0;
      }
      FUN_004cfdb0(DAT_007d17b8);
    } while (!bVar2);
    if (DAT_007d17f8 != 0) {
      FUN_004b9130(DAT_007d17f8);
      DAT_007d17f8 = 0;
    }
    FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
    if (DAT_007d17f5 != '\0') {
      FUN_00469810((int)*(short *)(DAT_007d1808 + 0x86));
      *(undefined2 *)(DAT_007d1808 + 0x9a) = 0xffff;
      *(undefined2 *)(DAT_007d1808 + 0x88) =
           *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(DAT_007d1808 + 0x76) * 0xabc);
      FUN_00410670(DAT_007d1808);
      FUN_00401000(DAT_007d1808,1);
      DAT_00596d22 = 1;
    }
    FUN_0046e8e0(DAT_007d17b8);
    DAT_007d1808 = 0;
    DAT_007d17b8 = 0;
    _DAT_0073544c = 0;
    _DAT_00735448 = 0;
    if (DAT_007d17fc != 0) {
      FUN_004b9130(DAT_007d17fc);
      DAT_007d17fc = 0;
    }
    FUN_00477c70(DAT_00596d10);
    return;
  }
  return;
}

