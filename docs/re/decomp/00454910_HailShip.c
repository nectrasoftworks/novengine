/* radio hail auto-export 00454910 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00454910(void)

{
  uint uVar1;
  bool bVar2;
  short sVar3;
  int iVar4;
  char cVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  undefined1 local_110 [256];
  
  iVar4 = DAT_005912a0;
  cVar5 = FUN_0046c7a0(DAT_005912a0);
  if (((cVar5 != '\0') || (cVar5 = FUN_004688e0(iVar4), cVar5 != '\0')) ||
     (DAT_00575538 < *(float *)(iVar4 + 0x50))) {
    FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
  }
  else if (((*(short *)(iVar4 + 0x70) == -1) || (cVar5 = FUN_00469ca0(0x38), cVar5 != '\0')) ||
          (cVar5 = FUN_00469ca0(0x6f), cVar5 != '\0')) {
    if ((*(short *)(iVar4 + 0x6a) == 2) && (*(short *)(iVar4 + 0x6c) != -1)) {
      iVar8 = *(short *)(iVar4 + 0x6c) * 0x498;
      uVar1 = *(uint *)(iVar8 + 0x30 + DAT_005912a8);
      cVar5 = FUN_0046e3f0(iVar8 + DAT_005912a8);
      iVar8 = *(short *)(iVar4 + 0x6c) * 0x498;
      if ((*(char *)(iVar8 + 0x44 + DAT_005912a8) == '\0') ||
         ((*(ushort *)(iVar8 + 0x34 + DAT_005912a8) & 0x3000) != 0 ||
          (cVar5 == '\0' || (uVar1 & 0x20) != 0))) {
        FUN_0046aad0(DAT_0059156c,5,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(local_110,0x7d2,0x35);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
      else {
        FUN_0046ef80();
        FUN_0046a870();
        FUN_0046ba10();
        FUN_00480030((int)*(short *)(iVar4 + 0x6c));
        FUN_0045c7a0();
      }
    }
    else {
      FUN_0046aad0(DAT_0059156c,5,(int)DAT_007353f2,(int)DAT_007353f2);
    }
  }
  else {
    iVar8 = *(short *)(iVar4 + 0x70) * 0xc948;
    if (DAT_00575538 < *(float *)(iVar8 + 0x50 + DAT_005912a0)) {
      cVar5 = FUN_004687b0(DAT_005912a0 + iVar8);
      if (cVar5 == '\0') {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(local_110,0x7d2,0x36);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
      else {
        FUN_0046aad0(DAT_0059156c,5,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(local_110,0x7d2,0x35);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
    }
    else {
      bVar2 = true;
      if ((*(short *)(iVar8 + 0x9a + DAT_005912a0) != 0) ||
         (*(short *)(iVar8 + 0xc8d2 + DAT_005912a0) != -1)) {
        sVar6 = *(short *)(iVar8 + 0x98 + DAT_005912a0);
        if ((sVar6 != -1) && ((*(ushort *)(DAT_005912d0 + 0x20 + sVar6 * 0x88) & 0x400) != 0)) {
          bVar2 = false;
        }
        sVar6 = *(short *)(DAT_005912a4 + 0x9f6 + *(short *)(iVar8 + 0x76 + DAT_005912a0) * 0xabc);
        if ((sVar6 != -1) && ((*(ushort *)(DAT_005912d0 + 0x20 + sVar6 * 0x88) & 0x400) != 0)) {
          bVar2 = false;
        }
      }
      if (*(short *)(iVar8 + 0x76 + DAT_005912a0) == 0x2ff) {
        bVar2 = false;
      }
      cVar5 = FUN_004687b0(DAT_005912a0 + iVar8);
      if (cVar5 != '\0') {
        bVar2 = false;
      }
      sVar6 = *(short *)(DAT_005912a0 + 0xc8d0 + *(short *)(iVar4 + 0x70) * 0xc948);
      if (sVar6 == 0x3ff) {
        bVar2 = false;
      }
      if (bVar2) {
        if (sVar6 == -1) {
          FUN_0046ef80();
          FUN_0046a870();
          FUN_0046ba10();
          FUN_0047e470((int)*(short *)(iVar4 + 0x70));
          FUN_0045c7a0();
        }
        else if (*(short *)(sVar6 * 0x794 + 0x10 + DAT_005912d4) == -1) {
          FUN_0046ef80();
          FUN_0046a870();
          FUN_0046ba10();
          FUN_0047e470((int)*(short *)(iVar4 + 0x70));
          FUN_0045c7a0();
        }
        else if ((*(ushort *)(sVar6 * 0x794 + 0x14 + DAT_005912d4) & 0x200) == 0) {
          DAT_00773eea = 1;
          DAT_0077430e = *(undefined2 *)(iVar4 + 0x70);
          cVar5 = FUN_00441b40((int)*(short *)(DAT_005912d4 + 0x10 +
                                              *(short *)(DAT_005912a0 + 0xc8d0 +
                                                        *(short *)(iVar4 + 0x70) * 0xc948) * 0x794),
                               1);
          if (cVar5 == '\0') {
            FUN_0046ef80();
            FUN_0046a870();
            FUN_0046ba10();
            FUN_0047e470((int)*(short *)(iVar4 + 0x70));
            FUN_0045c7a0();
          }
          else {
            FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
            FUN_0046ef80();
            FUN_0046a870();
            FUN_0046ba10();
            sVar6 = FUN_00442510((int)*(short *)(DAT_005912d4 + 0x10 +
                                                *(short *)(DAT_005912a0 + 0xc8d0 +
                                                          *(short *)(iVar4 + 0x70) * 0xc948) * 0x794
                                                ));
            FUN_0045c7a0();
            FUN_0046a870();
            if (sVar6 == 1) {
              iVar8 = *(short *)(DAT_005912a0 + 0xc8d0 + *(short *)(iVar4 + 0x70) * 0xc948) * 0x794;
              if ((*(ushort *)(iVar8 + 0x14 + DAT_005912d4) & 0x100) != 0) {
                *(undefined1 *)(iVar8 + 0x620 + DAT_005912d4) = 0;
              }
              iVar8 = *(short *)(iVar4 + 0x70) * 0xc948;
              if ((*(ushort *)
                    (DAT_005912d4 + 0x14 + *(short *)(iVar8 + 0xc8d0 + DAT_005912a0) * 0x794) &
                  0x800) != 0) {
                FUN_00410670(DAT_005912a0 + iVar8);
              }
              sVar6 = 0;
              iVar7 = 0;
              iVar8 = 0;
              do {
                if ((*(char *)(DAT_005914b8 + iVar7) != '\0') &&
                   (sVar3 = sVar6,
                   *(short *)(DAT_005914b4 + 0x4d + iVar8) ==
                   *(short *)(DAT_005912d4 + 0x10 +
                             *(short *)(DAT_005912a0 + 0xc8d0 + *(short *)(iVar4 + 0x70) * 0xc948) *
                             0x794))) break;
                sVar6 = sVar6 + 1;
                iVar7 = iVar7 + 0x14;
                iVar8 = iVar8 + 0x8e6;
                sVar3 = -1;
              } while (sVar6 < 0x10);
              if ((((-1 < sVar3) &&
                   (iVar8 = *(short *)(iVar4 + 0x70) * 0xc948,
                   (*(ushort *)
                     (DAT_005912d4 + 0x14 + *(short *)(iVar8 + 0xc8d0 + DAT_005912a0) * 0x794) &
                   0x40) != 0)) &&
                  (iVar7 = sVar3 * 0x8e6, *(short *)(iVar7 + 6 + DAT_005914b4) == 1)) &&
                 (sVar6 = FUN_0041cf40((int)*(short *)(iVar7 + 8 + DAT_005914b4),
                                       (int)*(short *)(iVar8 + 0x76 + DAT_005912a0),
                                       (int)*(short *)(DAT_005912a0 + 0x74),(int)sVar3), sVar6 != -1
                 )) {
                iVar8 = sVar6 * 0xc948;
                *(undefined4 *)(iVar8 + 0x18 + DAT_005912a0) =
                     *(undefined4 *)(DAT_005912a0 + 0x18 + *(short *)(iVar4 + 0x70) * 0xc948);
                *(undefined4 *)(iVar8 + 0x1c + DAT_005912a0) =
                     *(undefined4 *)(DAT_005912a0 + 0x1c + *(short *)(iVar4 + 0x70) * 0xc948);
                *(undefined4 *)(iVar8 + 0x20 + DAT_005912a0) =
                     *(undefined4 *)(DAT_005912a0 + 0x20 + *(short *)(iVar4 + 0x70) * 0xc948);
                *(undefined4 *)(iVar8 + 0x24 + DAT_005912a0) =
                     *(undefined4 *)(DAT_005912a0 + 0x24 + *(short *)(iVar4 + 0x70) * 0xc948);
                *(undefined4 *)(iVar8 + 0x44 + DAT_005912a0) =
                     *(undefined4 *)(DAT_005912a0 + 0x44 + *(short *)(iVar4 + 0x70) * 0xc948);
                if (*(short *)(iVar7 + 10 + DAT_005914b4) == 3) {
                  FUN_00410d10(DAT_005912a0 + iVar8);
                }
                *(undefined1 *)(DAT_005912a0 + 0xb8 + *(short *)(iVar4 + 0x70) * 0xc948) = 0;
                *(short *)(iVar4 + 0x70) = sVar6;
                _DAT_00735494 = 0;
                DAT_00596d26 = 1;
              }
            }
          }
          DAT_00773eea = 0;
          DAT_0077430e = *(undefined2 *)(iVar4 + 0x70);
        }
        else {
          FUN_0046ef80();
          FUN_0046a870();
          FUN_0046ba10();
          FUN_0047e470((int)*(short *)(iVar4 + 0x70));
          FUN_0045c7a0();
        }
        FUN_0045d0a0(1);
        FUN_0047e430(0);
      }
      else {
        FUN_0046aad0(DAT_0059156c,5,(int)DAT_007353f2,(int)DAT_007353f2);
        FUN_004b8ca0(local_110,0x7d2,0x35);
        FUN_0047e2d0(local_110,0xf0,0,0xc,&DAT_00733b44,0,0);
      }
    }
  }
  return;
}

