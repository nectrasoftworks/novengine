/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00446150
 * Entry: 00446150
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_00446150(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  bool bVar3;
  undefined4 uVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  short local_12;
  
  bVar3 = false;
  if (DAT_007354a8 != '\0') {
    return;
  }
  FUN_0046aad0(DAT_00591564,1,(int)DAT_007353f2,(int)DAT_007353f2);
  DAT_00774ae8 = 0;
  DAT_00774ae8 = FUN_004cf760(0x3f4,FUN_00446e00,FUN_00446770);
  if (DAT_00774ae8 == 0) {
    return;
  }
  DAT_007742e4 = FUN_004b9050(0x2145);
  uVar4 = FUN_004d17b0(DAT_00774ae8,DAT_00596d1c);
  FUN_00461bc0(uVar4);
  uVar4 = FUN_004d17b0(DAT_00774ae8);
  FUN_0046e8b0(uVar4);
  FUN_004d17a0(DAT_00774ae8);
  FUN_004b68d0(0xff7f,0);
  FUN_004cfdb0(DAT_00774ae8);
  FUN_00445dc0();
  DAT_0077430c = 0;
  FUN_004c6d50(&DAT_00774af4,(int)*(short *)(DAT_005914b4 + 0x37 + DAT_007742e8 * 0x8e6));
  FUN_004444f0(0,(int)(&DAT_007742e8)[DAT_0077430c]);
  DAT_00773eeb = *(undefined1 *)(DAT_005914b4 + 0x32 + (&DAT_007742e8)[DAT_0077430c] * 0x8e6);
  FUN_00446e00();
  FUN_004d17b0(DAT_00774ae8);
  FUN_004d17b0(DAT_00774ae8);
  do {
    if (DAT_00596d39 != '\0') {
      bVar3 = true;
    }
    FUN_00492f10(DAT_00774ae8,FUN_00446770,&local_12,0);
    if (local_12 == 1) {
      bVar3 = true;
    }
    if ((local_12 == 6) && (DAT_00774ae4 == 0)) {
      DAT_007dcf88 = 0xffff;
      DAT_007dc745 = 0;
      if ((DAT_0077430c != -1) &&
         (iVar6 = (&DAT_007742e8)[DAT_0077430c] * 0x8e6,
         (*(ushort *)(DAT_005914b4 + 0x55 + iVar6) & 0x100) != 0)) {
        if (*(short *)(DAT_005914b4 + iVar6) == -1) {
          sVar5 = *(short *)(DAT_005914b4 + 4 + iVar6);
          if (sVar5 != -1) {
            DAT_007dcf88 = *(undefined2 *)(DAT_005912a8 + 0x14 + sVar5 * 0x498);
          }
        }
        else {
          DAT_007dcf88 = *(undefined2 *)
                          (DAT_005912a8 + 0x14 + *(short *)(DAT_005914b4 + iVar6) * 0x498);
        }
      }
      uVar1 = *(undefined2 *)(DAT_005912a0 + 0x6c);
      uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6a);
      DAT_007354a6 = 0;
      FUN_004a3aa0();
      if (DAT_00774ae4 != 0) {
        *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar1;
        *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar2;
      }
      if (DAT_007d2b78 != 0) {
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00492c40();
      }
      DAT_007dcf88 = 0xffff;
      DAT_007dc745 = 1;
      FUN_004d17a0(DAT_00774ae8);
      FUN_004cfdb0(DAT_00774ae8);
      FUN_00446e00();
    }
    if (local_12 == 5) {
      if (DAT_0077430c == -1) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004a1520(0xffffffff);
      }
      else {
        sVar5 = (&DAT_007742e8)[DAT_0077430c];
        iVar6 = sVar5 * 0x8e6;
        if (*(char *)(DAT_005914b4 + 0x32 + iVar6) != '\0') {
          if (((*(ushort *)(DAT_005914b4 + 0x55 + iVar6) & 0x40) != 0) &&
             (*(short *)(DAT_005914b4 + 0x1c + iVar6) != -1)) {
            sVar8 = 0;
            iVar6 = 0;
            do {
              if (*(short *)(DAT_005912b0 + 8 + iVar6) ==
                  *(short *)(DAT_005914b4 + 0x1c + sVar5 * 0x8e6)) {
                (&DAT_00733bc8)[sVar8] =
                     (&DAT_00733bc8)[sVar8] + *(short *)(DAT_005914b4 + 0x1e + sVar5 * 0x8e6) * -5;
              }
              sVar8 = sVar8 + 1;
              iVar6 = iVar6 + 0x1fc;
            } while (sVar8 < 0x800);
          }
          FUN_00440aa0((int)sVar5,1);
          sVar8 = 0;
          sVar5 = 0;
          iVar6 = 0;
          do {
            if (*(char *)(DAT_005914b8 + iVar6) != '\0') {
              sVar8 = sVar8 + 1;
            }
            sVar5 = sVar5 + 1;
            iVar6 = iVar6 + 0x14;
          } while (sVar5 < 0x10);
          if (sVar8 < 1) {
            bVar3 = true;
          }
          else {
            if (DAT_00774af0 != (int *)0x0) {
              FUN_004d1b40(DAT_00774af0);
            }
            FUN_00445dc0();
            DAT_0077430c = -1;
            FUN_004cfdb0(DAT_00774ae8);
            sVar5 = 0;
            if (0 < *(short *)(*DAT_00774af0 + 0x10)) {
              do {
                FUN_004d1cd0(0,sVar5,DAT_00774af0);
                sVar5 = sVar5 + 1;
              } while (sVar5 < *(short *)(*DAT_00774af0 + 0x10));
            }
            FUN_004d1d40(DAT_00774af0);
            sVar5 = 0;
            do {
              sVar8 = sVar5 + 8;
              (&DAT_007742e8)[sVar5] = 0xffff;
              (&DAT_007742ea)[sVar5] = 0xffff;
              (&DAT_007742ec)[sVar5] = 0xffff;
              (&DAT_007742ee)[sVar5] = 0xffff;
              (&DAT_007742f0)[sVar5] = 0xffff;
              (&DAT_007742f2)[sVar5] = 0xffff;
              (&DAT_007742f4)[sVar5] = 0xffff;
              (&DAT_007742f6)[sVar5] = 0xffff;
              sVar5 = sVar8;
            } while (sVar8 < 0x10);
            sVar5 = 0;
            sVar8 = 0;
            iVar6 = 0;
            do {
              if (*(char *)(DAT_005914b8 + iVar6) != '\0') {
                iVar7 = (int)sVar5;
                sVar5 = sVar5 + 1;
                (&DAT_007742e8)[iVar7] = sVar8;
              }
              sVar8 = sVar8 + 1;
              iVar6 = iVar6 + 0x14;
            } while (sVar8 < 0x10);
          }
          FUN_004612c0();
          FUN_004d17a0(DAT_00774ae8);
        }
      }
    }
  } while (!bVar3);
  if (DAT_00774af0 != (int *)0x0) {
    FUN_004d1b40(DAT_00774af0);
  }
  FUN_004cfd30(DAT_00774ae8);
  FUN_004cfd30(DAT_00774ae8);
  FUN_004cfd30(DAT_00774ae8);
  FUN_004cfd30(DAT_00774ae8);
  FUN_0046e8e0(DAT_00774ae8);
  DAT_00774ae8 = 0;
  if (DAT_007742e4 != 0) {
    FUN_004b9130(DAT_007742e4);
    DAT_007742e4 = 0;
  }
  FUN_004d1810(1);
  FUN_0046aad0(DAT_00591568,1,(int)DAT_007353f2,(int)DAT_007353f2);
  return;
}

