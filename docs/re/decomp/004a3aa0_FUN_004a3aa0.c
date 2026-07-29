/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004a3aa0
 * Entry: 004a3aa0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004a3aa0(void)

{
  ushort uVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  char cVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  undefined4 uVar10;
  short *psVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  int iVar17;
  uint uVar18;
  uint uVar19;
  undefined8 uVar20;
  bool abStackY_8048 [32708];
  short sStack_70;
  short sStack_6e;
  short sStack_6c;
  short sStack_6a;
  short sStack_68;
  short sStack_66;
  short sStack_64;
  short sStack_62;
  undefined1 local_60 [8];
  uint local_58;
  uint local_54;
  short sStack_50;
  short sStack_4e;
  char local_4a;
  bool local_48 [4];
  uint uStack_44;
  uint uStack_40;
  char cStack_39;
  int local_38;
  uint uStack_34;
  short sStack_30;
  short sStack_2e;
  short local_2c;
  undefined1 local_2a [2];
  float fStack_28;
  float fStack_24;
  int local_1c;
  undefined1 local_18 [4];
  int iStack_14;
  
  local_4a = '\0';
  if (DAT_007354a8 != '\0') {
    return;
  }
  FUN_0046ba10();
  DAT_007dcf94 = 0;
  DAT_007dcf94 = FUN_004cf760(2000,FUN_004a51f0,&LAB_004a74f0);
  if (DAT_007dcf94 == 0) {
    return;
  }
  uVar20 = FUN_004d4510();
  uVar14 = (uint)((ulonglong)uVar20 >> 0x20);
  iVar12 = (int)uVar20;
  local_48[0] = ((uVar14 ^ 0xcb0b7942) & 0xfffffff) != 0xb947b56 || iVar12 != 0x13d11476;
  local_48[1] = ((uVar14 ^ 0xaa30db1e) & 0xfffffff) != 0x1c38b5f || iVar12 != 0x709a3940;
  local_48[2] = ((uVar14 ^ 0xe5a3c816) & 0xfffffff) != 0x6529857 || iVar12 != 0x709a3946;
  local_48[3] = ((uVar14 ^ 0x77c04b34) & 0xfffffff) != 0xee20eb1 || iVar12 != 0x278cbf5b;
  sVar7 = 0;
  while (local_48[sVar7] != false) {
    sVar7 = sVar7 + 1;
    if (3 < sVar7) goto LAB_004a3cdd;
  }
  sVar7 = 0;
  do {
    iVar12 = (int)sVar7;
    sVar7 = sVar7 + 8;
    *(undefined2 *)(DAT_005912b0 + 10 + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xc + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xe + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0x10 + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0x12 + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0x14 + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0x16 + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
    *(undefined2 *)(DAT_005912b0 + 0x18 + (*(short *)(DAT_005912a0 + 0x74) * 0xfe + iVar12) * 2) =
         0xffff;
  } while (sVar7 < 0x10);
LAB_004a3cdd:
  local_54 = (uint)DAT_005914df;
  DAT_007dcf46 = 0;
  local_58 = (uint)*(ushort *)(DAT_005912a0 + 0x6c);
  if (_DAT_005759d8 <= _DAT_005759e8) {
    _DAT_005759d8 = 1.0;
  }
  FUN_004a7e80();
  DAT_007dc744 = 0;
  if (DAT_007354a6 == '\0') {
    sVar7 = 1;
    do {
      if ((&DAT_00735404)[sVar7] != -1) {
        DAT_007dc744 = 1;
      }
      sVar7 = sVar7 + 1;
    } while (sVar7 < 0x20);
  }
  iVar17 = 0;
  local_38 = 0;
  iVar12 = 0x251c;
  iVar15 = 0;
  do {
    if ((*(char *)(DAT_005914a0 + 8 + iVar17) != '\0') &&
       (*(char *)(DAT_005914a0 + 9 + iVar17) != '\0')) {
      sVar7 = 0;
      do {
        uVar10 = FUN_004b9050(sVar7 + iVar12);
        iVar13 = (int)sVar7;
        sVar7 = sVar7 + 1;
        (&DAT_007dc3bc)[iVar15 + iVar13] = uVar10;
      } while (sVar7 < 7);
    }
    iVar17 = iVar17 + 0x208;
    iVar12 = iVar12 + 7;
    iVar15 = iVar15 + 7;
    local_38 = local_38 + 1;
  } while ((short)local_38 < 0x20);
  _DAT_007dc3b8 = 0;
  DAT_007dc740 = 0;
  sVar7 = 0;
  do {
    sVar8 = 0;
    iVar12 = 0;
    do {
      iVar15 = sVar7 * 4;
      iVar17 = sVar7 * 4;
      (&DAT_00890160)[iVar12 * 4 + iVar15] = 0;
      (&DAT_00a3e160)[iVar12 * 4 + iVar17] = 0;
      (&DAT_00890161)[iVar12 * 4 + iVar15] = 0;
      (&DAT_00a3e161)[iVar12 * 4 + iVar17] = 0;
      (&DAT_00890162)[iVar12 * 4 + iVar15] = 0;
      (&DAT_00a3e162)[iVar12 * 4 + iVar17] = 0;
      (&DAT_00890163)[iVar12 * 4 + iVar15] = 0;
      sVar8 = sVar8 + 1;
      (&DAT_00a3e163)[iVar12 * 4 + iVar17] = 0;
      iVar12 = iVar12 + 0x35c;
    } while (sVar8 < 0x200);
    sVar7 = sVar7 + 1;
  } while (sVar7 < 0x35c);
  FUN_004aa980();
  if (((*(short *)(DAT_005912a0 + 0x6a) == 3) && (*(short *)(DAT_005912a0 + 0x6c) != -1)) &&
     (DAT_007d4c0a == '\0')) {
    DAT_007dcf8a = FUN_0046b920((int)*(short *)(DAT_005912b0 + 10 +
                                               (*(short *)(DAT_005912a0 + 0x74) * 0xfe +
                                               (int)*(short *)(DAT_005912a0 + 0x6c)) * 2));
  }
  else {
    DAT_007dcf8a = *(undefined2 *)(DAT_005912a0 + 0x74);
  }
  FUN_004a74e0();
  DAT_007dc73c = FUN_004b9050(0x213d);
  uVar10 = FUN_004d17b0(DAT_007dcf94,DAT_00596d1c);
  FUN_00461bc0(uVar10);
  uVar10 = FUN_004d17b0(DAT_007dcf94);
  FUN_0046e8b0(uVar10);
  FUN_00477c70(DAT_00596d10);
  FUN_004d17a0(DAT_007dcf94);
  FUN_004b68d0(0xff7f,0);
  FUN_004cfdb0(DAT_007dcf94);
  FUN_004a51f0();
  FUN_004d17b0(DAT_007dcf94);
  FUN_004d17b0(DAT_007dcf94);
  FUN_004a51e0();
  FUN_004cf960(DAT_007dcf94,3,local_2a,local_18,local_60);
  if (DAT_005914df != 0) {
    FUN_004a9d10(local_60);
  }
  do {
    if (DAT_00596d39 != '\0') {
      local_4a = '\x01';
    }
    FUN_00492f10(DAT_007dcf94,&LAB_004a74f0,&local_2c,0);
    if (local_2c == 1) {
      local_4a = '\x01';
    }
    if (local_2c == 7) {
      DAT_005979a0 = 0;
      FUN_0046ba10();
    }
    if (local_2c == 9) {
      DAT_005914df = DAT_005914df == 0;
      FUN_004cfc60(DAT_007dcf94,9);
      FUN_004cfc60(DAT_007dcf94,3);
      if (DAT_005914df != 0) {
        FUN_00872550();
        return;
      }
    }
    if ((local_2c == 4) && (DAT_007dc743 != '\0')) {
      _DAT_005759d8 = _DAT_005759d8 * _DAT_005759f0;
      FUN_004cfc60(DAT_007dcf94,2);
      FUN_004cfc60(DAT_007dcf94,3);
      FUN_004cfc60(DAT_007dcf94,4);
      FUN_004cfc60(DAT_007dcf94,5);
      FUN_004cfc60(DAT_007dcf94,6);
      FUN_004a74e0();
      if (DAT_005914df != 0) {
        FUN_004a9d10(local_60);
      }
    }
    if ((local_2c == 5) && (DAT_007dc742 != '\0')) {
      _DAT_005759d8 = _DAT_005759d8 * _DAT_005759f8;
      FUN_004cfc60(DAT_007dcf94,2);
      FUN_004cfc60(DAT_007dcf94,3);
      FUN_004cfc60(DAT_007dcf94,4);
      FUN_004cfc60(DAT_007dcf94,5);
      FUN_004cfc60(DAT_007dcf94,6);
      FUN_004a74e0();
      if (DAT_005914df != 0) {
        FUN_004a9d10(local_60);
      }
    }
    if (local_2c == 8) {
      sVar7 = 1;
      do {
        sVar8 = sVar7 + 6;
        (&DAT_00735404)[sVar7] = 0xffff;
        (&DAT_00735406)[sVar7] = 0xffff;
        (&DAT_00735408)[sVar7] = 0xffff;
        (&DAT_0073540a)[sVar7] = 0xffff;
        (&DAT_0073540c)[sVar7] = 0xffff;
        (&DAT_0073540e)[sVar7] = 0xffff;
        sVar7 = sVar8;
      } while (sVar8 < 0x1a);
      (&DAT_00735404)[sVar8] = 0xffff;
      DAT_00735404 = *(short *)(DAT_005912a0 + 0x74);
      local_1c = 1;
      DAT_007dc744 = 0;
      FUN_004cfc60(DAT_007dcf94,3);
      FUN_004cfc60(DAT_007dcf94,6);
      FUN_004cfc60(DAT_007dcf94,8);
      FUN_004a51f0();
      *(undefined2 *)(DAT_005912a0 + 0x6c) = 0xffff;
      DAT_00596d20 = 1;
      FUN_0045d320();
    }
    if (local_2c == 10) {
      FUN_004aab30();
    }
    if (local_2c == 3) {
      FUN_004d17e0(&sStack_30);
      FUN_004cf960(DAT_007dcf94,3,local_2a,local_18,&sStack_70);
      iVar12 = 0;
      iVar15 = 0;
      local_38 = (int)(((int)(short)(sStack_6a - sStack_6e) + 1U) -
                      (uint)((uint)(int)(short)(sStack_6a - sStack_6e) < 0x80000000)) >> 1;
      uStack_34 = (int)(((int)(short)(sStack_6c - sStack_70) + 1U) -
                       (uint)((uint)(int)(short)(sStack_6c - sStack_70) < 0x80000000)) >> 1;
      uStack_40 = (int)(short)local_1c - 1;
      iStack_14 = -1;
      while (iVar17 = iStack_14, (short)iStack_14 == -1) {
        iStack_14 = -1;
        iVar17 = iStack_14;
        if (*(char *)(DAT_005912b0 + 0x1eb + iVar15) != '\0') {
          fVar2 = ((float)(sStack_6e + local_38) +
                  (float)(int)*(short *)(DAT_005912b0 + iVar15) / (float)_DAT_005759d8) -
                  (float)(int)(short)DAT_005997b4 / (float)_DAT_005759d8;
          fVar3 = fVar2 - (float)(int)ROUND(fVar2);
          if ((int)fVar2 < 0) {
            uVar1 = (ushort)(0 < (int)fVar3);
          }
          else {
            uVar1 = -(ushort)(0x80000000 < (uint)fVar3);
          }
          sStack_66 = (short)(int)ROUND(fVar2) + uVar1;
          fStack_28 = ((float)(int)((int)sStack_70 + uStack_34) +
                      (float)(int)*(short *)(DAT_005912b0 + 2 + iVar15) / (float)_DAT_005759d8) -
                      (float)(int)(short)DAT_005997b6 / (float)_DAT_005759d8;
          uStack_44 = (uint)ROUND(fStack_28);
          fStack_24 = fStack_28 - (float)(int)uStack_44;
          if ((int)fStack_28 < 0) {
            uVar1 = (ushort)(0 < (int)fStack_24);
          }
          else {
            uVar1 = -(ushort)(0x80000000 < (uint)fStack_24);
          }
          sStack_68 = (short)uStack_44 + uVar1;
          sStack_64 = sStack_68;
          sStack_62 = sStack_66;
          FUN_004b8dc0(&sStack_68,0xfffffff6,0xfffffff6);
          iVar13 = FUN_004b8e90((int)sStack_2e,(int)sStack_30,&sStack_68);
          uVar14 = uStack_44;
          iVar17 = iStack_14;
          if (iVar13 != 0) {
            cStack_39 = '\0';
            uStack_44 = uStack_44 & 0xffffff00;
            bVar4 = false;
            sVar7 = 0;
            do {
              sVar8 = (short)iVar12;
              if ((sVar8 == (&DAT_007dcf48)[sVar7]) && ((&DAT_007dcf48)[sVar7] != -1)) {
                bVar4 = true;
                break;
              }
              sVar7 = sVar7 + 1;
            } while (sVar7 < 0x20);
            if (DAT_007dcf88 == sVar8) {
              uStack_44 = CONCAT31(SUB43(uVar14,1),1);
            }
            if (((DAT_007354a6 != '\0') && (-1 < DAT_007354ce)) && (DAT_007354ce < 0x800)) {
              sVar7 = 0;
              do {
                sVar9 = *(short *)(DAT_005912a8 + 0x47e + (DAT_007354ce * 0x24c + (int)sVar7) * 2);
                if (sVar9 != -1) {
                  sVar6 = *(short *)(DAT_005912a8 + 0x14 + sVar9 * 0x498);
                  if ((sVar6 < 0) || (0x7ff < sVar6)) {
                    sVar6 = FUN_0046e790((int)sVar9);
                  }
                  sVar9 = FUN_0046b920((int)sVar6);
                  if (sVar9 == sVar8) {
                    cStack_39 = '\x01';
                    break;
                  }
                }
                sVar7 = sVar7 + 1;
              } while (sVar7 < 8);
            }
            if (((DAT_007354a6 == '\0') || (cStack_39 != '\0')) ||
               (iVar17 = iStack_14, sVar8 == *(short *)(DAT_005912a0 + 0x74))) {
              iVar17 = iVar12;
              if ((((*(char *)(DAT_005912b0 + 0x1ec + iVar15) != '\0') || (bVar4)) ||
                  ((char)uStack_44 != '\0')) || (cStack_39 != '\0')) break;
              cVar5 = FUN_00469d10(0x2a);
              if (((cVar5 == '\0') && (cVar5 = FUN_00469d10(0x36), cVar5 == '\0')) ||
                 ((short)local_1c < 2)) {
                sVar7 = *(short *)(DAT_005912a0 + 0x74);
              }
              else {
                sVar7 = (&DAT_00735404)[uStack_40];
                if ((*(short *)(DAT_005912b0 + sVar7 * 0x1fc) == *(short *)(DAT_005912b0 + iVar15))
                   && (*(short *)(DAT_005912b0 + 2 + sVar7 * 0x1fc) ==
                       *(short *)(DAT_005912b0 + 2 + iVar15))) break;
              }
              sVar9 = 0;
              uStack_44 = sVar7 * 0xfe;
              do {
                sVar7 = *(short *)(uStack_44 * 2 + DAT_005912b0 + 10 + sVar9 * 2);
                if (sVar7 != -1) {
                  iVar17 = FUN_0046b920((int)sVar7);
                  if (((short)iVar17 == sVar8) ||
                     ((iVar13 = (short)iVar17 * 0x1fc,
                      *(short *)(DAT_005912b0 + iVar13) == *(short *)(iVar15 + DAT_005912b0) &&
                      (*(short *)(DAT_005912b0 + 2 + iVar13) ==
                       *(short *)(iVar15 + 2 + DAT_005912b0))))) break;
                }
                sVar9 = sVar9 + 1;
                iVar17 = iStack_14;
              } while (sVar9 < 0x10);
            }
          }
        }
        iStack_14 = iVar17;
        iVar12 = iVar12 + 1;
        iVar15 = iVar15 + 0x1fc;
        iVar17 = iStack_14;
        if (0x7ff < (short)iVar12) break;
      }
      iStack_14 = iVar17;
      if ((short)iStack_14 != -1) {
        iStack_14 = FUN_0046b920((int)(short)iStack_14);
      }
      if ((short)iStack_14 == -1) {
        cVar5 = FUN_004b68f0();
        if (cVar5 != '\0') {
          FUN_004d17e0(&sStack_50);
          uStack_34 = (uint)DAT_005997b4;
          uStack_40 = (uint)DAT_005997b6;
          cVar5 = FUN_004b68f0();
          while (cVar5 != '\0') {
            FUN_0046e840();
            sVar8 = sStack_2e;
            sVar7 = sStack_30;
            FUN_004d17e0(&sStack_30);
            fVar2 = (float)(int)(short)(ushort)uStack_34 -
                    (float)((int)sStack_2e - (int)sStack_4e) * (float)_DAT_005759d8;
            fVar3 = fVar2 - (float)(int)ROUND(fVar2);
            if ((int)fVar2 < 0) {
              uVar1 = (ushort)(0 < (int)fVar3);
            }
            else {
              uVar1 = -(ushort)(0x80000000 < (uint)fVar3);
            }
            DAT_005997b4 = (short)(int)ROUND(fVar2) + uVar1;
            fStack_28 = (float)(int)(short)(ushort)uStack_40 -
                        (float)((int)sStack_30 - (int)sStack_50) * (float)_DAT_005759d8;
            uStack_44 = (uint)ROUND(fStack_28);
            fStack_24 = fStack_28 - (float)(int)uStack_44;
            if ((int)fStack_28 < 0) {
              uVar1 = (ushort)(0 < (int)fStack_24);
            }
            else {
              uVar1 = -(ushort)(0x80000000 < (uint)fStack_24);
            }
            DAT_005997b6 = (short)uStack_44 + uVar1;
            FUN_004a7470((int)(short)(sStack_2e - sVar8),(int)(short)(sStack_30 - sVar7));
            FUN_004d16f0(0);
            cVar5 = FUN_004b68f0();
          }
          if (DAT_005914df != 0) {
            FUN_004a9d10(local_60);
          }
          if ((DAT_005997b4 != (ushort)uStack_34) || (DAT_005997b6 != (ushort)uStack_40)) {
            FUN_004a51f0();
          }
        }
      }
      else {
        FUN_004cfc60(DAT_007dcf94,2);
        FUN_004cfc60(DAT_007dcf94,3);
        FUN_004cfc60(DAT_007dcf94,6);
        cVar5 = FUN_00469d10(0x2a);
        if (((cVar5 == '\0') && (cVar5 = FUN_00469d10(0x36), cVar5 == '\0')) ||
           (DAT_007354a6 != '\0')) {
          DAT_007dcf8a = (short)iStack_14;
          if (DAT_007d4c0a == '\0') {
            if (DAT_007354a6 == '\0') {
              sVar7 = 0;
              do {
                sVar8 = sVar7;
                sVar7 = *(short *)(DAT_005912b0 + 10 +
                                  (*(short *)(DAT_005912a0 + 0x74) * 0xfe + (int)sVar8) * 2);
                if (sVar7 != -1) {
                  sVar7 = FUN_0046b920((int)sVar7);
                  if ((short)iStack_14 == sVar7) break;
                }
                sVar7 = sVar8 + 1;
                sVar8 = -1;
              } while (sVar7 < 0x10);
              if (sVar8 == -1) {
                *(undefined2 *)(DAT_005912a0 + 0x6c) = 0xffff;
                DAT_00596d20 = 1;
                FUN_0045d320();
                FUN_004d17a0(DAT_007dcf94);
              }
              else {
                *(undefined2 *)(DAT_005912a0 + 0x6a) = 3;
                *(short *)(DAT_005912a0 + 0x6c) = sVar8;
                DAT_00596d20 = 1;
                FUN_0045d320();
                FUN_004d17a0(DAT_007dcf94);
              }
            }
            else if (cStack_39 == '\0') {
              *(undefined2 *)(DAT_005912a0 + 0x6a) = 0xffff;
              *(undefined2 *)(DAT_005912a0 + 0x6c) = 0xffff;
            }
            else {
              *(undefined2 *)(DAT_005912a0 + 0x6a) = 4;
              *(undefined2 *)(DAT_005912a0 + 0x6c) = DAT_007dcf8a;
            }
          }
        }
        else {
          FUN_004a7e80();
          local_1c = -1;
          sVar7 = FUN_0046b9b0((int)(short)iStack_14);
          sVar8 = FUN_0046b9b0((int)*(short *)(DAT_005912a0 + 0x74));
          if (sVar8 == sVar7) {
            sVar7 = 0;
            do {
              sVar8 = sVar7 + 8;
              (&DAT_00735404)[sVar7] = 0xffff;
              (&DAT_00735406)[sVar7] = 0xffff;
              (&DAT_00735408)[sVar7] = 0xffff;
              (&DAT_0073540a)[sVar7] = 0xffff;
              (&DAT_0073540c)[sVar7] = 0xffff;
              (&DAT_0073540e)[sVar7] = 0xffff;
              (&DAT_00735410)[sVar7] = 0xffff;
              (&DAT_00735412)[sVar7] = 0xffff;
              sVar7 = sVar8;
            } while (sVar8 < 0x20);
          }
          sVar7 = 1;
          do {
            if ((&DAT_00735404)[sVar7] == -1) break;
            sVar8 = FUN_0046b9b0((int)(short)iStack_14);
            sVar9 = FUN_0046b9b0((int)(&DAT_00735404)[sVar7]);
            if (sVar9 == sVar8) {
              if (sVar7 < 0x20) {
                if (8 < (short)(0x20 - sVar7)) {
                  bVar4 = false;
                  if ((sVar7 < 0x21) && (sVar7 != 0x7fff)) {
                    bVar4 = true;
                  }
                  sVar8 = sVar7;
                  if (bVar4) {
                    do {
                      sVar7 = sVar8 + 8;
                      (&DAT_00735404)[sVar8] = 0xffff;
                      (&DAT_00735406)[sVar8] = 0xffff;
                      (&DAT_00735408)[sVar8] = 0xffff;
                      (&DAT_0073540a)[sVar8] = 0xffff;
                      (&DAT_0073540c)[sVar8] = 0xffff;
                      (&DAT_0073540e)[sVar8] = 0xffff;
                      (&DAT_00735410)[sVar8] = 0xffff;
                      (&DAT_00735412)[sVar8] = 0xffff;
                      sVar8 = sVar7;
                    } while (sVar7 < 0x18);
                  }
                }
                for (; sVar7 < 0x20; sVar7 = sVar7 + 1) {
                  (&DAT_00735404)[sVar7] = 0xffff;
                }
              }
              break;
            }
            sVar7 = sVar7 + 1;
          } while (sVar7 < 0x20);
          iVar12 = 1;
          do {
            iVar15 = iVar12;
            if ((&DAT_00735404)[(short)iVar12] == -1) break;
            iVar12 = iVar12 + 1;
            iVar15 = local_1c;
          } while ((short)iVar12 < 0x20);
          local_1c = iVar15;
          if ((short)local_1c == -1) {
            if (DAT_00735404 == -1) {
              DAT_00735404 = *(short *)(DAT_005912a0 + 0x74);
            }
            local_1c = 1;
          }
          bVar4 = false;
          if ((short)local_1c < 2) {
            sVar7 = *(short *)(DAT_005912a0 + 0x74);
          }
          else {
            sVar7 = (&DAT_00735404)[(short)local_1c + -1];
            sVar8 = FUN_0046b920((int)sVar7);
            if ((sVar8 != sVar7) && (sVar8 != -1)) {
              sVar7 = sVar8;
            }
          }
          if ((0 < *(short *)(DAT_005912b0 + 0x90 + sVar7 * 0x1fc)) ||
             (*(char *)(DAT_005912b0 + 0x1ec + (short)iStack_14 * 0x1fc) != '\0')) {
            sVar8 = 0;
            do {
              sVar9 = *(short *)(sVar7 * 0x1fc + DAT_005912b0 + 10 + sVar8 * 2);
              if (sVar9 != -1) {
                sVar9 = FUN_0046b920((int)sVar9);
                if (sVar9 == (short)iStack_14) {
                  bVar4 = true;
                  break;
                }
              }
              sVar8 = sVar8 + 1;
            } while (sVar8 < 0x10);
          }
          if (0 < (short)local_1c) {
            iVar12 = (int)(short)local_1c;
            sVar7 = (&DAT_00735404)[iVar12 + -1];
            if ((-1 < sVar7) && (sVar7 < 0x800)) {
              if ((*(short *)(DAT_005912b0 + (short)iStack_14 * 0x1fc) ==
                   *(short *)(DAT_005912b0 + sVar7 * 0x1fc)) &&
                 (*(short *)(DAT_005912b0 + 2 + (short)iStack_14 * 0x1fc) ==
                  *(short *)(DAT_005912b0 + 2 + sVar7 * 0x1fc))) {
                local_1c = local_1c + -1;
                (&DAT_00735404)[iVar12 + -1] = 0xffff;
                bVar4 = false;
              }
            }
          }
          if (bVar4) {
            if ((short)local_1c == -1) {
              DAT_00735404 = *(short *)(DAT_005912a0 + 0x74);
              DAT_00735406 = (short)iStack_14;
              local_1c = 2;
            }
            else {
              if (DAT_00735404 == -1) {
                DAT_00735404 = *(short *)(DAT_005912a0 + 0x74);
              }
              iVar12 = (int)(short)local_1c;
              local_1c = local_1c + 1;
              (&DAT_00735404)[iVar12] = (short)iStack_14;
            }
            DAT_007dc744 = 1;
            FUN_004cfc60(DAT_007dcf94,3);
            FUN_004cfc60(DAT_007dcf94,6);
            FUN_004cfc60(DAT_007dcf94,8);
            FUN_0046f8e0(&DAT_00597950);
            FUN_004b6990(PTR_DAT_00575acc);
            uVar10 = FUN_004cfd30(DAT_007dcf94);
            FUN_004b6b90(uVar10);
            if (DAT_007dc73c != 0) {
              uVar10 = FUN_004cfd30(DAT_007dcf94);
              FUN_004b9070(DAT_007dc73c,uVar10);
            }
            FUN_0046f910(&DAT_00597950);
            FUN_004d17a0(DAT_007dcf94);
            FUN_0049f1f0(0xffffffff);
            DAT_007dcf8a = (short)iStack_14;
          }
        }
      }
    }
    if (local_4a != '\0') {
      sVar7 = 0;
      iVar12 = 0;
      do {
        sVar8 = 0;
        do {
          if ((&DAT_007dc3bc)[iVar12 + sVar8] != 0) {
            FUN_004b9130((&DAT_007dc3bc)[iVar12 + sVar8]);
            (&DAT_007dc3bc)[iVar12 + sVar8] = 0;
          }
          sVar8 = sVar8 + 1;
        } while (sVar8 < 7);
        sVar7 = sVar7 + 1;
        iVar12 = iVar12 + 7;
      } while (sVar7 < 0x20);
      if (DAT_007dc73c != 0) {
        FUN_004b9130(DAT_007dc73c);
        DAT_007dc73c = 0;
      }
      iVar12 = FUN_004cfd30(DAT_007dcf94);
      sVar7 = *(short *)(iVar12 + 2);
      iVar12 = FUN_004cfd30(DAT_007dcf94);
      uVar16 = (int)*(short *)(iVar12 + 6) - (int)sVar7;
      psVar11 = (short *)FUN_004cfd30(DAT_007dcf94);
      sVar7 = *psVar11;
      iVar12 = FUN_004cfd30(DAT_007dcf94);
      uVar14 = (int)*(short *)(iVar12 + 4) - (int)sVar7;
      cVar5 = FUN_00469d10((int)DAT_005914f8);
      if (cVar5 == '\0') {
        FUN_0046e8e0(DAT_007dcf94);
        DAT_007dcf94 = 0;
        FUN_00477c40(DAT_00596d10);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_004b6b90(*(int *)(DAT_00596d10 + 0x18) + 0x22);
        FUN_00477c10(DAT_00596d10);
        FUN_0046bbf0();
        FUN_004b6b90(*(int *)(DAT_00596d10 + 0x14) + 0x22);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_00477c70(DAT_00596d10);
        iVar12 = FUN_004bba90(DAT_00596d1c);
        sVar7 = *(short *)(iVar12 + 2);
        iVar12 = FUN_004bba90(DAT_00596d1c);
        uVar19 = (int)*(short *)(iVar12 + 6) - (int)sVar7;
        psVar11 = (short *)FUN_004bba90(DAT_00596d1c);
        uStack_44 = (uint)*psVar11;
        iVar12 = FUN_004bba90(DAT_00596d1c);
        uVar18 = (int)*(short *)(iVar12 + 4) - uStack_44;
        FUN_004b6990(PTR_DAT_00575acc);
        iVar15 = (int)(short)((int)((uVar14 + 1) - (uint)(uVar14 < 0x80000000)) >> 1);
        iVar12 = (int)(short)((int)((uVar18 + 1) - (uint)(uVar18 < 0x80000000)) >> 1);
        iVar13 = (int)(short)((int)((uVar16 + 1) - (uint)(uVar16 < 0x80000000)) >> 1);
        iVar17 = (int)(short)((int)((uVar19 + 1) - (uint)(uVar19 < 0x80000000)) >> 1);
        FUN_004b8d80(&sStack_68,iVar17 - iVar13,iVar12 - iVar15,iVar13 + iVar17,iVar15 + iVar12);
        psVar11 = (short *)FUN_004bba90(DAT_00596d1c);
        sStack_70 = *psVar11;
        sStack_6c = psVar11[2];
        sStack_6a = psVar11[3];
        sStack_6e = sStack_6a - (short)DAT_0088c020;
        iVar12 = FUN_004b8df0(&sStack_68,&sStack_70,&sStack_70);
        if (iVar12 != 0) {
          FUN_0045d0a0(1);
        }
        FUN_004d1810(1);
        FUN_004f1a80();
        DAT_005979a0 = 0;
        FUN_0046ba10();
        if ((DAT_007d2b78 == 0) || (DAT_007354a9 == '\0')) {
          if (DAT_007354a6 == '\0') {
            FUN_004a8080();
          }
        }
        else {
          *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_58;
        }
        if (((DAT_007d2b78 == 0) && (DAT_007354a9 == '\0')) && (DAT_005914df != (byte)local_54)) {
          FUN_004c7820();
        }
        FUN_004b68d0(7,0);
        return;
      }
      do {
        FUN_0046e840();
        cVar5 = FUN_00469d10((int)DAT_005914f8);
      } while (cVar5 != '\0');
      FUN_004a4fd0();
      return;
    }
  } while( true );
}

