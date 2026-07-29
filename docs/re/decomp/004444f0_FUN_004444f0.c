/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004444f0
 * Entry: 004444f0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004444f0(char param_1,short param_2)

{
  short sVar1;
  char cVar2;
  char cVar3;
  short sVar4;
  undefined4 *puVar5;
  bool bVar6;
  short sVar7;
  uint uVar8;
  short sVar9;
  short sVar10;
  undefined4 uVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  short unaff_BP;
  char *pcVar15;
  char *pcVar16;
  undefined1 *puVar17;
  char *pcVar18;
  char *pcVar19;
  undefined1 *puVar20;
  char acStackY_80a4 [31260];
  undefined1 local_670 [64];
  undefined1 local_630 [64];
  undefined1 local_5f0 [64];
  undefined1 local_5b0 [64];
  undefined1 local_570 [64];
  undefined1 local_530 [256];
  undefined1 local_430 [64];
  undefined1 local_3f0 [64];
  undefined1 local_3b0 [64];
  undefined1 local_370 [64];
  undefined1 local_330 [64];
  undefined1 local_2f0 [64];
  undefined1 local_2b0 [128];
  undefined1 local_230 [64];
  undefined1 local_1f0 [64];
  undefined1 local_1b0 [64];
  float local_170;
  float local_16c;
  char local_164 [64];
  char local_124 [64];
  char local_e4 [64];
  char local_a4 [64];
  char local_64 [64];
  int local_24;
  int local_20;
  int local_1c;
  uint local_18;
  int local_14;
  
  DAT_00776af8 = (undefined4 *)0x0;
  uVar11 = FUN_004eedb0(&DAT_00774af4,0);
  DAT_00776af8 = (undefined4 *)FUN_004d82d0(uVar11);
  if (DAT_00776af8 == (undefined4 *)0x0) {
    return;
  }
  uVar11 = FUN_004d8ae0(DAT_00776af8);
  FUN_004eeea0(*DAT_00776af8,&DAT_00774af4,uVar11);
  sVar9 = 0;
  do {
    *(undefined1 *)((int)&DAT_00774af4 + (int)sVar9) = 0;
    *(undefined1 *)((int)&DAT_00774af4 + (int)(short)(sVar9 + 1)) = 0;
    *(undefined1 *)((int)&DAT_00774af4 + (int)(short)(sVar9 + 2)) = 0;
    *(undefined1 *)((int)&DAT_00774af4 + (int)(short)(sVar9 + 3)) = 0;
    sVar10 = sVar9 + 6;
    sVar4 = sVar9 + 7;
    *(undefined1 *)((int)&DAT_00774af4 + (int)(short)(sVar9 + 4)) = 0;
    *(undefined1 *)((int)&DAT_00774af4 + (int)(short)(sVar9 + 5)) = 0;
    sVar9 = sVar9 + 8;
    *(undefined1 *)((int)&DAT_00774af4 + (int)sVar10) = 0;
    *(undefined1 *)((int)&DAT_00774af4 + (int)sVar4) = 0;
  } while (sVar9 < 0x2000);
  FUN_004d6030(local_e4,&DAT_0056c248,10);
  FUN_004d6030(local_64,&DAT_0056c248,10);
  FUN_004d6030(local_124,&DAT_0056c248,10);
  FUN_004d6030(local_164,&DAT_0056c248,10);
  FUN_004d6030(local_a4,&DAT_0056c248,10);
  FUN_004d6030(local_1b0,&DAT_0056c248,10);
  FUN_004d6030(local_5f0,&DAT_0056c248,10);
  FUN_004d6030(local_5b0,&DAT_0056c248,10);
  FUN_004d6030(local_3f0,&DAT_0056c248,10);
  FUN_004d6030(local_3b0,&DAT_0056c248,10);
  FUN_004d6030(local_230,&DAT_0056c248,10);
  FUN_004d6030(local_370,&DAT_0056c248,10);
  FUN_004d6030(local_330,&DAT_0056c248,10);
  FUN_004d6030(local_2f0,&DAT_0056c248,10);
  FUN_004d6030(local_2b0,&DAT_0056c248,10);
  FUN_004d6030(local_1f0,&DAT_0056c248,10);
  if (param_1 == '\0') {
    if (param_2 == -1) goto LAB_004451ae;
    local_1c = (int)param_2;
    local_20 = local_1c * 0x14;
    if (*(char *)(DAT_005914b8 + local_1c * 0x14) == '\0') goto LAB_004451ae;
    local_24 = local_1c * 0x8e6;
    sVar9 = *(short *)(DAT_005914b4 + local_1c * 0x8e6);
    if ((-1 < sVar9) && (sVar9 < 0x800)) {
      FUN_004d6030(local_e4,sVar9 * 0x498 + DAT_005912a8 + 0x48,0x3f);
      FUN_0046d250(local_e4);
      sVar9 = *(short *)(DAT_005912a8 + 0x14 + *(short *)(DAT_005914b4 + local_1c * 0x8e6) * 0x498);
      if ((sVar9 < 0) || (0x7ff < sVar9)) {
        sVar9 = -1;
      }
      else {
        sVar9 = FUN_0046b920((int)sVar9);
        if (sVar9 == -1) {
          sVar9 = FUN_0046b9b0((int)*(short *)(DAT_005912a8 + 0x14 +
                                              *(short *)(DAT_005914b4 + local_24) * 0x498));
        }
      }
      if (sVar9 == -1) {
        sVar9 = FUN_0046e790((int)*(short *)(DAT_005914b4 + local_24));
      }
      if (sVar9 != -1) {
        FUN_004d6030(local_64,sVar9 * 0x1fc + DAT_005912b0 + 0xcc,0x3f);
        FUN_0046d250(local_64);
      }
    }
    sVar9 = *(short *)(local_24 + 4 + DAT_005914b4);
    if ((-1 < sVar9) && (sVar9 < 0x800)) {
      FUN_004d6030(local_124,sVar9 * 0x498 + DAT_005912a8 + 0x48,0x3f);
      FUN_0046d250(local_124);
      sVar9 = *(short *)(DAT_005912a8 + 0x14 +
                        *(short *)(DAT_005914b4 + 4 + local_1c * 0x8e6) * 0x498);
      if ((sVar9 < 0) || (0x7ff < sVar9)) {
        sVar9 = -1;
      }
      else {
        sVar9 = FUN_0046b920((int)sVar9);
        if (sVar9 == -1) {
          sVar9 = FUN_0046b9b0((int)*(short *)(DAT_005912a8 + 0x14 +
                                              *(short *)(local_24 + 4 + DAT_005914b4) * 0x498));
        }
      }
      if (sVar9 == -1) {
        sVar9 = FUN_0046e790((int)*(short *)(local_24 + 4 + DAT_005914b4));
      }
      if (sVar9 != -1) {
        FUN_004d6030(local_164,sVar9 * 0x1fc + DAT_005912b0 + 0xcc,0x3f);
        FUN_0046d250(local_164);
      }
    }
    iVar14 = 8;
    pcVar15 = local_e4;
    pcVar18 = "[Error]";
    do {
      pcVar16 = pcVar15;
      pcVar19 = pcVar18;
      if (iVar14 == 0) break;
      iVar14 = iVar14 + -1;
      pcVar19 = pcVar18 + 1;
      pcVar16 = pcVar15 + 1;
      cVar3 = *pcVar18;
      cVar2 = *pcVar15;
      pcVar15 = pcVar16;
      pcVar18 = pcVar19;
    } while (cVar2 == cVar3);
    if (pcVar16[-1] == pcVar19[-1]) {
      iVar14 = 8;
      pcVar15 = local_124;
      pcVar18 = "[Error]";
      do {
        pcVar16 = pcVar15;
        pcVar19 = pcVar18;
        if (iVar14 == 0) break;
        iVar14 = iVar14 + -1;
        pcVar19 = pcVar18 + 1;
        pcVar16 = pcVar15 + 1;
        cVar3 = *pcVar18;
        cVar2 = *pcVar15;
        pcVar15 = pcVar16;
        pcVar18 = pcVar19;
      } while (cVar2 == cVar3);
      if (pcVar16[-1] != pcVar19[-1]) {
        FUN_004d6010(local_e4,local_124);
      }
    }
    iVar14 = 8;
    pcVar15 = local_64;
    pcVar18 = "[Error]";
    do {
      pcVar16 = pcVar15;
      pcVar19 = pcVar18;
      if (iVar14 == 0) break;
      iVar14 = iVar14 + -1;
      pcVar19 = pcVar18 + 1;
      pcVar16 = pcVar15 + 1;
      cVar3 = *pcVar18;
      cVar2 = *pcVar15;
      pcVar15 = pcVar16;
      pcVar18 = pcVar19;
    } while (cVar2 == cVar3);
    if (pcVar16[-1] == pcVar19[-1]) {
      iVar14 = 8;
      pcVar15 = local_164;
      pcVar18 = "[Error]";
      do {
        pcVar16 = pcVar15;
        pcVar19 = pcVar18;
        if (iVar14 == 0) break;
        iVar14 = iVar14 + -1;
        pcVar19 = pcVar18 + 1;
        pcVar16 = pcVar15 + 1;
        cVar3 = *pcVar18;
        cVar2 = *pcVar15;
        pcVar15 = pcVar16;
        pcVar18 = pcVar19;
      } while (cVar2 == cVar3);
      if (pcVar16[-1] != pcVar19[-1]) {
        FUN_004d6010(local_64,local_164);
      }
    }
    sVar9 = *(short *)(local_24 + 0x12 + DAT_005914b4);
    if ((-1 < sVar9) && (sVar9 < 0x100)) {
      FUN_004d6030(local_a4,&DAT_0069d2cc + sVar9 * 0x100,0x3f);
      FUN_0046d250(local_a4);
      if (local_a4[0] == '*') {
        iVar14 = FUN_004eedb0(local_a4);
        sVar9 = 0;
        sVar10 = (short)iVar14;
        if (0 < sVar10) {
          local_14 = iVar14 + -8;
          if (8 < sVar10) {
            bVar6 = false;
            if ((-1 < sVar10) && (sVar10 != 0x7fff)) {
              bVar6 = true;
            }
            if (bVar6) {
              do {
                local_a4[sVar9] = local_a4[sVar9 + 1];
                local_a4[(short)(sVar9 + 1)] = local_a4[(short)(sVar9 + 1) + 1];
                local_a4[(short)(sVar9 + 2)] = local_a4[(short)(sVar9 + 2) + 1];
                local_a4[(short)(sVar9 + 3)] = local_a4[(short)(sVar9 + 3) + 1];
                local_a4[(short)(sVar9 + 4)] = local_a4[(short)(sVar9 + 4) + 1];
                local_a4[(short)(sVar9 + 5)] = local_a4[(short)(sVar9 + 5) + 1];
                local_a4[(short)(sVar9 + 6)] = local_a4[(short)(sVar9 + 6) + 1];
                sVar4 = sVar9 + 7;
                sVar1 = sVar9 + 7;
                sVar9 = sVar9 + 8;
                sVar7 = (short)local_14;
                local_a4[sVar1] = local_a4[sVar4 + 1];
              } while (sVar9 < sVar7);
            }
          }
          for (; sVar9 < sVar10; sVar9 = sVar9 + 1) {
            local_a4[sVar9] = local_a4[sVar9 + 1];
          }
        }
      }
      FUN_004bbce0((int)*(short *)(local_24 + 0x14 + DAT_005914b4),local_530);
      FUN_004d6030(local_1b0,local_530,0x3f);
      FUN_0046d250(local_1b0);
    }
    if (((DAT_00735458._2_2_ != *(short *)(local_20 + 8 + DAT_005914b8)) ||
        ((short)DAT_0073545c != *(short *)(local_20 + 10 + DAT_005914b8))) ||
       ((short)DAT_00735458 != *(short *)(local_20 + 6 + DAT_005914b8))) {
      FUN_00468600(*(undefined4 *)(local_20 + 6 + DAT_005914b8),
                   *(undefined4 *)(local_20 + 10 + DAT_005914b8),
                   *(undefined4 *)(local_20 + 0xe + DAT_005914b8),
                   *(undefined2 *)(local_20 + 0x12 + DAT_005914b8),local_5b0);
    }
    iVar14 = local_1c * 0x8e6;
    FUN_004d6030(local_5f0,DAT_005914b4 + iVar14 + 0x6d,0x3f);
    FUN_0046d250(local_5f0);
    uVar13 = *(uint *)(iVar14 + 0x22 + DAT_005914b4);
    uVar8 = uVar13;
    if ((int)uVar13 < 1) {
      if (((int)uVar13 < -40000) && (-0x9ca4 < (int)uVar13)) {
        local_170 = (float)*(int *)(DAT_005912a0 + 0xa0) *
                    (float)(int)(((uVar13 ^ (int)uVar13 >> 0x1f) - ((int)uVar13 >> 0x1f)) + -40000)
                    * (float)_DAT_00575508;
        local_1c = (int)ROUND(local_170);
        local_16c = local_170 - (float)local_1c;
        if ((int)local_170 < 0) {
          uVar8 = local_1c + (uint)(0 < (int)local_16c);
        }
        else {
          uVar8 = local_1c - (uint)(0x80000000 < (uint)local_16c);
        }
      }
      else {
        uVar8 = local_18;
        if ((int)uVar13 < -50000) {
          uVar8 = -uVar13 - 50000;
        }
      }
    }
  }
  else {
    if (param_2 == -1) goto LAB_004451ae;
    sVar9 = *(short *)(&DAT_00776b04 + param_2 * 0x20);
    local_14 = param_2 * 0x20;
    if ((-1 < sVar9) && (sVar9 < 0x800)) {
      FUN_004d6030(local_e4,sVar9 * 0x498 + DAT_005912a8 + 0x48,0x3f);
      FUN_0046d250(local_e4);
    }
    sVar9 = *(short *)(&DAT_00776b06 + local_14);
    if ((-1 < sVar9) && (sVar9 < 0x800)) {
      sVar9 = FUN_0046b920((int)sVar9);
      if (sVar9 == -1) {
        sVar9 = FUN_0046b9b0((int)*(short *)(&DAT_00776b06 + local_14));
      }
      if (sVar9 != -1) {
        FUN_004d6030(local_64,sVar9 * 0x1fc + DAT_005912b0 + 0xcc,0x3f);
        FUN_0046d250(local_64);
      }
    }
    sVar9 = *(short *)(&DAT_00776b0c + local_14);
    if ((-1 < sVar9) && (sVar9 < 0x800)) {
      FUN_004d6030(local_124,sVar9 * 0x498 + DAT_005912a8 + 0x48,0x3f);
      FUN_0046d250(local_124);
    }
    sVar9 = *(short *)(&DAT_00776b0e + local_14);
    if ((-1 < sVar9) && (sVar9 < 0x800)) {
      sVar9 = FUN_0046b920((int)sVar9);
      if (sVar9 == -1) {
        sVar9 = FUN_0046b9b0((int)*(short *)(&DAT_00776b0e + local_14));
      }
      if (sVar9 != -1) {
        FUN_004d6030(local_164,sVar9 * 0x1fc + DAT_005912b0 + 0xcc,0x3f);
        FUN_0046d250(local_164);
      }
    }
    iVar14 = 8;
    pcVar15 = local_e4;
    pcVar18 = "[Error]";
    do {
      pcVar16 = pcVar15;
      pcVar19 = pcVar18;
      if (iVar14 == 0) break;
      iVar14 = iVar14 + -1;
      pcVar19 = pcVar18 + 1;
      pcVar16 = pcVar15 + 1;
      cVar3 = *pcVar18;
      cVar2 = *pcVar15;
      pcVar15 = pcVar16;
      pcVar18 = pcVar19;
    } while (cVar2 == cVar3);
    if (pcVar16[-1] == pcVar19[-1]) {
      iVar14 = 8;
      pcVar15 = local_124;
      pcVar18 = "[Error]";
      do {
        pcVar16 = pcVar15;
        pcVar19 = pcVar18;
        if (iVar14 == 0) break;
        iVar14 = iVar14 + -1;
        pcVar19 = pcVar18 + 1;
        pcVar16 = pcVar15 + 1;
        cVar3 = *pcVar18;
        cVar2 = *pcVar15;
        pcVar15 = pcVar16;
        pcVar18 = pcVar19;
      } while (cVar2 == cVar3);
      if (pcVar16[-1] != pcVar19[-1]) {
        FUN_004d6010(local_e4,local_124);
      }
    }
    iVar14 = 8;
    pcVar15 = local_64;
    pcVar18 = "[Error]";
    do {
      pcVar16 = pcVar15;
      pcVar19 = pcVar18;
      if (iVar14 == 0) break;
      iVar14 = iVar14 + -1;
      pcVar19 = pcVar18 + 1;
      pcVar16 = pcVar15 + 1;
      cVar3 = *pcVar18;
      cVar2 = *pcVar15;
      pcVar15 = pcVar16;
      pcVar18 = pcVar19;
    } while (cVar2 == cVar3);
    if (pcVar16[-1] == pcVar19[-1]) {
      iVar14 = 8;
      pcVar15 = local_164;
      pcVar18 = "[Error]";
      do {
        pcVar16 = pcVar15;
        pcVar19 = pcVar18;
        if (iVar14 == 0) break;
        iVar14 = iVar14 + -1;
        pcVar19 = pcVar18 + 1;
        pcVar16 = pcVar15 + 1;
        cVar3 = *pcVar18;
        cVar2 = *pcVar15;
        pcVar15 = pcVar16;
        pcVar18 = pcVar19;
      } while (cVar2 == cVar3);
      if (pcVar16[-1] != pcVar19[-1]) {
        FUN_004d6010(local_64,local_164);
      }
    }
    sVar9 = *(short *)(&DAT_00776b08 + local_14);
    if ((-1 < sVar9) && (sVar9 < 0x100)) {
      FUN_004d6030(local_a4,&DAT_0069d2cc + sVar9 * 0x100,0x3f);
      FUN_0046d250(local_a4);
      if (local_a4[0] == '*') {
        iVar14 = FUN_004eedb0(local_a4);
        sVar9 = 0;
        sVar10 = (short)iVar14;
        if (0 < sVar10) {
          local_18 = iVar14 - 8;
          if (8 < sVar10) {
            bVar6 = false;
            if ((-1 < sVar10) && (sVar10 != 0x7fff)) {
              bVar6 = true;
            }
            if (bVar6) {
              do {
                local_a4[sVar9] = local_a4[sVar9 + 1];
                local_a4[(short)(sVar9 + 1)] = local_a4[(short)(sVar9 + 1) + 1];
                local_a4[(short)(sVar9 + 2)] = local_a4[(short)(sVar9 + 2) + 1];
                local_a4[(short)(sVar9 + 3)] = local_a4[(short)(sVar9 + 3) + 1];
                local_a4[(short)(sVar9 + 4)] = local_a4[(short)(sVar9 + 4) + 1];
                local_a4[(short)(sVar9 + 5)] = local_a4[(short)(sVar9 + 5) + 1];
                local_a4[(short)(sVar9 + 6)] = local_a4[(short)(sVar9 + 6) + 1];
                sVar4 = sVar9 + 7;
                sVar1 = sVar9 + 7;
                sVar9 = sVar9 + 8;
                sVar7 = (short)local_18;
                local_a4[sVar1] = local_a4[sVar4 + 1];
              } while (sVar9 < sVar7);
            }
          }
          for (; sVar9 < sVar10; sVar9 = sVar9 + 1) {
            local_a4[sVar9] = local_a4[sVar9 + 1];
          }
        }
      }
      FUN_004bbce0((int)*(short *)(&DAT_00776b0a + local_14),local_530);
      FUN_004d6030(local_1b0,local_530,0x3f);
      FUN_0046d250(local_1b0);
    }
    if (((DAT_00735458._2_2_ != *(short *)(&DAT_00776b16 + local_14)) ||
        ((short)DAT_0073545c != *(short *)(&DAT_00776b18 + local_14))) ||
       ((short)DAT_00735458 != *(short *)(&DAT_00776b14 + local_14))) {
      FUN_00468600(*(undefined4 *)(&DAT_00776b14 + local_14),
                   *(undefined4 *)(&DAT_00776b18 + local_14),
                   *(undefined4 *)(&DAT_00776b1c + local_14),
                   *(undefined2 *)(&DAT_00776b20 + local_14),local_5b0);
    }
    uVar13 = *(uint *)(&DAT_00776b10 + local_14);
    local_18 = 0;
    uVar8 = uVar13;
    if ((int)uVar13 < 1) {
      if (((int)uVar13 < -40000) && (-0x9ca4 < (int)uVar13)) {
        local_170 = (float)*(int *)(DAT_005912a0 + 0xa0) *
                    (float)(int)(((uVar13 ^ (int)uVar13 >> 0x1f) - ((int)uVar13 >> 0x1f)) + -40000)
                    * (float)_DAT_00575508;
        local_1c = (int)ROUND(local_170);
        local_16c = local_170 - (float)local_1c;
        if ((int)local_170 < 0) {
          uVar8 = local_1c + (uint)(0 < (int)local_16c);
        }
        else {
          uVar8 = local_1c - (uint)(0x80000000 < (uint)local_16c);
        }
      }
      else {
        uVar8 = local_18;
        if ((int)uVar13 < -50000) {
          uVar8 = -uVar13 - 50000;
        }
      }
    }
  }
  local_18 = uVar8;
  if (-1 < (int)local_18) {
    local_1f0[0] = 0;
    FUN_00465c10(local_18,local_1f0);
  }
LAB_004451ae:
  if (((-1 < DAT_0077430e) && (DAT_0077430e < 0x40)) &&
     ((sVar9 = *(short *)(DAT_005912a0 + 0xc8d0 + DAT_0077430e * 0xc948), -1 < sVar9 &&
      (sVar9 < 0x400)))) {
    FUN_004d6030(local_3f0,sVar9 * 0x794 + DAT_005912d4 + 0x624,0x3f);
    FUN_0046d250(local_3f0);
  }
  FUN_004d6030(local_670,&DAT_005997cc,0x3f);
  FUN_0046d250(local_670);
  if (DAT_005999cc == '\0') {
    FUN_004d6030(local_430,&DAT_005997cc,0x3f);
  }
  else {
    FUN_004d6030(local_430,&DAT_005999cc,0x3f);
    FUN_0046d250(local_430);
  }
  FUN_004d6030(local_630,&DAT_00599acc,0x3f);
  FUN_0046d250(local_630);
  FUN_004d6030(local_3b0,*(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4 + 0x6c,0x3f);
  FUN_0046d250(local_3b0);
  sVar9 = -1;
  sVar10 = 0;
  iVar14 = 0;
  do {
    if ((((*(char *)(DAT_005914c4 + iVar14) != '\0') &&
         (*(char *)(DAT_005914c4 + 1 + iVar14) != '\0')) &&
        (iVar12 = FUN_004eedb0(iVar14 + 0x9e + DAT_005914c4), iVar12 != 0)) &&
       ((sVar4 = *(short *)(DAT_005914c4 + 4 + iVar14), unaff_BP < sVar4 || (sVar9 == -1)))) {
      unaff_BP = sVar4;
      sVar9 = sVar10;
    }
    sVar10 = sVar10 + 1;
    iVar14 = iVar14 + 0x120;
  } while (sVar10 < 0x80);
  if (sVar9 == -1) {
    local_230[0] = DAT_0056bd88;
    FUN_004cd1a0(local_230,0x7d2,0x155);
  }
  else {
    FUN_004d6010(local_230,sVar9 * 0x120 + DAT_005914c4 + 0x9e);
  }
  sVar9 = -1;
  sVar10 = 0;
  iVar14 = 0;
  do {
    if (((*(char *)(DAT_005914c4 + iVar14) != '\0') &&
        (*(char *)(DAT_005914c4 + 1 + iVar14) != '\0')) &&
       ((iVar12 = FUN_004eedb0(iVar14 + 0xde + DAT_005914c4), iVar12 != 0 &&
        ((sVar4 = *(short *)(DAT_005914c4 + 4 + iVar14), unaff_BP < sVar4 || (sVar9 == -1)))))) {
      sVar9 = sVar10;
      unaff_BP = sVar4;
    }
    sVar10 = sVar10 + 1;
    iVar14 = iVar14 + 0x120;
  } while (sVar10 < 0x80);
  if (sVar9 == -1) {
    local_370[0] = DAT_0056bd88;
    FUN_004cd1a0(local_370,0x7d2,0x155);
  }
  else {
    FUN_004d6010(local_370,sVar9 * 0x120 + DAT_005914c4 + 0xde);
  }
  sVar9 = -1;
  if (DAT_007354b8 != -1) {
    sVar10 = 0;
    iVar14 = 0;
    do {
      if ((((*(char *)(DAT_005914c4 + iVar14) != '\0') &&
           (*(char *)(DAT_005914c4 + 1 + iVar14) != '\0')) &&
          (DAT_007354b8 == *(short *)(DAT_005914c4 + 6 + iVar14))) &&
         ((iVar12 = FUN_004eedb0(DAT_005914c4 + iVar14 + 0xde), iVar12 != 0 &&
          ((sVar4 = *(short *)(DAT_005914c4 + 4 + iVar14), unaff_BP < sVar4 || (sVar9 == -1)))))) {
        sVar9 = sVar10;
        unaff_BP = sVar4;
      }
      sVar10 = sVar10 + 1;
      iVar14 = iVar14 + 0x120;
    } while (sVar10 < 0x80);
  }
  if (sVar9 == -1) {
    local_330[0] = DAT_0056bd88;
    FUN_004cd1a0(local_330,0x7d2,0x155);
  }
  else {
    FUN_004d6010(local_330,sVar9 * 0x120 + DAT_005914c4 + 0xde);
  }
  sVar9 = -1;
  if (DAT_007354ba != -1) {
    sVar10 = 0;
    iVar14 = 0;
    do {
      if ((((*(char *)(DAT_005914c4 + iVar14) != '\0') &&
           (*(char *)(DAT_005914c4 + 1 + iVar14) != '\0')) &&
          ((DAT_007354ba == *(short *)(DAT_005914c4 + 6 + iVar14) &&
           (iVar12 = FUN_004eedb0(DAT_005914c4 + iVar14 + 0xde), iVar12 != 0)))) &&
         ((sVar4 = *(short *)(DAT_005914c4 + 4 + iVar14), unaff_BP < sVar4 || (sVar9 == -1)))) {
        sVar9 = sVar10;
        unaff_BP = sVar4;
      }
      sVar10 = sVar10 + 1;
      iVar14 = iVar14 + 0x120;
    } while (sVar10 < 0x80);
  }
  if (sVar9 == -1) {
    local_2f0[0] = DAT_0056bd88;
    FUN_004cd1a0(local_2f0,0x7d2,0x155);
  }
  else {
    FUN_004d6010(local_2f0,sVar9 * 0x120 + DAT_005914c4 + 0xde);
  }
  if (DAT_007354b6 == -1) {
    local_2b0[0] = DAT_0056bd88;
    FUN_004cd1a0(local_2b0,0x7d2,0x155);
  }
  else {
    FUN_004d6010(local_2b0,DAT_007354b6 * 0x120 + DAT_005914c4 + 0x1e);
  }
  FUN_00445d70("<DST>",local_e4);
  FUN_00445d70("<DSY>",local_64);
  FUN_00445d70("<RST>",local_124);
  FUN_00445d70("<RSY>",local_164);
  FUN_00445d70(&DAT_0056c270,local_a4);
  FUN_00445d70(&DAT_0056c278,local_1b0);
  FUN_00445d70(&DAT_0056c280,local_5f0);
  FUN_00445d70(&DAT_0056c288,local_5b0);
  FUN_00445d70(&DAT_0056c290,local_670);
  FUN_00445d70("<PNN>",local_430);
  FUN_00445d70("<PSN>",local_630);
  FUN_00445d70("<PST>",local_3b0);
  FUN_00445d70("<OSN>",local_3f0);
  FUN_00445d70("<PRK>",local_230);
  FUN_00445d70("<SRK>",local_370);
  FUN_00445d70("<RRK>",local_2b0);
  FUN_00445d70("<PAY>",local_1f0);
  uVar11 = FUN_004d45a0();
  FUN_00445d70("<REG>",uVar11);
  if (DAT_007354b8 != -1) {
    FUN_004f0fd0(local_570,"<PRK%i>",DAT_007354b8 + 0x80);
    FUN_00445d70(local_570,local_2f0);
  }
  if (DAT_007354ba != -1) {
    FUN_004f0fd0(local_570,"<SRK%i>",DAT_007354ba + 0x80);
    FUN_00445d70(local_570,local_330);
  }
  if (DAT_007354a4 != '\0') {
    FUN_00445d70(&PTR_DAT_0056c2e4,&DAT_0056c2e0);
    FUN_00445d70(&PTR_DAT_0056c2e8,&DAT_0056c2e0);
    FUN_00445d70(&DAT_0056c2f0,&PTR_DAT_0056c2ec);
    FUN_00445d70(&DAT_0056c2f8,&DAT_0056c2f4);
    FUN_00445d70(&DAT_0056c2fc,&DAT_0056c2f4);
    FUN_00445d70(&DAT_0056c304,&DAT_0056c300);
    FUN_00445d70(&DAT_0056c308,&DAT_0056c300);
    FUN_00445d70(&DAT_0056c310,&DAT_0056c30c);
    FUN_00445d70(&DAT_0056c314,&DAT_0056c30c);
  }
  uVar13 = FUN_004d8ae0(DAT_00776af8);
  if (uVar13 < 0x2001) {
    uVar11 = FUN_004d8ae0(DAT_00776af8);
    FUN_004eeea0(&DAT_00774af4,*DAT_00776af8,uVar11);
  }
  else {
    puVar5 = (undefined4 *)*DAT_00776af8;
    if (puVar5 < &DAT_00774af4) {
      puVar17 = (undefined1 *)((int)puVar5 + 0x1fff);
      puVar20 = &DAT_00776af3;
      for (iVar14 = 0x2000; iVar14 != 0; iVar14 = iVar14 + -1) {
        *puVar20 = *puVar17;
        puVar17 = puVar17 + -1;
        puVar20 = puVar20 + -1;
      }
    }
    else {
      iVar14 = 0;
      do {
        *(undefined4 *)((int)&DAT_00774af4 + iVar14) = *(undefined4 *)(iVar14 + (int)puVar5);
        *(undefined4 *)((int)&DAT_00774af8 + iVar14) = *(undefined4 *)(iVar14 + 4 + (int)puVar5);
        *(undefined4 *)((int)&DAT_00774afc + iVar14) = *(undefined4 *)(iVar14 + 8 + (int)puVar5);
        *(undefined4 *)((int)&DAT_00774b00 + iVar14) = *(undefined4 *)(iVar14 + 0xc + (int)puVar5);
        iVar14 = iVar14 + 0x10;
      } while (iVar14 < 0x2000);
    }
  }
  FUN_004d8710(DAT_00776af8);
  DAT_00776af8 = (undefined4 *)0x0;
  return;
}

