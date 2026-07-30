/* shän → class table auto-export 004b4ee0 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_004b4ee0(short param_1)

{
  short sVar1;
  short *psVar2;
  float fVar3;
  char cVar4;
  ushort uVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  short sVar10;
  short sVar11;
  int iVar12;
  uint uVar13;
  int iVar14;
  undefined4 uVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  uint uVar19;
  uint uVar20;
  short local_14;
  
  iVar12 = param_1 + 0x80;
  local_14 = (short)iVar12;
  uVar19 = 0;
  DAT_0085d270 = (int *)FUN_004ce250(0x73688a6e,(int)local_14);
  if (DAT_0085d270 != (int *)0x0) {
    FUN_004d8b80(DAT_0085d270);
    psVar2 = (short *)*DAT_0085d270;
    sVar9 = *psVar2;
    sVar7 = psVar2[1];
    sVar10 = psVar2[3];
    uVar13 = (uint)(ushort)psVar2[4];
    iVar17 = (int)param_1;
    iVar16 = iVar17 * 0xabc;
    *(short *)(iVar16 + 0xa06 + DAT_005912a4) = psVar2[0x1a];
    if (*(short *)(iVar16 + 0xa06 + DAT_005912a4) == 0) {
      *(undefined2 *)(iVar16 + 0xa06 + DAT_005912a4) = 0x24;
    }
    sVar1 = *(short *)(*DAT_0085d270 + 4);
    if (sVar1 < 1) {
      sVar1 = 1;
    }
    if (DAT_005914da == '\0') {
      uVar5 = *(ushort *)(iVar16 + 0xa06 + DAT_005912a4);
    }
    else {
      uVar5 = sVar1 * *(short *)(iVar16 + 0xa06 + DAT_005912a4);
    }
    uVar20 = (uint)uVar5;
    fVar3 = (float)(int)*(short *)(*DAT_0085d270 + 0x32) * (float)_DAT_00575ab8;
    *(float *)(iVar16 + 0x4c + DAT_005912a4) = fVar3;
    sVar6 = FUN_004b67c0((int)sVar9,(int)param_1,0,fVar3,uVar19,sVar10,uVar13,uVar20);
    sVar8 = (short)uVar19;
    if (sVar6 == -1) {
      if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
        uVar15 = 0x726c9144;
      }
      else {
        uVar15 = 0x726c9138;
      }
      cVar4 = FUN_0047b7a0(uVar15,(int)sVar9);
      if (cVar4 == '\0') {
        iVar18 = iVar17 * 4;
        sVar7 = FUN_00474ab0(DAT_00596d10,&DAT_00591afc + iVar17,0,(int)sVar9,(int)sVar7,(int)sVar10
                             ,(int)(short)uVar13,0,0,
                             (int)(short)(*(short *)(iVar16 + 0xa06 + DAT_005912a4) * sVar1),1);
        if (sVar7 != 0) {
          FUN_00470120(&DAT_0056d8ac);
          FUN_004701f0(iVar12);
          FUN_00470120(&DAT_0056d264);
          FUN_004b6620(3,(int)local_14,(int)sVar7);
        }
        FUN_00475550((&DAT_00591afc)[iVar17]);
        sVar7 = FUN_004b4cf0((&DAT_00591afc)[iVar17]);
        if (sVar7 != 0) {
          FUN_00470120(&DAT_0056db58);
          FUN_004701f0(iVar12);
          FUN_00470120(&DAT_0056d264);
          FUN_004b6620(4,(int)local_14,(int)sVar7);
        }
        *(int *)((&DAT_00591afc)[iVar17] + 0x54) =
             (int)*(short *)(iVar16 + 0xa06 + DAT_005912a4) * (int)sVar1;
      }
      else {
        iVar18 = iVar17 * 4;
        sVar7 = FUN_00474e90(&DAT_00591afc + iVar17,0,(int)sVar9,(int)(short)uVar20,0);
        if (sVar7 != 0) {
          FUN_00470120(&DAT_0056d878);
          FUN_004701f0(iVar12);
          FUN_00470120(&DAT_0056d264);
          FUN_004b6620(2,(int)local_14,(int)sVar7);
        }
        FUN_00475550((&DAT_00591afc)[iVar17]);
      }
    }
    else {
      iVar18 = iVar17 * 4;
      FUN_00475050((&DAT_00591afc)[sVar6],&DAT_00591afc + iVar17,0);
      FUN_00475550((&DAT_00591afc)[iVar17]);
      (&DAT_0085d27e)[iVar17 * 6] = sVar9;
      *(short *)(iVar16 + 0xa08 + DAT_005912a4) = sVar6;
    }
    (&DAT_0085d27e)[iVar17 * 6] = sVar9;
    uVar5 = sVar8 + *(short *)((&DAT_00591afc)[iVar17] + 0x54);
    uVar19 = (uint)uVar5;
    iVar14 = iVar17 * 0xabc;
    *(undefined2 *)(iVar14 + 0xa24 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x2e);
    *(undefined2 *)(iVar14 + 0x9fe + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x30);
    *(undefined2 *)(iVar14 + 0xa02 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 10);
    if (DAT_005914da == '\0') {
      *(undefined2 *)(iVar16 + 0xa00 + DAT_005912a4) = 1;
    }
    else {
      *(short *)(iVar16 + 0xa00 + DAT_005912a4) = sVar1;
    }
    if ((0 < *(short *)(*DAT_0085d270 + 0xc)) &&
       (sVar9 = *(short *)(*DAT_0085d270 + 0x10), 0 < sVar9)) {
      if (DAT_005914da == '\0') {
        *(undefined2 *)(iVar16 + 0x9fc + DAT_005912a4) = 1;
      }
      else {
        *(short *)(iVar16 + 0x9fc + DAT_005912a4) = sVar9;
      }
      iVar14 = *DAT_0085d270;
      sVar9 = *(short *)(iVar14 + 0xe);
      sVar7 = *(short *)(iVar14 + 0xc);
      sVar10 = *(short *)(iVar14 + 0x12);
      sVar6 = *(short *)(iVar14 + 0x14);
      sVar8 = FUN_004b67c0((int)sVar7,(int)param_1,1,iVar18,uVar19,sVar9);
      if (sVar8 == -1) {
        if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
          uVar15 = 0x726c9144;
        }
        else {
          uVar15 = 0x726c9138;
        }
        cVar4 = FUN_0047b7a0(uVar15,(int)sVar7);
        if (cVar4 == '\0') {
          sVar9 = FUN_00474ab0(DAT_00596d10,(int)&DAT_00595700 + iVar18,0,(int)sVar7,(int)sVar9,
                               (int)sVar10,(int)sVar6,0,0,
                               (int)(short)(*(short *)(iVar17 * 0xabc + 0x9fc + DAT_005912a4) *
                                           *(short *)(iVar17 * 0xabc + 0xa06 + DAT_005912a4)),1);
          if (sVar9 != 0) {
            FUN_00470120(&DAT_0056d914);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(3,(int)local_14,(int)sVar9);
          }
          *(int *)((&DAT_00595700)[iVar17] + 0x54) =
               (int)*(short *)(iVar17 * 0xabc + 0x9fc + DAT_005912a4) *
               (int)*(short *)(iVar17 * 0xabc + 0xa06 + DAT_005912a4);
          FUN_00475550((&DAT_00595700)[iVar17]);
          sVar9 = FUN_004b4cf0((&DAT_00595700)[iVar17]);
          if (sVar9 != 0) {
            FUN_00470120(&DAT_0056d948);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(4,(int)local_14,(int)sVar9);
          }
        }
        else {
          sVar9 = FUN_00474e90((int)&DAT_00595700 + iVar18,0,(int)sVar7,
                               (int)(short)(*(short *)(iVar17 * 0xabc + 0xa06 + DAT_005912a4) *
                                           *(short *)(iVar17 * 0xabc + 0x9fc + DAT_005912a4)),0);
          if (sVar9 != 0) {
            FUN_00470120(&DAT_0056d8e0);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(2,(int)local_14,(int)sVar9);
          }
          FUN_00475550((&DAT_00595700)[iVar17]);
        }
      }
      else {
        FUN_00475050((&DAT_00595700)[sVar8],(int)&DAT_00595700 + iVar18,0);
        FUN_00475550((&DAT_00595700)[iVar17]);
      }
      (&DAT_0085d280)[iVar17 * 6] = sVar7;
      uVar19 = (uint)(ushort)(uVar5 + *(short *)((&DAT_00595700)[iVar17] + 0x54));
    }
    sVar7 = (short)uVar19;
    iVar14 = *DAT_0085d270;
    sVar9 = *(short *)(iVar14 + 0x16);
    if ((0 < sVar9) && (DAT_005914db != '\0')) {
      sVar10 = *(short *)(iVar14 + 0x18);
      uVar13 = (uint)*(ushort *)(iVar14 + 0x1a);
      sVar6 = *(short *)(iVar14 + 0x1c);
      sVar8 = FUN_004b67c0((int)sVar9,(int)param_1,2);
      if (sVar8 == -1) {
        if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
          uVar15 = 0x726c9144;
        }
        else {
          uVar15 = 0x726c9138;
        }
        cVar4 = FUN_0047b7a0(uVar15,(int)sVar9);
        if (cVar4 == '\0') {
          sVar10 = FUN_00474ab0(DAT_00596d10,(int)&DAT_005926fc + iVar18,0,(int)sVar9,(int)sVar10,
                                (int)(short)uVar13,(int)sVar6,0,0,
                                (int)(short)(*(short *)(iVar16 + 0xa06 + DAT_005912a4) * sVar1),1);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056d9b0);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(3,(int)local_14,(int)sVar10);
          }
          *(int *)((&DAT_005926fc)[iVar17] + 0x54) =
               (int)*(short *)(iVar16 + 0xa06 + DAT_005912a4) * (int)sVar1;
          FUN_00475550((&DAT_005926fc)[iVar17]);
          sVar10 = FUN_004b4cf0((&DAT_005926fc)[iVar17]);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056d9e4);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(4,(int)local_14,(int)sVar10);
          }
        }
        else {
          sVar10 = FUN_00474e90((int)&DAT_005926fc + iVar18,0,(int)sVar9,(int)(short)uVar20,0);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056d97c);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(2,(int)local_14,(int)sVar10);
          }
          FUN_00475550((&DAT_005926fc)[iVar17]);
        }
      }
      else {
        FUN_00475050((&DAT_005926fc)[sVar8],(int)&DAT_005926fc + iVar18,0);
        FUN_00475550((&DAT_005926fc)[iVar17]);
      }
      (&DAT_0085d282)[iVar17 * 6] = sVar9;
      uVar19 = (uint)(ushort)(sVar7 + *(short *)((&DAT_005926fc)[iVar17] + 0x54));
    }
    sVar7 = (short)uVar19;
    iVar14 = *DAT_0085d270;
    sVar9 = *(short *)(iVar14 + 0x1e);
    if ((0 < sVar9) && (DAT_005914dd != '\0')) {
      sVar10 = *(short *)(iVar14 + 0x20);
      sVar6 = *(short *)(iVar14 + 0x22);
      sVar8 = *(short *)(iVar14 + 0x24);
      sVar11 = FUN_004b67c0((int)sVar9,(int)param_1,3,iVar18,uVar19,sVar10,uVar13,uVar20,sVar6);
      if (sVar11 == -1) {
        if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
          uVar15 = 0x726c9144;
        }
        else {
          uVar15 = 0x726c9138;
        }
        cVar4 = FUN_0047b7a0(uVar15,(int)sVar9);
        if (cVar4 == '\0') {
          sVar10 = FUN_00474ab0(DAT_00596d10,(int)&DAT_00593f00 + iVar18,0,(int)sVar9,(int)sVar10,
                                (int)sVar6,(int)sVar8,0,0,
                                (int)(short)(*(short *)(iVar16 + 0xa06 + DAT_005912a4) * sVar1),1);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056da4c);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(3,(int)local_14,(int)sVar10);
          }
          *(int *)((&DAT_00593f00)[iVar17] + 0x54) =
               (int)*(short *)(iVar16 + 0xa06 + DAT_005912a4) * (int)sVar1;
          FUN_00475550((&DAT_00593f00)[iVar17]);
          sVar10 = FUN_004b4cf0((&DAT_00593f00)[iVar17]);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056da80);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(4,(int)local_14,(int)sVar10);
          }
        }
        else {
          sVar10 = FUN_00474e90((int)&DAT_00593f00 + iVar18,0,(int)sVar9,(int)(short)uVar20,0);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056da18);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(2,(int)local_14,(int)sVar10);
          }
          FUN_00475550((&DAT_00593f00)[iVar17]);
        }
      }
      else {
        FUN_00475050((&DAT_00593f00)[sVar11],(int)&DAT_00593f00 + iVar18,0);
        FUN_00475550((&DAT_00593f00)[iVar17]);
      }
      *(undefined2 *)(iVar16 + 0xa12 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x36);
      *(undefined2 *)(DAT_005912a4 + 0xa14 + iVar17 * 0xabc) = *(undefined2 *)(*DAT_0085d270 + 0x38)
      ;
      *(undefined2 *)(DAT_005912a4 + 0xa16 + iVar17 * 0xabc) = *(undefined2 *)(*DAT_0085d270 + 0x3a)
      ;
      *(undefined2 *)(DAT_005912a4 + 0xa18 + iVar17 * 0xabc) = *(undefined2 *)(*DAT_0085d270 + 0x3c)
      ;
      *(undefined2 *)(DAT_005912a4 + 0xa1a + iVar17 * 0xabc) = *(undefined2 *)(*DAT_0085d270 + 0x3e)
      ;
      if ((*(short *)(iVar16 + 0xa12 + DAT_005912a4) == 2) &&
         (0x1f < *(short *)(iVar16 + 0xa18 + DAT_005912a4))) {
        *(undefined2 *)(iVar16 + 0xa18 + DAT_005912a4) = 0x1f;
      }
      if ((*(short *)(iVar16 + 0xa12 + DAT_005912a4) == 3) &&
         (0x1f < *(short *)(iVar16 + 0xa16 + DAT_005912a4))) {
        *(undefined2 *)(iVar16 + 0xa16 + DAT_005912a4) = 0x1f;
      }
      (&DAT_0085d284)[iVar17 * 6] = sVar9;
      uVar19 = (uint)(ushort)(sVar7 + *(short *)((&DAT_00593f00)[iVar17] + 0x54));
    }
    sVar7 = (short)uVar19;
    iVar14 = *DAT_0085d270;
    sVar9 = *(short *)(iVar14 + 0x26);
    if ((0 < sVar9) && (DAT_005914dc != '\0')) {
      sVar10 = *(short *)(iVar14 + 0x28);
      sVar6 = *(short *)(iVar14 + 0x2a);
      sVar8 = *(short *)(iVar14 + 0x2c);
      sVar11 = FUN_004b67c0((int)sVar9,(int)param_1,4,iVar18,uVar19,sVar6,sVar10,uVar20,sVar8);
      if (sVar11 == -1) {
        if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
          uVar15 = 0x726c9144;
        }
        else {
          uVar15 = 0x726c9138;
        }
        cVar4 = FUN_0047b7a0(uVar15,(int)sVar9);
        if (cVar4 == '\0') {
          sVar10 = FUN_00474ab0(DAT_00596d10,(int)&DAT_00594b00 + iVar18,0,(int)sVar9,(int)sVar10,
                                (int)sVar6,(int)sVar8,0,0,
                                (int)(short)(*(short *)(iVar16 + 0xa06 + DAT_005912a4) * sVar1),1);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056dae8);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(3,(int)local_14,(int)sVar10);
          }
          *(int *)((&DAT_00594b00)[iVar17] + 0x54) =
               (int)*(short *)(iVar16 + 0xa06 + DAT_005912a4) * (int)sVar1;
          FUN_00475550((&DAT_00594b00)[iVar17]);
          sVar10 = FUN_004b4cf0((&DAT_00594b00)[iVar17]);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056db20);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(4,(int)local_14,(int)sVar10);
          }
        }
        else {
          sVar10 = FUN_00474e90((int)&DAT_00594b00 + iVar18,0,(int)sVar9,(int)(short)uVar20,0);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056dab4);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(2,(int)local_14,(int)sVar10);
          }
          FUN_00475550((&DAT_00594b00)[iVar17]);
        }
      }
      else {
        FUN_00475050((&DAT_00594b00)[sVar11],(int)&DAT_00594b00 + iVar18,0);
        FUN_00475550((&DAT_00594b00)[iVar17]);
      }
      (&DAT_0085d286)[iVar17 * 6] = sVar9;
      uVar19 = (uint)(ushort)(sVar7 + *(short *)((&DAT_00594b00)[iVar17] + 0x54));
    }
    sVar7 = (short)uVar19;
    sVar10 = (short)uVar20;
    iVar14 = *DAT_0085d270;
    sVar9 = *(short *)(iVar14 + 0x40);
    if (0 < sVar9) {
      sVar1 = *(short *)(iVar14 + 0x42);
      sVar6 = *(short *)(iVar14 + 0x44);
      sVar8 = *(short *)(iVar14 + 0x46);
      sVar11 = FUN_004b67c0((int)sVar9,(int)param_1,5);
      if (sVar11 == -1) {
        if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
          uVar15 = 0x726c9144;
        }
        else {
          uVar15 = 0x726c9138;
        }
        cVar4 = FUN_0047b7a0(uVar15,(int)sVar9);
        if (cVar4 == '\0') {
          sVar10 = FUN_00474ab0(DAT_00596d10,(int)&DAT_005932fc + iVar18,0,(int)sVar9,(int)sVar1,
                                (int)sVar6,(int)sVar8,0,0,0,1);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056dbc0);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(3,(int)local_14,(int)sVar10);
          }
          FUN_00475550((&DAT_005932fc)[iVar17]);
          sVar10 = FUN_004b4cf0((&DAT_005932fc)[iVar17]);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056dbf8);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(4,(int)local_14,(int)sVar10);
          }
        }
        else {
          sVar10 = FUN_00474e90((int)&DAT_005932fc + iVar18,0,(int)sVar9,(int)sVar10,0);
          if (sVar10 != 0) {
            FUN_00470120(&DAT_0056db8c);
            FUN_004701f0(iVar12);
            FUN_00470120(&DAT_0056d264);
            FUN_004b6620(2,(int)local_14,(int)sVar10);
          }
          FUN_00475550((&DAT_005932fc)[iVar17]);
        }
      }
      else {
        FUN_00475050((&DAT_005932fc)[sVar11],(int)&DAT_005932fc + iVar18,0);
        FUN_00475550((&DAT_005932fc)[iVar17]);
      }
      (&DAT_0085d288)[iVar17 * 6] = sVar9;
      uVar19 = (uint)(ushort)(sVar7 + *(short *)((&DAT_005932fc)[iVar17] + 0x54));
    }
    iVar17 = iVar17 * 0xabc;
    *(undefined2 *)(iVar17 + 0xa42 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x48);
    *(undefined2 *)(iVar17 + 0xa44 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x50);
    *(undefined2 *)(iVar17 + 0xa46 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x4a);
    *(undefined2 *)(iVar17 + 0xa48 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x52);
    *(undefined2 *)(iVar17 + 0xa4a + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x4c);
    *(undefined2 *)(iVar17 + 0xa4c + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x54);
    *(undefined2 *)(iVar17 + 0xa4e + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x4e);
    *(undefined2 *)(iVar17 + 0xa50 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x56);
    *(undefined2 *)(iVar17 + 0xa52 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x58);
    *(undefined2 *)(iVar17 + 0xa54 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x60);
    *(undefined2 *)(iVar17 + 0xa56 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x5a);
    *(undefined2 *)(iVar17 + 0xa58 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x62);
    *(undefined2 *)(iVar17 + 0xa5a + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x5c);
    *(undefined2 *)(iVar17 + 0xa5c + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 100);
    *(undefined2 *)(iVar17 + 0xa5e + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x5e);
    *(undefined2 *)(iVar17 + 0xa60 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x66);
    *(undefined2 *)(iVar17 + 0xa62 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x68);
    *(undefined2 *)(iVar17 + 0xa64 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x70);
    *(undefined2 *)(iVar17 + 0xa66 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x6a);
    *(undefined2 *)(iVar17 + 0xa68 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x72);
    *(undefined2 *)(iVar17 + 0xa6a + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x6c);
    *(undefined2 *)(iVar17 + 0xa6c + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x74);
    *(undefined2 *)(iVar17 + 0xa6e + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x6e);
    *(undefined2 *)(iVar17 + 0xa70 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x76);
    *(undefined2 *)(iVar17 + 0xa72 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x78);
    *(undefined2 *)(iVar17 + 0xa74 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x80);
    *(undefined2 *)(iVar17 + 0xa76 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x7a);
    *(undefined2 *)(iVar17 + 0xa78 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x82);
    *(undefined2 *)(iVar17 + 0xa7a + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x7c);
    *(undefined2 *)(iVar17 + 0xa7c + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x84);
    *(undefined2 *)(iVar17 + 0xa7e + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x7e);
    *(undefined2 *)(iVar17 + 0xa80 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x86);
    *(undefined2 *)(iVar17 + 0xa82 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x90);
    *(undefined2 *)(iVar17 + 0xa84 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x92);
    *(undefined2 *)(iVar17 + 0xa86 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x94);
    *(undefined2 *)(iVar17 + 0xa88 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x96);
    *(undefined2 *)(iVar17 + 0xa8a + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x98);
    *(undefined2 *)(iVar17 + 0xa8c + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x9a);
    *(undefined2 *)(iVar17 + 0xa8e + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x9c);
    *(undefined2 *)(iVar17 + 0xa90 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0x9e);
    *(undefined2 *)(iVar17 + 0xa92 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xa0);
    *(undefined2 *)(iVar17 + 0xa94 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xa2);
    *(undefined2 *)(iVar17 + 0xa96 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xa4);
    *(undefined2 *)(iVar17 + 0xa98 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xa6);
    *(undefined2 *)(iVar17 + 0xa9a + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xa8);
    *(undefined2 *)(iVar17 + 0xa9c + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xaa);
    *(undefined2 *)(iVar17 + 0xa9e + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xac);
    *(undefined2 *)(iVar17 + 0xaa0 + DAT_005912a4) = *(undefined2 *)(*DAT_0085d270 + 0xae);
    *(float *)(iVar17 + 0xaa4 + DAT_005912a4) =
         (float)(int)*(short *)(*DAT_0085d270 + 0x88) * (float)_DAT_00575ac0;
    *(float *)(iVar17 + 0xaa8 + DAT_005912a4) =
         (float)(int)*(short *)(*DAT_0085d270 + 0x8a) * (float)_DAT_00575ac0;
    *(float *)(iVar17 + 0xaac + DAT_005912a4) =
         (float)(int)*(short *)(*DAT_0085d270 + 0x8c) * (float)_DAT_00575ac0;
    *(float *)(iVar17 + 0xab0 + DAT_005912a4) =
         (float)(int)*(short *)(*DAT_0085d270 + 0x8e) * (float)_DAT_00575ac0;
    sVar9 = 0;
    do {
      iVar12 = (int)sVar9;
      if (*(float *)(iVar16 + DAT_005912a4 + 0xaa4 + iVar12 * 8) <= _DAT_00575ac8) {
        *(undefined4 *)(iVar16 + DAT_005912a4 + 0xaa4 + iVar12 * 8) = 0x3f800000;
      }
      if (*(float *)(iVar16 + DAT_005912a4 + 0xaa8 + iVar12 * 8) <= _DAT_00575ac8) {
        *(undefined4 *)(iVar16 + DAT_005912a4 + 0xaa8 + iVar12 * 8) = 0x3f800000;
      }
      sVar9 = sVar9 + 1;
    } while (sVar9 < 2);
    FUN_004cd100(DAT_0085d270,0xc0);
    FUN_004d8ba0(DAT_0085d270);
    FUN_004ce370(DAT_0085d270);
  }
  return uVar19;
}

