/* pilot-file reader auto-export 004cb260 */
/* DO NOT paste into novengine */

undefined4 FUN_004cb260(int param_1)

{
  int *piVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  int iVar5;
  undefined4 uVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined2 *puVar9;
  undefined2 *puVar10;
  undefined1 *puVar11;
  float10 fVar12;
  undefined1 local_160 [64];
  undefined1 local_120 [256];
  int local_20;
  int local_1c;
  int local_18;
  char local_11;
  
  DAT_00863f14 = (int *)0x0;
  DAT_00863f18 = (int *)0x0;
  local_11 = '\0';
  local_20 = FUN_004f1df0(param_1,&DAT_0056ee1d);
  if (local_20 == 0) {
    return 0xffffffd5;
  }
  FUN_00470390("load pilot data 1");
  iVar5 = FUN_004f2310(local_20);
  if (iVar5 != 0) {
    DAT_00863f14 = (int *)FUN_004d82d0(iVar5,0);
    FUN_004d8b80(DAT_00863f14);
    FUN_00500120(*DAT_00863f14,iVar5,1,local_20);
    FUN_004d8ba0(DAT_00863f14);
  }
  if (DAT_00863f14 == (int *)0x0) {
    FUN_004f1000(local_20);
    return 0xffffffd5;
  }
  FUN_004d8b80(DAT_00863f14);
  uVar6 = FUN_004d8ae0(DAT_00863f14,0xb36a210f);
  sVar2 = FUN_008725b0(*DAT_00863f14,uVar6);
  FUN_004d8ba0(DAT_00863f14);
  if (sVar2 == 0) {
    FUN_00470390("load pilot data 2");
    FUN_00448090();
    FUN_00432470();
    sVar2 = *(short *)*DAT_00863f14;
    *(short *)(DAT_005912a0 + 0x92) = sVar2;
    if (sVar2 == -1) {
      local_11 = '\x01';
      FUN_00470390("warning: pilot file stellar ID out of range");
      iVar5 = 0;
      sVar3 = 0;
      do {
        sVar2 = sVar3;
        if (*(char *)(DAT_005912a8 + 0x45 + iVar5) != '\0') break;
        sVar3 = sVar2 + 1;
        iVar5 = iVar5 + 0x498;
        sVar2 = 0;
      } while (sVar3 < 0x800);
    }
    iVar5 = sVar2 * 0x498;
    *(undefined2 *)(DAT_005912a0 + 0x74) = *(undefined2 *)(iVar5 + 0x14 + DAT_005912a8);
    sVar3 = *(short *)(DAT_005912a0 + 0x74);
    if ((sVar3 < 0) || (0x7ff < sVar3)) {
      uVar4 = FUN_0046e790((int)sVar2);
      *(undefined2 *)(DAT_005912a0 + 0x74) = uVar4;
    }
    else if (*(char *)(DAT_005912b0 + 0x1ed + sVar3 * 0x1fc) == '\0') {
      *(undefined2 *)(DAT_005912a0 + 0x74) = 0xffff;
    }
    if ((*(short *)(DAT_005912a0 + 0x74) < 0) || (0x800 < *(short *)(DAT_005912a0 + 0x74))) {
      local_11 = '\x01';
      FUN_00470390("warning: pilot file system ID out of range");
      sVar2 = 0;
      *(undefined2 *)(DAT_005912a0 + 0x74) = 0;
      iVar7 = 0;
      do {
        if (*(char *)(DAT_005912b0 + 0x1ed + iVar7) != '\0') {
          *(short *)(DAT_005912a0 + 0x74) = sVar2;
          break;
        }
        sVar2 = sVar2 + 1;
        iVar7 = iVar7 + 0x1fc;
      } while (sVar2 < 0x800);
    }
    FUN_00448090();
    FUN_00432470();
    *(float *)(DAT_005912a0 + 0x18) = (float)(int)*(short *)(iVar5 + 4 + DAT_005912a8);
    local_18 = (int)*(short *)(iVar5 + 6 + DAT_005912a8);
    *(float *)(DAT_005912a0 + 0x1c) = (float)local_18;
    sVar2 = FUN_004683b0(0x168);
    local_18 = (int)sVar2;
    *(float *)(DAT_005912a0 + 0x44) = (float)local_18;
    DAT_005997b4 = *(undefined2 *)(DAT_005912b0 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc);
    DAT_005997b6 = *(undefined2 *)(DAT_005912b0 + 2 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc);
    *(undefined2 *)(DAT_005912a0 + 0x76) = *(undefined2 *)(*DAT_00863f14 + 2);
    if (*(short *)(DAT_005912a4 + 10 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) == -9999) {
      local_11 = '\x01';
      FUN_00470390("warning: pilot file ship class out of range");
      sVar2 = 0;
      *(undefined2 *)(DAT_005912a0 + 0x76) = 0;
      iVar5 = 0;
      do {
        if (*(short *)(DAT_005912a4 + 10 + iVar5) != -9999) {
          *(short *)(DAT_005912a0 + 0x76) = sVar2;
          break;
        }
        sVar2 = sVar2 + 1;
        iVar5 = iVar5 + 0xabc;
      } while (sVar2 < 0x300);
    }
    *(undefined2 *)(DAT_005912a0 + 0x7a) = *(undefined2 *)(*DAT_00863f14 + 4);
    *(undefined2 *)(DAT_005912a0 + 0x7c) = *(undefined2 *)(*DAT_00863f14 + 6);
    *(undefined2 *)(DAT_005912a0 + 0x7e) = *(undefined2 *)(*DAT_00863f14 + 8);
    *(undefined2 *)(DAT_005912a0 + 0x80) = *(undefined2 *)(*DAT_00863f14 + 10);
    *(undefined2 *)(DAT_005912a0 + 0x82) = *(undefined2 *)(*DAT_00863f14 + 0xc);
    sVar2 = 0;
    *(undefined2 *)(DAT_005912a0 + 0x84) = *(undefined2 *)(*DAT_00863f14 + 0xe);
    iVar5 = 0;
    do {
      iVar7 = (int)sVar2;
      (&DAT_005993b4)[iVar7] = *(undefined2 *)(*DAT_00863f14 + 0x101a + iVar7 * 2);
      if ((0 < (short)(&DAT_005993b4)[iVar7]) && (*(short *)(DAT_005912c8 + iVar5) == 0x7fff)) {
        local_11 = '\x01';
        FUN_00470120("warning: pilot file has invalid outfit item ID ");
        FUN_004701f0(sVar2 + 0x80);
        FUN_00470120(&DAT_0056dfbd);
        (&DAT_005993b4)[iVar7] = 0;
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x37c;
    } while (sVar2 < 0x200);
    fVar12 = (float10)FUN_00463550(DAT_005912a0);
    *(float *)(DAT_005912a0 + 0x54) = (float)fVar12;
    fVar12 = (float10)FUN_004637a0(DAT_005912a0);
    *(float *)(DAT_005912a0 + 0x58) = (float)fVar12;
    local_18 = (int)*(short *)(*DAT_00863f14 + 0x12);
    *(float *)(DAT_005912a0 + 0x38) = (float)local_18;
    DAT_00735458._2_2_ = *(undefined2 *)(*DAT_00863f14 + 0x14);
    DAT_0073545c._0_2_ = *(undefined2 *)(*DAT_00863f14 + 0x16);
    DAT_00735458._0_2_ = *(undefined2 *)(*DAT_00863f14 + 0x18);
    iVar5 = 0;
    sVar2 = 0;
    do {
      iVar7 = (int)sVar2;
      *(undefined2 *)(DAT_005912b0 + 0x90 + iVar5) =
           *(undefined2 *)(*DAT_00863f14 + 0x1a + iVar7 * 2);
      iVar5 = iVar5 + 0xfe0;
      *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar2 + 1) * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x1c + iVar7 * 2);
      *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar2 + 2) * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x1e + iVar7 * 2);
      *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar2 + 3) * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x20 + iVar7 * 2);
      *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar2 + 4) * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x22 + iVar7 * 2);
      *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar2 + 5) * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x24 + iVar7 * 2);
      *(undefined2 *)(DAT_005912b0 + 0x90 + (short)(sVar2 + 6) * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x26 + iVar7 * 2);
      sVar3 = sVar2 + 7;
      sVar2 = sVar2 + 8;
      *(undefined2 *)(DAT_005912b0 + 0x90 + sVar3 * 0x1fc) =
           *(undefined2 *)(*DAT_00863f14 + 0x28 + iVar7 * 2);
      piVar1 = DAT_00863f14;
    } while (sVar2 < 0x800);
    sVar2 = 0;
    do {
      iVar5 = (int)sVar2;
      (&DAT_00733bc8)[iVar5] = *(undefined2 *)(*piVar1 + 0x141a + iVar5 * 2);
      (&DAT_00733bca)[iVar5] = *(undefined2 *)(*piVar1 + 0x141c + iVar5 * 2);
      (&DAT_00733bcc)[iVar5] = *(undefined2 *)(*piVar1 + 0x141e + iVar5 * 2);
      (&DAT_00733bce)[iVar5] = *(undefined2 *)(*piVar1 + 0x1420 + iVar5 * 2);
      (&DAT_00733bd0)[iVar5] = *(undefined2 *)(*piVar1 + 0x1422 + iVar5 * 2);
      (&DAT_00733bd2)[iVar5] = *(undefined2 *)(*piVar1 + 0x1424 + iVar5 * 2);
      (&DAT_00733bd4)[iVar5] = *(undefined2 *)(*piVar1 + 0x1426 + iVar5 * 2);
      sVar2 = sVar2 + 8;
      (&DAT_00733bd6)[iVar5] = *(undefined2 *)(*piVar1 + 0x1428 + iVar5 * 2);
    } while (sVar2 < 0x800);
    sVar2 = 0;
    iVar5 = 0;
    do {
      *(undefined2 *)(DAT_005912a0 + 200 + iVar5) =
           *(undefined2 *)(*DAT_00863f14 + 0x241a + sVar2 * 2);
      *(undefined2 *)(DAT_005912a0 + 0xd0 + iVar5) =
           *(undefined2 *)(*DAT_00863f14 + 0x261a + sVar2 * 2);
      if ((0 < *(short *)(DAT_005912a0 + 200 + iVar5)) &&
         (*(short *)(DAT_005912b4 + 6 + iVar5) == -9999)) {
        local_11 = '\x01';
        FUN_00470120("warning: pilot file has invalid weapon ID ");
        FUN_004701f0(sVar2 + 0x80);
        FUN_00470120(&DAT_0056dfbd);
        *(undefined2 *)(DAT_005912a0 + 200 + iVar5) = 0;
      }
      if ((0 < *(short *)(DAT_005912a0 + 0xd0 + iVar5)) &&
         (*(short *)(DAT_005912b4 + 6 + iVar5) == -9999)) {
        local_11 = '\x01';
        FUN_00470120("warning: pilot file has invalid weapon ammo ID ");
        FUN_004701f0(sVar2 + 0x80);
        FUN_00470120(&DAT_0056dfbd);
        *(undefined2 *)(DAT_005912a0 + 0xd0 + iVar5) = 0;
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 200;
    } while (sVar2 < 0x100);
    *(undefined4 *)(DAT_005912a0 + 0xa0) = *(undefined4 *)(*DAT_00863f14 + 0x281a);
    DAT_00735444 = *(undefined4 *)(*DAT_00863f14 + 0xe94e);
    FUN_00470390("load pilot data 3");
    local_18 = 0;
    local_1c = 0;
    iVar5 = 0;
    do {
      puVar8 = (undefined1 *)(*DAT_00863f14 + 0x281e + local_1c);
      puVar11 = (undefined1 *)(DAT_005914b8 + local_1c);
      *puVar11 = *puVar8;
      puVar11[1] = puVar8[1];
      puVar11[2] = puVar8[2];
      puVar11[3] = puVar8[3];
      *(undefined2 *)(puVar11 + 4) = *(undefined2 *)(puVar8 + 4);
      *(undefined4 *)(puVar11 + 6) = *(undefined4 *)(puVar8 + 6);
      *(undefined4 *)(puVar11 + 10) = *(undefined4 *)(puVar8 + 10);
      *(undefined4 *)(puVar11 + 0xe) = *(undefined4 *)(puVar8 + 0xe);
      *(undefined2 *)(puVar11 + 0x12) = *(undefined2 *)(puVar8 + 0x12);
      puVar9 = (undefined2 *)(*DAT_00863f14 + 0x295e + iVar5);
      puVar10 = (undefined2 *)(DAT_005914b4 + iVar5);
      *puVar10 = *puVar9;
      puVar10[1] = puVar9[1];
      puVar10[2] = puVar9[2];
      puVar10[3] = puVar9[3];
      puVar10[4] = puVar9[4];
      puVar10[5] = puVar9[5];
      puVar10[6] = puVar9[6];
      puVar10[7] = puVar9[7];
      puVar10[8] = puVar9[8];
      puVar10[9] = puVar9[9];
      puVar10[10] = puVar9[10];
      puVar10[0xb] = puVar9[0xb];
      puVar10[0xc] = puVar9[0xc];
      puVar10[0xd] = puVar9[0xd];
      puVar10[0xe] = puVar9[0xe];
      puVar10[0xf] = puVar9[0xf];
      puVar10[0x10] = puVar9[0x10];
      *(undefined4 *)(puVar10 + 0x11) = *(undefined4 *)(puVar9 + 0x11);
      puVar10[0x13] = puVar9[0x13];
      puVar10[0x14] = puVar9[0x14];
      puVar10[0x15] = puVar9[0x15];
      puVar10[0x16] = puVar9[0x16];
      puVar10[0x17] = puVar9[0x17];
      puVar10[0x18] = puVar9[0x18];
      *(undefined1 *)(puVar10 + 0x19) = *(undefined1 *)(puVar9 + 0x19);
      *(undefined1 *)((int)puVar10 + 0x33) = *(undefined1 *)((int)puVar9 + 0x33);
      *(undefined1 *)(puVar10 + 0x1a) = *(undefined1 *)(puVar9 + 0x1a);
      *(undefined2 *)((int)puVar10 + 0x35) = *(undefined2 *)((int)puVar9 + 0x35);
      *(undefined2 *)((int)puVar10 + 0x37) = *(undefined2 *)((int)puVar9 + 0x37);
      *(undefined2 *)((int)puVar10 + 0x39) = *(undefined2 *)((int)puVar9 + 0x39);
      *(undefined2 *)((int)puVar10 + 0x3b) = *(undefined2 *)((int)puVar9 + 0x3b);
      *(undefined2 *)((int)puVar10 + 0x3d) = *(undefined2 *)((int)puVar9 + 0x3d);
      *(undefined2 *)((int)puVar10 + 0x3f) = *(undefined2 *)((int)puVar9 + 0x3f);
      *(undefined2 *)((int)puVar10 + 0x41) = *(undefined2 *)((int)puVar9 + 0x41);
      *(undefined2 *)((int)puVar10 + 0x43) = *(undefined2 *)((int)puVar9 + 0x43);
      *(undefined2 *)((int)puVar10 + 0x45) = *(undefined2 *)((int)puVar9 + 0x45);
      *(undefined2 *)((int)puVar10 + 0x47) = *(undefined2 *)((int)puVar9 + 0x47);
      *(undefined2 *)((int)puVar10 + 0x49) = *(undefined2 *)((int)puVar9 + 0x49);
      *(undefined2 *)((int)puVar10 + 0x4b) = *(undefined2 *)((int)puVar9 + 0x4b);
      *(undefined2 *)((int)puVar10 + 0x4d) = *(undefined2 *)((int)puVar9 + 0x4d);
      *(undefined2 *)((int)puVar10 + 0x4f) = *(undefined2 *)((int)puVar9 + 0x4f);
      *(undefined2 *)((int)puVar10 + 0x51) = *(undefined2 *)((int)puVar9 + 0x51);
      *(undefined2 *)((int)puVar10 + 0x53) = *(undefined2 *)((int)puVar9 + 0x53);
      *(undefined2 *)((int)puVar10 + 0x55) = *(undefined2 *)((int)puVar9 + 0x55);
      *(undefined2 *)((int)puVar10 + 0x57) = *(undefined2 *)((int)puVar9 + 0x57);
      uVar6 = *(undefined4 *)((int)puVar9 + 0x5d);
      *(undefined4 *)((int)puVar10 + 0x59) = *(undefined4 *)((int)puVar9 + 0x59);
      *(undefined4 *)((int)puVar10 + 0x5d) = uVar6;
      *(undefined2 *)((int)puVar10 + 0x61) = *(undefined2 *)((int)puVar9 + 0x61);
      *(undefined2 *)((int)puVar10 + 99) = *(undefined2 *)((int)puVar9 + 99);
      *(undefined2 *)((int)puVar10 + 0x65) = *(undefined2 *)((int)puVar9 + 0x65);
      *(undefined2 *)((int)puVar10 + 0x67) = *(undefined2 *)((int)puVar9 + 0x67);
      *(undefined2 *)((int)puVar10 + 0x69) = *(undefined2 *)((int)puVar9 + 0x69);
      *(undefined2 *)((int)puVar10 + 0x6b) = *(undefined2 *)((int)puVar9 + 0x6b);
      *(undefined2 *)((int)puVar10 + 0x6d) = *(undefined2 *)((int)puVar9 + 0x6d);
      *(undefined1 *)((int)puVar10 + 0x6f) = *(undefined1 *)((int)puVar9 + 0x6f);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x70 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x70 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0x74 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x74 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0x78 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x78 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0x7c + (int)puVar10) = *(undefined4 *)(iVar7 + 0x7c + (int)puVar9);
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0x30);
      *(undefined4 *)(puVar10 + 0x50) = *(undefined4 *)(puVar9 + 0x50);
      *(undefined4 *)(puVar10 + 0x52) = *(undefined4 *)(puVar9 + 0x52);
      *(undefined4 *)(puVar10 + 0x54) = *(undefined4 *)(puVar9 + 0x54);
      *(undefined1 *)(puVar10 + 0x56) = *(undefined1 *)(puVar9 + 0x56);
      *(undefined2 *)((int)puVar10 + 0xad) = *(undefined2 *)((int)puVar9 + 0xad);
      *(undefined1 *)((int)puVar10 + 0xaf) = *(undefined1 *)((int)puVar9 + 0xaf);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0xb0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0xb0 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0xb4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0xb4 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0xb8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0xb8 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0xbc + (int)puVar10) = *(undefined4 *)(iVar7 + 0xbc + (int)puVar9);
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0x30);
      *(undefined4 *)(puVar10 + 0x70) = *(undefined4 *)(puVar9 + 0x70);
      *(undefined4 *)(puVar10 + 0x72) = *(undefined4 *)(puVar9 + 0x72);
      *(undefined4 *)(puVar10 + 0x74) = *(undefined4 *)(puVar9 + 0x74);
      *(undefined1 *)(puVar10 + 0x76) = *(undefined1 *)(puVar9 + 0x76);
      *(undefined2 *)((int)puVar10 + 0xed) = *(undefined2 *)((int)puVar9 + 0xed);
      *(undefined1 *)((int)puVar10 + 0xef) = *(undefined1 *)((int)puVar9 + 0xef);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0xf0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0xf0 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0xf4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0xf4 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0xf8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0xf8 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0xfc + (int)puVar10) = *(undefined4 *)(iVar7 + 0xfc + (int)puVar9);
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0xf0) = *(undefined4 *)(puVar9 + 0xf0);
      *(undefined4 *)(puVar10 + 0xf2) = *(undefined4 *)(puVar9 + 0xf2);
      *(undefined4 *)(puVar10 + 0xf4) = *(undefined4 *)(puVar9 + 0xf4);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x1ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x1ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x1f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x1f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 500 + (int)puVar10) = *(undefined4 *)(iVar7 + 500 + (int)puVar9);
        *(undefined4 *)(iVar7 + 0x1f8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x1f8 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x16e) = *(undefined4 *)(puVar9 + 0x16e);
      *(undefined4 *)(puVar10 + 0x170) = *(undefined4 *)(puVar9 + 0x170);
      *(undefined4 *)(puVar10 + 0x172) = *(undefined4 *)(puVar9 + 0x172);
      puVar10[0x174] = puVar9[0x174];
      *(undefined1 *)(puVar10 + 0x175) = *(undefined1 *)(puVar9 + 0x175);
      *(undefined1 *)((int)puVar10 + 0x2eb) = *(undefined1 *)((int)puVar9 + 0x2eb);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x2ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x2ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x2f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x2f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x2f4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x2f4 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x2f8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x2f8 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x1ee) = *(undefined4 *)(puVar9 + 0x1ee);
      *(undefined4 *)(puVar10 + 0x1f0) = *(undefined4 *)(puVar9 + 0x1f0);
      *(undefined4 *)(puVar10 + 0x1f2) = *(undefined4 *)(puVar9 + 0x1f2);
      puVar10[500] = puVar9[500];
      puVar10[0x1f5] = puVar9[0x1f5];
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x3ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x3ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x3f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x3f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x3f4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x3f4 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x3f8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x3f8 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x26e) = *(undefined4 *)(puVar9 + 0x26e);
      *(undefined4 *)(puVar10 + 0x270) = *(undefined4 *)(puVar9 + 0x270);
      *(undefined4 *)(puVar10 + 0x272) = *(undefined4 *)(puVar9 + 0x272);
      *(undefined1 *)(puVar10 + 0x274) = *(undefined1 *)(puVar9 + 0x274);
      *(undefined2 *)((int)puVar10 + 0x4e9) = *(undefined2 *)((int)puVar9 + 0x4e9);
      *(undefined1 *)((int)puVar10 + 0x4eb) = *(undefined1 *)((int)puVar9 + 0x4eb);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x4ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x4ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x4f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x4f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x4f4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x4f4 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x4f8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x4f8 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x2ee) = *(undefined4 *)(puVar9 + 0x2ee);
      *(undefined4 *)(puVar10 + 0x2f0) = *(undefined4 *)(puVar9 + 0x2f0);
      *(undefined4 *)(puVar10 + 0x2f2) = *(undefined4 *)(puVar9 + 0x2f2);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x5e8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x5e8 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x5ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x5ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x5f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x5f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x5f4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x5f4 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x36c) = *(undefined4 *)(puVar9 + 0x36c);
      *(undefined4 *)(puVar10 + 0x36e) = *(undefined4 *)(puVar9 + 0x36e);
      *(undefined4 *)(puVar10 + 0x370) = *(undefined4 *)(puVar9 + 0x370);
      puVar10[0x372] = puVar9[0x372];
      *(undefined1 *)(puVar10 + 0x373) = *(undefined1 *)(puVar9 + 0x373);
      *(undefined1 *)((int)puVar10 + 0x6e7) = *(undefined1 *)((int)puVar9 + 0x6e7);
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x6e8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x6e8 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x6ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x6ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x6f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x6f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x6f4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x6f4 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x3ec) = *(undefined4 *)(puVar9 + 0x3ec);
      *(undefined4 *)(puVar10 + 0x3ee) = *(undefined4 *)(puVar9 + 0x3ee);
      *(undefined4 *)(puVar10 + 0x3f0) = *(undefined4 *)(puVar9 + 0x3f0);
      puVar10[0x3f2] = puVar9[0x3f2];
      puVar10[0x3f3] = puVar9[0x3f3];
      iVar7 = 0;
      do {
        *(undefined4 *)(iVar7 + 0x7e8 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x7e8 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x7ec + (int)puVar10) = *(undefined4 *)(iVar7 + 0x7ec + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x7f0 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x7f0 + (int)puVar9)
        ;
        *(undefined4 *)(iVar7 + 0x7f4 + (int)puVar10) = *(undefined4 *)(iVar7 + 0x7f4 + (int)puVar9)
        ;
        iVar7 = iVar7 + 0x10;
      } while (iVar7 < 0xf0);
      *(undefined4 *)(puVar10 + 0x46c) = *(undefined4 *)(puVar9 + 0x46c);
      *(undefined4 *)(puVar10 + 0x46e) = *(undefined4 *)(puVar9 + 0x46e);
      *(undefined4 *)(puVar10 + 0x470) = *(undefined4 *)(puVar9 + 0x470);
      puVar10[0x472] = puVar9[0x472];
      if (*(char *)(DAT_005914b8 + local_1c) != '\0') {
        FUN_0043f080(DAT_005914b8 + local_1c + 6,(int)*(short *)(DAT_005914b4 + 0x45 + iVar5));
        *(undefined1 *)(DAT_005914b4 + 0x6d + iVar5) = 0;
        *(undefined1 *)(DAT_005914b4 + 0xad + iVar5) = 0;
        sVar2 = *(short *)(DAT_005914b4 + 0x47 + iVar5);
        if ((0x7f < sVar2) && (sVar3 = *(short *)(DAT_005914b4 + 0x49 + iVar5), 0 < sVar3)) {
          FUN_004b8ca0(local_120,(int)sVar2,(int)sVar3);
          FUN_004d6030(DAT_005914b4 + iVar5 + 0x6d,local_120,0x3f);
        }
        sVar2 = *(short *)(DAT_005914b4 + 0x4f + iVar5);
        if ((0x7f < sVar2) && (sVar3 = *(short *)(DAT_005914b4 + 0x51 + iVar5), 0 < sVar3)) {
          FUN_004b8ca0(local_120,(int)sVar2,(int)sVar3);
          FUN_004d6030(DAT_005914b4 + iVar5 + 0xad,local_120,0x3f);
        }
        if ((*(ushort *)(DAT_005914b4 + 0x55 + iVar5) & 0x10) != 0) {
          *(undefined2 *)(DAT_005914b4 + 0x6b + iVar5) =
               *(undefined2 *)(DAT_005914b4 + 0x61 + iVar5);
        }
        sVar2 = FUN_004683b0(0x46);
        *(short *)(DAT_005914b4 + 0x69 + iVar5) = sVar2 + 0x46;
        *(undefined2 *)(DAT_005914b4 + 0x67 + iVar5) = 0;
      }
      local_1c = local_1c + 0x14;
      iVar5 = iVar5 + 0x8e6;
      local_18 = local_18 + 1;
    } while ((short)local_18 < 0x10);
    sVar2 = 0;
    do {
      iVar5 = (int)sVar2;
      sVar2 = sVar2 + 1;
      *(undefined1 *)(DAT_005914cc + iVar5) = *(undefined1 *)(*DAT_00863f14 + 0xb7be + iVar5);
    } while (sVar2 < 10000);
    sVar2 = 0;
    iVar5 = 0;
    do {
      if (*(char *)(DAT_005912a8 + 0x45 + iVar5) == '\0') {
        *(undefined1 *)(DAT_005912a8 + 0x46 + iVar5) = 0;
      }
      else {
        *(undefined1 *)(DAT_005912a8 + 0x46 + iVar5) =
             *(undefined1 *)(*DAT_00863f14 + 0xdece + (int)sVar2);
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x498;
    } while (sVar2 < 0x800);
    FUN_0041ad50(1,1);
    sVar2 = 0;
    do {
      iVar5 = (int)sVar2;
      sVar3 = *(short *)(*DAT_00863f14 + 0xe6ce + iVar5 * 2);
      if (-1 < sVar3) {
        sVar3 = sVar3 % 1000;
        if (*(short *)(DAT_005912a4 + 10 + sVar3 * 0xabc) == -9999) {
          local_11 = '\x01';
          FUN_00470390("warning: pilot file has invalid escort ship type");
        }
        else {
          sVar3 = FUN_00422400((int)sVar3,0xffffffff);
          if (sVar3 != -1) {
            if (*(short *)(*DAT_00863f14 + 0xe6ce + iVar5 * 2) < 1000) {
              iVar7 = sVar3 * 0xc948;
              *(undefined1 *)(DAT_005912a0 + 0xbb + iVar7) = 0;
              if (*(short *)(*DAT_00863f14 + 0xe84e + iVar5 * 2) != 0) {
                *(undefined1 *)(DAT_005912a0 + 0xbe + iVar7) = 1;
              }
            }
            else {
              iVar7 = sVar3 * 0xc948;
              *(undefined1 *)(DAT_005912a0 + 0xbb + iVar7) = 1;
            }
            if (*(short *)(*DAT_00863f14 + 0xe7ce + iVar5 * 2) != 0) {
              *(undefined1 *)(DAT_005912a0 + 0xbf + iVar7) = 1;
            }
          }
        }
      }
      sVar3 = *(short *)(*DAT_00863f14 + 0xe74e + iVar5 * 2);
      if ((-1 < sVar3) && (sVar3 < 0x300)) {
        if (*(short *)(DAT_005912a4 + 10 + sVar3 * 0xabc) == -9999) {
          local_11 = '\x01';
          FUN_00470390("warning: pilot file has invalid fighter ship type");
        }
        else {
          sVar3 = FUN_00422400((int)sVar3,0xffffffff);
          if (sVar3 != -1) {
            iVar7 = sVar3 * 0xc948;
            *(undefined2 *)(DAT_005912a0 + 0x88 + iVar7) = 5;
            *(undefined1 *)(DAT_005912a0 + 0xbb + iVar7) = 0;
            FUN_00402810(DAT_005912a0 + iVar7);
            sVar3 = *(short *)(*DAT_00863f14 + 0xe8ce + iVar5 * 2);
            if (sVar3 != -1) {
              *(short *)(DAT_005912a0 + 0xc922 + iVar7) = sVar3;
            }
          }
        }
      }
      sVar2 = sVar2 + 1;
    } while (sVar2 < 0x40);
    FUN_004d8710(DAT_00863f14);
    FUN_00470390("load pilot data 4");
  }
  FUN_00470390("load pilot data 5");
  iVar5 = FUN_004f2310(local_20);
  if (iVar5 != 0) {
    DAT_00863f18 = (int *)FUN_004d82d0(iVar5,0);
    FUN_004d8b80(DAT_00863f18);
    FUN_00500120(*DAT_00863f18,iVar5,1,local_20);
    FUN_004d8ba0(DAT_00863f18);
  }
  if (DAT_00863f18 == (int *)0x0) {
    FUN_004f1000(local_20);
    return 0xffffffd5;
  }
  FUN_004d8b80(DAT_00863f18);
  uVar6 = FUN_004d8ae0(DAT_00863f18,0xb36a210f);
  sVar2 = FUN_008725b0(*DAT_00863f18,uVar6);
  FUN_004d8ba0(DAT_00863f18);
  if (sVar2 == 0) {
    FUN_00470390("load pilot data 6");
    sVar2 = *(short *)*DAT_00863f18;
    if (sVar2 == 0x6b) {
      FUN_004d8ba0(DAT_00863f18);
      FUN_004d8710(DAT_00863f18);
      FUN_004f1000(local_20);
      return 0xffffffd3;
    }
    if (sVar2 < 300) {
      FUN_004d8ba0(DAT_00863f18);
      FUN_004d8710(DAT_00863f18);
      FUN_004f1000(local_20);
      return 0xffffffd6;
    }
    DAT_00596d2f = ((short *)*DAT_00863f18)[1] == 1;
    DAT_00734c1c = (ushort)(*(short *)(*DAT_00863f18 + 4) == 1);
    FUN_004d6030(&DAT_005999cc,*DAT_00863f18 + 0x5d98,0x40);
    iVar5 = *DAT_00863f18;
    DAT_00733b4a = *(undefined2 *)(iVar5 + 0x5dd8);
    DAT_00733b4c = *(undefined2 *)(iVar5 + 0x5dda);
    DAT_00733b4e = *(undefined2 *)(iVar5 + 0x5ddc);
    sVar2 = 0;
    iVar5 = 0;
    do {
      if ((*(char *)(DAT_005912a8 + 0x45 + iVar5) == '\0') ||
         (*(char *)(DAT_005912a8 + 0x46 + iVar5) != '\0')) {
        *(undefined2 *)(DAT_005912a8 + 0x466 + iVar5) = 0;
        *(undefined2 *)(DAT_005912a8 + 0x2a + iVar5) = 0;
      }
      else {
        *(undefined2 *)(DAT_005912a8 + 0x466 + iVar5) =
             *(undefined2 *)(*DAT_00863f18 + 6 + sVar2 * 2);
        *(undefined2 *)(DAT_005912a8 + 0x2a + iVar5) =
             *(undefined2 *)(*DAT_00863f18 + 0x2086 + sVar2 * 2);
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x498;
    } while (sVar2 < 0x800);
    sVar2 = 0;
    iVar5 = 0;
    do {
      if (*(short *)(DAT_005912d4 + 4 + iVar5) < 1) {
        *(undefined1 *)(DAT_005912d4 + 0x620 + iVar5) = 0;
      }
      else if ((*(char *)(DAT_005912d4 + 0x623 + iVar5) == '\0') ||
              (*(short *)(*DAT_00863f18 + 0x1006 + sVar2 * 2) == 0)) {
        *(undefined1 *)(DAT_005912d4 + 0x620 + iVar5) = 0;
        *(undefined1 *)(DAT_005912d4 + 0x621 + iVar5) = 0;
      }
      else {
        *(undefined1 *)(DAT_005912d4 + 0x620 + iVar5) = 1;
        if (*(short *)(*DAT_00863f18 + 0x1806 + sVar2 * 2) == 0) {
          *(undefined1 *)(DAT_005912d4 + 0x621 + iVar5) = 0;
        }
        else {
          *(undefined1 *)(DAT_005912d4 + 0x621 + iVar5) = 1;
        }
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x794;
    } while (sVar2 < 0x400);
    sVar2 = 0;
    iVar5 = 0;
    do {
      if (*(short *)(*DAT_00863f18 + 0x5dde + sVar2 * 2) == 0) {
        *(undefined1 *)(DAT_005914c4 + iVar5) = 0;
      }
      else if (*(char *)(DAT_005914c4 + 1 + iVar5) == '\0') {
        local_11 = '\x01';
        FUN_00470390("warning: pilot file contains invalid rank");
        *(undefined1 *)(DAT_005914c4 + iVar5) = 0;
      }
      else {
        *(undefined1 *)(DAT_005914c4 + iVar5) = 1;
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x120;
    } while (sVar2 < 0x80);
    FUN_00470390("load pilot data 7");
    DAT_00596d35 = *(undefined1 *)(*DAT_00863f18 + 0x3086);
    sVar2 = 0;
    DAT_00734c1e = 0xffff;
    iVar5 = 0;
    do {
      if (*(char *)(DAT_0059149c + 0x20e + iVar5) == '\0') {
        *(undefined2 *)(DAT_0059149c + 0xc + iVar5) = 0;
        *(undefined2 *)(DAT_0059149c + 2 + iVar5) = 0xffff;
      }
      else {
        *(undefined2 *)(DAT_0059149c + 0xc + iVar5) =
             *(undefined2 *)(*DAT_00863f18 + 0x3088 + sVar2 * 2);
        *(undefined2 *)(DAT_0059149c + 2 + iVar5) =
             *(undefined2 *)(*DAT_00863f18 + 0x3288 + sVar2 * 2);
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x210;
    } while (sVar2 < 0x100);
    sVar2 = 0;
    iVar5 = 0;
    do {
      *(undefined2 *)(DAT_005914bc + 0x22 + iVar5) =
           *(undefined2 *)(*DAT_00863f18 + 0x3488 + sVar2 * 2);
      if ((0 < *(short *)(DAT_005914bc + 0x22 + iVar5)) &&
         (*(short *)(DAT_005914bc + 0x20 + iVar5) < 0)) {
        local_11 = '\x01';
        FUN_00470390("warning: pilot file contains invalid junk type");
        *(undefined2 *)(DAT_005914bc + 0x22 + iVar5) = 0;
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x526;
    } while (sVar2 < 0x80);
    sVar2 = 0;
    iVar5 = 0;
    do {
      if (*(char *)(DAT_005914c0 + 1 + iVar5) == '\0') {
        *(undefined1 *)(DAT_005914c0 + iVar5) = 0;
      }
      else {
        *(undefined2 *)(DAT_005914c0 + 0x26 + iVar5) =
             *(undefined2 *)(*DAT_00863f18 + 0x3590 + sVar2 * 2);
        *(undefined2 *)(DAT_005914c0 + 0x28 + iVar5) =
             *(undefined2 *)(*DAT_00863f18 + 0x3990 + sVar2 * 2);
        if ((*(short *)(DAT_005914c0 + 0x26 + iVar5) < 0) &&
           (*(short *)(DAT_005914c0 + 0x28 + iVar5) < 0)) {
          *(undefined1 *)(DAT_005914c0 + iVar5) = 0;
        }
        else {
          *(undefined1 *)(DAT_005914c0 + iVar5) = 1;
        }
      }
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x350;
    } while (sVar2 < 0x200);
    sVar2 = 0;
    iVar5 = 0;
    do {
      iVar7 = (int)sVar2;
      sVar2 = sVar2 + 1;
      *(undefined2 *)(DAT_005912b0 + 0xc4 + iVar5) =
           *(undefined2 *)(*DAT_00863f18 + 0x3d90 + iVar7 * 2);
      iVar5 = iVar5 + 0x1fc;
    } while (sVar2 < 0x800);
    sVar2 = 0;
    iVar5 = 0;
    do {
      sVar3 = *(short *)(*DAT_00863f18 + 0x4d90 + sVar2 * 2);
      if (sVar3 < 1) {
        *(undefined2 *)(DAT_005912a8 + 0x47c + iVar5) = 0xffff;
        *(undefined4 *)(DAT_005912a8 + 0x3c + iVar5) = *(undefined4 *)(DAT_005912a8 + 0x40 + iVar5);
      }
      else {
        *(short *)(DAT_005912a8 + 0x47c + iVar5) = sVar3;
        *(undefined4 *)(DAT_005912a8 + 0x3c + iVar5) = 0xffffffff;
      }
      piVar1 = DAT_00863f18;
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0x498;
    } while (sVar2 < 0x800);
    sVar2 = 0;
    do {
      iVar5 = (int)sVar2;
      (&DAT_007354c4)[iVar5] = 0xffff;
      sVar3 = *(short *)(*piVar1 + 0x5d90 + iVar5 * 2);
      if (-1 < sVar3) {
        (&DAT_007354c4)[iVar5] = sVar3;
      }
      sVar2 = sVar2 + 1;
    } while (sVar2 < 4);
    sVar2 = 1;
    iVar5 = 0xc948;
    do {
      if ((*(char *)(DAT_005912a0 + 0xb8 + iVar5) != '\0') &&
         (*(short *)(DAT_005912a0 + 0x9a + iVar5) == 0)) {
        *(undefined2 *)(DAT_005912a0 + 0xc90a + iVar5) =
             (&DAT_007354c4)
             [*(short *)(DAT_005912a4 + 0xe + *(short *)(DAT_005912a0 + 0x76 + iVar5) * 0xabc)];
      }
      piVar1 = DAT_00863f18;
      sVar2 = sVar2 + 1;
      iVar5 = iVar5 + 0xc948;
    } while (sVar2 < 0x40);
    sVar2 = 0;
    do {
      iVar5 = (int)sVar2;
      (&DAT_007353f6)[iVar5] = *(undefined2 *)(*piVar1 + 0x3588 + iVar5 * 2);
      sVar2 = sVar2 + 1;
      (&DAT_007353fa)[iVar5] = *(undefined2 *)(*piVar1 + 0x358c + iVar5 * 2);
    } while (sVar2 < 2);
    FUN_004d6030(&DAT_00733b0c,*DAT_00863f18 + 0x5ede,0xf);
    FUN_004d6030(&DAT_00733b1c,*DAT_00863f18 + 0x5eee,0xf);
    DAT_00733b1b = 0;
    DAT_00733b2b = 0;
    FUN_004d8710(DAT_00863f18);
    FUN_00470390("load pilot data 8");
  }
  FUN_00470390("load pilot data 9");
  FUN_004f2350(local_160,0x40,local_20);
  FUN_004fc170(&DAT_00599acc,local_160);
  iVar5 = FUN_004eedb0(param_1);
  if (*(char *)(param_1 + iVar5 + -1) == ':') {
    iVar5 = FUN_004eedb0(param_1);
    *(undefined1 *)(param_1 + iVar5 + -1) = 0;
  }
  iVar5 = FUN_004d6150(param_1,0x3a);
  FUN_004d6030(&DAT_005997cc,iVar5 + 1,0x1f);
  iVar5 = FUN_004d6150(&DAT_005997cc,0x2e);
  if (iVar5 != 0) {
    puVar8 = (undefined1 *)FUN_004d6150(&DAT_005997cc,0x2e);
    *puVar8 = 0;
  }
  FUN_004fc170(&DAT_005997cc,&DAT_005997cc);
  FUN_00470390("making alias");
  FUN_004c7d40(param_1);
  *(undefined2 *)(DAT_005912a0 + 0xc8fa) = 0;
  *(undefined4 *)(DAT_005912a0 + 0xc8e4) = 0;
  *(short *)(DAT_005912a0 + 0xc8fc) =
       *(short *)(DAT_005912a4 + 0xa00 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) + -1;
  *(undefined4 *)(DAT_005912a0 + 0xc8f0) = 0;
  *(undefined4 *)(DAT_005912a0 + 0xc8e8) = 0;
  *(undefined4 *)(DAT_005912a0 + 0xc910) = 0;
  sVar2 = 1;
  iVar5 = 0xc948;
  do {
    if ((*(char *)(DAT_005912a0 + 0xb8 + iVar5) != '\0') &&
       (*(short *)(DAT_005912a0 + 0x9a + iVar5) == 0)) {
      if ((*(ushort *)(DAT_005912a4 + 0xa24 + *(short *)(DAT_005912a0 + 0x76 + iVar5) * 0xabc) &
          0x80) == 0) {
        *(undefined2 *)(DAT_005912a0 + 0xc8fc + iVar5) = 0;
      }
      else {
        *(short *)(DAT_005912a0 + 0xc8fc + iVar5) =
             *(short *)(DAT_005912a4 + 0xa00 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) + -1;
      }
    }
    sVar2 = sVar2 + 1;
    iVar5 = iVar5 + 0xc948;
  } while (sVar2 < 0x40);
  sVar2 = 0;
  iVar5 = 0;
  do {
    sVar3 = FUN_004683b0(100);
    *(short *)(DAT_005912a4 + 0xa2a + iVar5) = sVar3 + 1;
    sVar3 = FUN_004683b0(100);
    sVar2 = sVar2 + 1;
    *(short *)(DAT_005912a4 + 0xa2c + iVar5) = sVar3 + 1;
    iVar5 = iVar5 + 0xabc;
  } while (sVar2 < 0x300);
  sVar2 = 0;
  iVar5 = 0;
  do {
    sVar3 = FUN_004683b0(100);
    sVar2 = sVar2 + 1;
    *(short *)(DAT_005912c8 + 0x1e + iVar5) = sVar3 + 1;
    iVar5 = iVar5 + 0x37c;
  } while (sVar2 < 0x200);
  FUN_00470390("dumping pilot log");
  FUN_004ca2c0();
  if (local_11 != '\0') {
    return 0xffffffd2;
  }
  FUN_004f1000(local_20);
  return 0;
}

