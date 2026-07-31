/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe-009211
 * Function: FUN_0042cd10
 * Entry: 0042cd10
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0042cd10(void)

{
  short *psVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  char cVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  undefined2 uVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  bool bVar18;
  short local_14;
  
  sVar7 = 0;
  do {
    iVar13 = (&DAT_00596c64)[sVar7];
    if ((((iVar13 != 0) && (*(char *)(iVar13 + 0x14) != '\0')) && (-1 < *(int *)(iVar13 + 200))) &&
       (*(int *)(iVar13 + 200) < 0x800)) {
      FUN_00475b80(iVar13,1);
      sVar9 = *(short *)((&DAT_00596c64)[sVar7] + 200);
      iVar13 = (int)sVar9;
      iVar16 = iVar13 * 0x498;
      cVar8 = FUN_0046e3c0(DAT_005912a8 + iVar16);
      if (cVar8 == '\0') {
        bVar18 = (*(ushort *)(DAT_005912a8 + 0x34 + iVar16) & 0x80) == 0;
        sVar10 = *(short *)(DAT_005912a8 + 0xe + iVar16);
      }
      else {
        bVar18 = (*(ushort *)(DAT_005912a8 + 0x34 + iVar16) & 0x80) != 0;
        sVar10 = *(short *)(DAT_005912a8 + 0x10 + iVar16);
      }
      if ((&DAT_00596300)[sVar10] == 0) {
        FUN_004b0a30((int)sVar10);
      }
      FUN_00475f70((&DAT_00596c64)[sVar7],(&DAT_00596300)[sVar10]);
      if ((bVar18) && (1 < *(short *)(DAT_005912a8 + 0x474 + iVar16))) {
        iVar15 = iVar13 * 0x498;
        *(float *)(DAT_005912a8 + 0x490 + iVar15) =
             *(float *)(DAT_005912a8 + 0x490 + iVar15) + (float)_DAT_00735448;
        if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar15) & 0x1000) == 0) {
          if ((*(short *)(DAT_005912a8 + 0x476 + iVar16) == 0) &&
             (sVar9 = *(short *)(DAT_005912a8 + 0x472 + iVar16), 1 < sVar9)) {
            sVar9 = *(short *)(DAT_005912a8 + 0x470 + iVar15) * sVar9;
          }
          else {
            sVar9 = *(short *)(DAT_005912a8 + 0x470 + iVar16);
          }
          if ((float)(int)sVar9 <= *(float *)(DAT_005912a8 + 0x490 + iVar16)) {
            *(undefined4 *)(DAT_005912a8 + 0x490 + iVar15) = 0;
            if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar15) & 1) == 0) {
              *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) =
                   *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15);
              if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar15) & 2) == 0) {
                *(short *)(DAT_005912a8 + 0x478 + iVar15) =
                     (short)((*(short *)(DAT_005912a8 + 0x478 + iVar15) + 1) %
                            (int)*(short *)(DAT_005912a8 + 0x474 + iVar15));
              }
              else {
                do {
                  uVar12 = FUN_004683b0((int)*(short *)(iVar16 + 0x474 + DAT_005912a8));
                  iVar15 = DAT_005912a8;
                  *(undefined2 *)(iVar16 + 0x478 + DAT_005912a8) = uVar12;
                } while (*(short *)(iVar16 + 0x478 + iVar15) == *(short *)(iVar16 + 0x476 + iVar15))
                ;
              }
            }
            else if (*(short *)(DAT_005912a8 + 0x476 + iVar16) == 0) {
              *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) =
                   *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15);
              if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar15) & 2) == 0) {
                *(short *)(DAT_005912a8 + 0x478 + iVar15) =
                     (short)((*(short *)(DAT_005912a8 + 0x478 + iVar15) + 1) %
                            (int)*(short *)(DAT_005912a8 + 0x474 + iVar15));
                if (*(short *)(DAT_005912a8 + 0x478 + iVar15) == 0) {
                  psVar1 = (short *)(DAT_005912a8 + 0x478 + iVar16);
                  *psVar1 = *psVar1 + 1;
                }
              }
              else {
                do {
                  do {
                    uVar12 = FUN_004683b0((int)*(short *)(iVar16 + 0x474 + DAT_005912a8));
                    iVar15 = DAT_005912a8;
                    *(undefined2 *)(iVar16 + 0x478 + DAT_005912a8) = uVar12;
                    sVar9 = *(short *)(iVar16 + 0x478 + iVar15);
                  } while (sVar9 == 0);
                } while (sVar9 == *(short *)(iVar16 + 0x476 + DAT_005912a8));
              }
            }
            else {
              *(undefined2 *)(DAT_005912a8 + 0x476 + iVar16) = 0;
            }
            FUN_00475830((&DAT_00596c64)[sVar7],(int)*(short *)(DAT_005912a8 + 0x476 + iVar16));
          }
        }
        else {
          bVar18 = false;
          local_14 = *(short *)(DAT_005912a8 + 0x26 + iVar16);
          if ((local_14 < 1) || (*(short *)(DAT_005912a8 + 0x474 + iVar15) + -1 <= (int)local_14)) {
            uVar14 = (uint)*(short *)(DAT_005912a8 + 0x474 + iVar16);
            local_14 = (short)((int)((uVar14 + 1) - (uint)(uVar14 < 0x80000000)) >> 1);
          }
          if ((DAT_00597a10 == sVar9) && (0 < DAT_00597a0e)) {
            bVar18 = true;
          }
          else {
            sVar10 = 1;
            iVar17 = 0xc948;
            do {
              if ((*(char *)(DAT_005912a0 + 0xb8 + iVar17) != '\0') &&
                 (cVar8 = FUN_004687b0(DAT_005912a0 + iVar17), cVar8 == '\0')) {
                cVar8 = FUN_004159c0(DAT_005912a0 + iVar17);
                if ((cVar8 != '\0') && (sVar9 == *(short *)(DAT_005912a0 + 0x6c + iVar17))) {
                  bVar18 = true;
                  break;
                }
                cVar8 = FUN_00415ad0(DAT_005912a0 + iVar17,(int)sVar9);
                if (cVar8 != '\0') {
                  sVar11 = FUN_00462390((&DAT_00596c64)[sVar7]);
                  sVar11 = sVar11 * 2;
                  if (local_14 <= *(short *)(iVar16 + 0x476 + DAT_005912a8)) {
                    fVar2 = (float)(int)sVar11 * (float)_DAT_005753a8;
                    fVar3 = fVar2 - (float)(int)ROUND(fVar2);
                    sVar11 = (short)(int)ROUND(fVar2);
                    if ((int)fVar2 < 0) {
                      sVar11 = sVar11 + (ushort)(0 < (int)fVar3);
                    }
                    else {
                      sVar11 = sVar11 - (ushort)(0x80000000 < (uint)fVar3);
                    }
                  }
                  if ((ABS(*(float *)(DAT_005912a0 + 0x18 + iVar17) -
                           (float)(int)*(short *)(iVar16 + 4 + DAT_005912a8)) < (float)(int)sVar11)
                     && (ABS(*(float *)(DAT_005912a0 + 0x1c + iVar17) -
                             (float)(int)*(short *)(iVar16 + 6 + DAT_005912a8)) < (float)(int)sVar11
                        )) {
                    bVar18 = true;
                    break;
                  }
                }
              }
              iVar17 = iVar17 + 0xc948;
              sVar10 = sVar10 + 1;
            } while (sVar10 < 0x40);
          }
          if (bVar18) {
            if ((local_14 == *(short *)(DAT_005912a8 + 0x476 + iVar16)) &&
               (sVar9 = *(short *)(DAT_005912a8 + 0x472 + iVar16), 1 < sVar9)) {
              sVar9 = *(short *)(DAT_005912a8 + 0x470 + iVar15) * sVar9;
            }
            else {
              sVar9 = *(short *)(DAT_005912a8 + 0x470 + iVar16);
            }
            if ((float)(int)sVar9 <= *(float *)(DAT_005912a8 + 0x490 + iVar16)) {
              *(undefined4 *)(DAT_005912a8 + 0x490 + iVar15) = 0;
              sVar9 = *(short *)(DAT_005912a8 + 0x476 + iVar15);
              if (sVar9 < local_14) {
                psVar1 = (short *)(DAT_005912a8 + 0x476 + iVar15);
                *psVar1 = *psVar1 + 1;
                *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15) =
                     *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15);
              }
              else if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar16) & 1) == 0) {
                *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) =
                     *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15);
                if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar15) & 2) == 0) {
                  *(short *)(DAT_005912a8 + 0x478 + iVar15) =
                       (short)((*(short *)(DAT_005912a8 + 0x478 + iVar15) + 1) %
                              (int)*(short *)(DAT_005912a8 + 0x474 + iVar15));
                  if (*(short *)(DAT_005912a8 + 0x478 + iVar15) < local_14) {
                    *(short *)(DAT_005912a8 + 0x478 + iVar16) = local_14;
                  }
                }
                else {
                  do {
                    sVar9 = FUN_004683b0((int)(short)(*(short *)(iVar16 + 0x474 + DAT_005912a8) -
                                                     local_14));
                    iVar15 = DAT_005912a8;
                    *(short *)(iVar16 + 0x478 + DAT_005912a8) = sVar9 + local_14;
                  } while (*(short *)(iVar16 + 0x478 + iVar15) ==
                           *(short *)(iVar16 + 0x476 + iVar15));
                }
              }
              else if (local_14 == sVar9) {
                *(undefined2 *)(DAT_005912a8 + 0x476 + iVar15) =
                     *(undefined2 *)(DAT_005912a8 + 0x478 + iVar15);
                if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar15) & 2) == 0) {
                  *(short *)(DAT_005912a8 + 0x478 + iVar15) =
                       (short)((*(short *)(DAT_005912a8 + 0x478 + iVar15) + 1) %
                              (int)*(short *)(DAT_005912a8 + 0x474 + iVar15));
                  if (*(short *)(DAT_005912a8 + 0x478 + iVar15) < local_14) {
                    *(short *)(DAT_005912a8 + 0x478 + iVar16) = local_14 + 1;
                  }
                }
                else {
                  do {
                    do {
                      sVar9 = FUN_004683b0((int)(short)(*(short *)(iVar16 + 0x474 + DAT_005912a8) -
                                                       local_14));
                      iVar15 = DAT_005912a8;
                      *(short *)(iVar16 + 0x478 + DAT_005912a8) = sVar9 + local_14;
                      sVar9 = *(short *)(iVar16 + 0x478 + iVar15);
                    } while (local_14 == sVar9);
                  } while (sVar9 == *(short *)(iVar16 + 0x476 + DAT_005912a8));
                }
              }
              else {
                *(short *)(DAT_005912a8 + 0x476 + iVar16) = local_14;
              }
            }
          }
          else if ((float)(int)*(short *)(DAT_005912a8 + 0x470 + iVar15) <=
                   *(float *)(DAT_005912a8 + 0x490 + iVar15)) {
            *(undefined4 *)(DAT_005912a8 + 0x490 + iVar15) = 0;
            sVar9 = *(short *)(DAT_005912a8 + 0x476 + iVar15);
            if (sVar9 < local_14) {
              if (0 < sVar9) {
                psVar1 = (short *)(DAT_005912a8 + 0x476 + iVar16);
                *psVar1 = *psVar1 + -1;
              }
            }
            else if ((*(ushort *)(DAT_005912a8 + 0x34 + iVar16) & 2) == 0) {
              if ((int)sVar9 < *(short *)(DAT_005912a8 + 0x474 + iVar15) + -1) {
                psVar1 = (short *)(DAT_005912a8 + 0x476 + iVar16);
                *psVar1 = *psVar1 + 1;
              }
              else {
                *(short *)(DAT_005912a8 + 0x476 + iVar16) = local_14 + -1;
              }
            }
            else {
              *(short *)(DAT_005912a8 + 0x476 + iVar16) = local_14 + -1;
            }
          }
          FUN_00475830((&DAT_00596c64)[sVar7],(int)*(short *)(DAT_005912a8 + 0x476 + iVar16));
        }
      }
      else {
        FUN_00475830((&DAT_00596c64)[sVar7],0);
      }
      sVar9 = FUN_00462390((&DAT_00596c64)[sVar7]);
      sVar10 = FUN_004623d0((&DAT_00596c64)[sVar7]);
      *(undefined2 *)((&DAT_00596c64)[sVar7] + 0xa2) = 0;
      *(undefined2 *)((&DAT_00596c64)[sVar7] + 0xa4) = 0;
      *(undefined2 *)((&DAT_00596c64)[sVar7] + 0xa6) = 0;
      *(undefined2 *)((&DAT_00596c64)[sVar7] + 0xa8) = 0;
      iVar13 = iVar13 * 0x498;
      FUN_00438db0((int)*(short *)(DAT_005912a8 + 4 + iVar13),
                   (int)*(short *)(DAT_005912a8 + 6 + iVar13),(&DAT_00596c64)[sVar7]);
      fVar2 = (float)(int)*(short *)(DAT_005912a8 + 6 + iVar13) - *(float *)(DAT_005912a0 + 0x1c);
      fVar3 = fVar2 - (float)(int)ROUND(fVar2);
      if ((int)fVar2 < 0) {
        uVar5 = (ushort)(0 < (int)fVar3);
      }
      else {
        uVar5 = -(ushort)(0x80000000 < (uint)fVar3);
      }
      fVar3 = (float)(int)*(short *)(DAT_005912a8 + 4 + iVar13) - *(float *)(DAT_005912a0 + 0x18);
      fVar4 = fVar3 - (float)(int)ROUND(fVar3);
      if ((int)fVar3 < 0) {
        uVar6 = (ushort)(0 < (int)fVar4);
      }
      else {
        uVar6 = -(ushort)(0x80000000 < (uint)fVar4);
      }
      FUN_00475af0((&DAT_00596c64)[sVar7],
                   (int)(short)(((short)(int)ROUND(fVar3) + uVar6 + DAT_005997b8) -
                               (short)((int)(((int)sVar9 + 1U) -
                                            (uint)((uint)(int)sVar9 < 0x80000000)) >> 1)),
                   (int)(short)(((short)(int)ROUND(fVar2) + uVar5 + DAT_005997ba) -
                               (short)((int)(((int)sVar10 + 1U) -
                                            (uint)((uint)(int)sVar10 < 0x80000000)) >> 1)));
    }
    sVar7 = sVar7 + 1;
    if (0xf < sVar7) {
      return;
    }
  } while( true );
}

