/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004bd3c0
 * Entry: 004bd3c0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004bd3c0(void)

{
  short *psVar1;
  uint *puVar2;
  ushort *puVar3;
  float fVar4;
  byte bVar5;
  ushort uVar6;
  bool bVar7;
  float fVar8;
  float fVar9;
  int *piVar10;
  int *piVar11;
  char cVar12;
  undefined2 uVar13;
  short sVar14;
  int iVar15;
  undefined4 uVar16;
  short sVar17;
  int iVar18;
  int iVar19;
  undefined *puVar20;
  int iVar21;
  short sVar22;
  short sVar23;
  int iVar24;
  uint uVar25;
  short sVar26;
  uint uVar27;
  undefined2 auStackY_1099c [4];
  undefined2 auStackY_10994 [4];
  undefined2 auStackY_1098c [4];
  undefined2 auStackY_10984 [1038];
  short asStackY_10168 [4];
  short asStackY_10160 [15348];
  char acStackY_8978 [32704];
  char *pcVar28;
  short local_9a4;
  short local_9a2;
  short local_9a0;
  undefined4 local_99c;
  undefined2 local_998;
  undefined2 local_996;
  undefined4 local_98c;
  undefined2 local_988;
  undefined2 local_986;
  undefined1 local_97a [2];
  char acStack_978 [2048];
  undefined1 local_178 [4];
  undefined *local_174;
  int local_170;
  int local_16c;
  short local_168 [8];
  undefined1 *local_158;
  int local_154;
  uint local_150;
  uint local_14c;
  int *local_148;
  int local_144;
  int local_140;
  ushort local_13c;
  undefined4 local_13a;
  undefined *local_134;
  undefined *local_130;
  uint local_12c;
  undefined1 local_128 [256];
  undefined *local_28;
  float local_24;
  undefined *local_20;
  float local_1c;
  int local_18;
  int local_14;
  
  cVar12 = FUN_004cd0b0(0);
  if (cVar12 != '\0') {
    return;
  }
  FUN_00477c70(DAT_00596d10);
  local_14 = 0;
  local_148 = (int *)FUN_004ce470(0x73709a62);
  if ((short)local_148 == 0) {
    FUN_00470390(&DAT_0056de4d);
  }
  iVar24 = 0;
  local_134 = (undefined *)0x0;
  iVar19 = 0;
  do {
    *(undefined1 *)(DAT_005912a8 + 0x44 + iVar24) = 0;
    local_16c = (int)(short)local_134;
    iVar18 = local_16c + 0x80;
    DAT_00860090 = (int *)FUN_004ce250(0x73709a62,(int)(short)iVar18);
    if (DAT_00860090 == (int *)0x0) {
      *(undefined1 *)(DAT_005912a8 + 0x44 + iVar24) = 0;
      *(undefined1 *)(DAT_005912a8 + 0x45 + iVar24) = 0;
    }
    else {
      FUN_004d8b80(DAT_00860090);
      local_14 = local_14 + 1;
      FUN_004ce480(DAT_00860090,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005912a8 + iVar24 + 0x48,local_128,0x1f);
      *(undefined2 *)(DAT_005912a8 + 4 + iVar24) = *(undefined2 *)*DAT_00860090;
      *(undefined2 *)(DAT_005912a8 + 6 + iVar24) = *(undefined2 *)(*DAT_00860090 + 2);
      *(undefined2 *)(DAT_005912a8 + 0xe + iVar24) = *(undefined2 *)(*DAT_00860090 + 4);
      *(undefined4 *)(DAT_005912a8 + 0x30 + iVar24) = *(undefined4 *)(*DAT_00860090 + 6);
      *(undefined2 *)(DAT_005912a8 + 0x34 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x20);
      *(undefined2 *)(DAT_005912a8 + 10 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x14);
      *(undefined2 *)(DAT_005912a8 + 0xc + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x16);
      *(undefined2 *)(DAT_005912a8 + 0x12 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0xc);
      *(undefined2 *)(DAT_005912a8 + 0x26 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x18);
      *(undefined2 *)(DAT_005912a8 + 0x28 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x1a);
      *(undefined4 *)(DAT_005912a8 + 0x38 + iVar24) = *(undefined4 *)(*DAT_00860090 + 0x234);
      *(undefined2 *)(DAT_005912a8 + 0x46c + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x238);
      *(undefined2 *)(DAT_005912a8 + 0x2c + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x23a);
      if (*(short *)(DAT_005912a8 + 10 + iVar24) < 0x80) {
        *(undefined2 *)(DAT_005912a8 + 10 + iVar24) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912a8 + 10 + iVar24);
        *psVar1 = *psVar1 + -0x80;
      }
      *(undefined4 *)(DAT_005912a8 + 0x40 + iVar24) = *(undefined4 *)(*DAT_00860090 + 0x23c);
      *(undefined4 *)(DAT_005912a8 + 0x3c + iVar24) = *(undefined4 *)(DAT_005912a8 + 0x40 + iVar24);
      *(undefined2 *)(DAT_005912a8 + 0x10 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x240);
      *(undefined2 *)(DAT_005912a8 + 0x47a + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x242);
      *(undefined2 *)(DAT_005912a8 + 0x47c + iVar24) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x46e + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x244);
      if (*(short *)(DAT_005912a8 + 0x46e + iVar24) < 0) {
        *(undefined2 *)(DAT_005912a8 + 0x46e + iVar24) = 0xffff;
      }
      sVar14 = *(short *)(DAT_005912a8 + 0x10 + iVar24);
      if ((sVar14 < 0) || (0xff < sVar14)) {
        *(undefined2 *)(DAT_005912a8 + 0x10 + iVar24) = *(undefined2 *)(DAT_005912a8 + 0xe + iVar24)
        ;
      }
      FUN_004d6010(DAT_005912a8 + iVar24 + 0x266,*DAT_00860090 + 0x246);
      FUN_004d6010(DAT_005912a8 + iVar24 + 0x365,*DAT_00860090 + 0x345);
      *(undefined2 *)(DAT_005912a8 + 0x16 + iVar19 * 2) = *(undefined2 *)(*DAT_00860090 + 0xe);
      *(undefined2 *)(DAT_005912a8 + 0x18 + iVar19 * 2) = *(undefined2 *)(*DAT_00860090 + 0x10);
      *(undefined2 *)(DAT_005912a8 + 0x1a + iVar19 * 2) = *(undefined2 *)(*DAT_00860090 + 0x12);
      *(undefined2 *)(DAT_005912a8 + 0x16 + (iVar19 + 3) * 2) =
           *(undefined2 *)(*DAT_00860090 + 0x444);
      *(undefined2 *)(DAT_005912a8 + 0x16 + (iVar19 + 4) * 2) =
           *(undefined2 *)(*DAT_00860090 + 0x446);
      *(undefined2 *)(DAT_005912a8 + 0x16 + (iVar19 + 5) * 2) =
           *(undefined2 *)(*DAT_00860090 + 0x448);
      *(undefined2 *)(DAT_005912a8 + 0x16 + (iVar19 + 6) * 2) =
           *(undefined2 *)(*DAT_00860090 + 0x44a);
      *(undefined2 *)(DAT_005912a8 + 0x16 + (iVar19 + 7) * 2) =
           *(undefined2 *)(*DAT_00860090 + 0x44c);
      *(undefined1 *)(DAT_005912a8 + 0x44 + iVar24) = 1;
      *(undefined1 *)(DAT_005912a8 + 0x45 + iVar24) = 1;
      *(undefined1 *)(DAT_005912a8 + 0x46 + iVar24) = 0;
      *(undefined2 *)(DAT_005912a8 + 0x46a + iVar24) = *(undefined2 *)(*DAT_00860090 + 10);
      if (*(short *)(DAT_005912a8 + 0x46a + iVar24) < 1) {
        *(short *)(DAT_005912a8 + 0x46a + iVar24) = *(short *)(DAT_005912a8 + 0x12 + iVar24) * 1000;
      }
      *(undefined2 *)(DAT_005912a8 + 0x468 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x1e);
      *(undefined2 *)(DAT_005912a8 + 0x464 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x1c);
      *(undefined2 *)(DAT_005912a8 + 0x470 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x22);
      *(undefined2 *)(DAT_005912a8 + 0x472 + iVar24) = *(undefined2 *)(*DAT_00860090 + 0x24);
      sVar14 = 0;
      do {
        iVar15 = (int)sVar14;
        *(undefined2 *)(iVar19 * 2 + DAT_005912a8 + 0x47e + iVar15 * 2) =
             *(undefined2 *)(*DAT_00860090 + 0x26 + iVar15 * 2);
        if (*(short *)(iVar19 * 2 + DAT_005912a8 + 0x47e + iVar15 * 2) < 0x80) {
          *(undefined2 *)(iVar19 * 2 + DAT_005912a8 + 0x47e + iVar15 * 2) = 0xffff;
        }
        else {
          psVar1 = (short *)(iVar19 * 2 + DAT_005912a8 + 0x47e + iVar15 * 2);
          *psVar1 = *psVar1 + -0x80;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 8);
      sVar14 = *(short *)(DAT_005912a8 + 0x468 + iVar24);
      if (sVar14 < 0x3e9) {
        *(short *)(DAT_005912a8 + 0x466 + iVar24) = sVar14;
      }
      else if (sVar14 < 0x2711) {
        *(short *)(DAT_005912a8 + 0x466 + iVar24) = sVar14 / 10 + -100;
      }
      else {
        *(short *)(DAT_005912a8 + 0x466 + iVar24) = sVar14 / 10 + -1000;
      }
      if (*(short *)(DAT_005912a8 + 0x464 + iVar24) < 0x80) {
        *(undefined2 *)(DAT_005912a8 + 0x464 + iVar24) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912a8 + 0x464 + iVar24);
        *psVar1 = *psVar1 + -0x80;
      }
      if (*(short *)(DAT_005912a8 + 0x12 + iVar24) < 0) {
        *(undefined2 *)(DAT_005912a8 + 0x12 + iVar24) = 0;
      }
      FUN_004d6010(DAT_005912a8 + iVar24 + 0x68,*DAT_00860090 + 0x36);
      FUN_004d6010(DAT_005912a8 + iVar24 + 0x167,*DAT_00860090 + 0x135);
      if (*(short *)(DAT_005912a8 + 0x2c + iVar24) < 0x80) {
        *(undefined2 *)(DAT_005912a8 + 0x2c + iVar24) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912a8 + 0x2c + iVar24);
        *psVar1 = *psVar1 + -0x80;
      }
      FUN_004cd100(DAT_00860090,0x45e);
      FUN_004d8ba0(DAT_00860090);
      FUN_004ce370(DAT_00860090);
      if ((((*(uint *)(DAT_005912a8 + 0x30 + iVar24) & 1) != 0) &&
          ((*(ushort *)(DAT_005912a8 + 0x34 + iVar24) & 0x3000) == 0)) &&
         (cVar12 = FUN_004703c0(), cVar12 != '\0')) {
        sVar14 = *(short *)(DAT_005912a8 + 0x26 + iVar24);
        if (sVar14 < 0x80) {
          cVar12 = FUN_0047b7a0(0x50494354,
                                (int)(short)(*(short *)(DAT_005912a8 + 0xe + iVar24) + 10000));
          if (cVar12 == '\0') {
            FUN_00470120("warning: ");
            FUN_00470150(DAT_005912a8 + iVar24 + 0x48);
            FUN_00470120(&DAT_0056de7d);
            FUN_004701f0(iVar18);
            FUN_00470120(") lacks landing picture for stellar type\n");
          }
        }
        else {
          cVar12 = FUN_0047b7a0(0x50494354,(int)sVar14);
          if (cVar12 == '\0') {
            FUN_00470120("warning: ");
            FUN_00470150(DAT_005912a8 + iVar24 + 0x48);
            FUN_00470120(&DAT_0056de7d);
            FUN_004701f0(iVar18);
            FUN_00470120(") custom landing picture not found\n");
          }
        }
        cVar12 = FUN_0047b7a0(0x64917363,(int)(short)iVar18);
        if (cVar12 == '\0') {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a8 + iVar24 + 0x48);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(iVar18);
          FUN_00470120(") lacks landing description\n");
        }
        if (((*(uint *)(DAT_005912a8 + 0x30 + iVar24) & 0x40) != 0) &&
           (cVar12 = FUN_0047b7a0(0x64917363,(int)(short)((short)local_16c + 10000)), cVar12 == '\0'
           )) {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a8 + iVar24 + 0x48);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(iVar18);
          FUN_00470120(") has a bar but no bar description\n");
        }
      }
      FUN_004ab8d0(0);
    }
    if ((short)local_148 <= (short)local_14) break;
    iVar24 = iVar24 + 0x498;
    iVar19 = iVar19 + 0x24c;
    local_134 = (undefined *)((int)local_134 + 1);
  } while ((short)local_134 < 0x800);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_1c = 0.0;
  local_170 = FUN_004ce470(0x73d87374);
  if ((short)local_170 == 0) {
    FUN_00470390(&DAT_0056df59);
  }
  iVar19 = 0;
  local_158 = (undefined1 *)0x0;
  iVar24 = 0;
  do {
    *(undefined1 *)(DAT_005912b0 + 0x1eb + iVar19) = 0;
    *(undefined1 *)(DAT_005912b0 + 0x1ed + iVar19) = 0;
    *(undefined2 *)(DAT_005912b0 + 8 + iVar19) = 0x8001;
    sVar14 = 0;
    do {
      iVar15 = (int)sVar14;
      iVar18 = iVar24 * 2;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 10 + iVar15 * 2) = 0xffff;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0xc + iVar15 * 2) = 0xffff;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0xe + iVar15 * 2) = 0xffff;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0x10 + iVar15 * 2) = 0xffff;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0x12 + iVar15 * 2) = 0xffff;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0x14 + iVar15 * 2) = 0xffff;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0x16 + iVar15 * 2) = 0xffff;
      sVar14 = sVar14 + 8;
      *(undefined2 *)(iVar18 + DAT_005912b0 + 0x18 + iVar15 * 2) = 0xffff;
    } while (sVar14 < 0x10);
    local_130 = (undefined *)(int)(short)local_158;
    DAT_00860240 = (int *)FUN_004ce250(0x73d87374,(int)(short)((short)local_158 + 0x80));
    if (DAT_00860240 == (int *)0x0) {
      *(undefined1 *)(DAT_005912b0 + iVar19 + 0xec) = DAT_0056df7d;
    }
    else {
      FUN_004d8b80(DAT_00860240);
      local_1c = (float)((int)local_1c + 1);
      FUN_004ce480(DAT_00860240,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005912b0 + iVar19 + 0xcc,local_128,0x1f);
      *(undefined1 *)(DAT_005912b0 + 0x1eb + iVar19) = 1;
      *(undefined1 *)(DAT_005912b0 + 0x1ed + iVar19) = 1;
      *(undefined2 *)(DAT_005912b0 + 0x4a + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x44);
      *(undefined2 *)(DAT_005912b0 + 0x5a + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x54);
      *(undefined2 *)(DAT_005912b0 + 0x4c + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x46);
      *(undefined2 *)(DAT_005912b0 + 0x5c + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x56);
      *(undefined2 *)(DAT_005912b0 + 0x4e + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x48);
      *(undefined2 *)(DAT_005912b0 + 0x5e + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x58);
      *(undefined2 *)(DAT_005912b0 + 0x50 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x4a);
      *(undefined2 *)(DAT_005912b0 + 0x60 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x5a);
      *(undefined2 *)(DAT_005912b0 + 0x52 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x4c);
      *(undefined2 *)(DAT_005912b0 + 0x62 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x5c);
      *(undefined2 *)(DAT_005912b0 + 0x54 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x4e);
      *(undefined2 *)(DAT_005912b0 + 100 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x5e);
      *(undefined2 *)(DAT_005912b0 + 0x56 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x50);
      *(undefined2 *)(DAT_005912b0 + 0x66 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x60);
      *(undefined2 *)(DAT_005912b0 + 0x58 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x52);
      *(undefined2 *)(DAT_005912b0 + 0x68 + iVar24 * 2) = *(undefined2 *)(*DAT_00860240 + 0x62);
      *(undefined2 *)(DAT_005912b0 + 0x8e + iVar19) = *(undefined2 *)(*DAT_00860240 + 100);
      *(undefined2 *)(DAT_005912b0 + 8 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x66);
      *(undefined2 *)(DAT_005912b0 + 0x92 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x68);
      *(undefined2 *)(DAT_005912b0 + 0x94 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x6a);
      *(undefined2 *)(DAT_005912b0 + 0x96 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x6c);
      if (*(short *)(DAT_005912b0 + 0x94 + iVar19) < 1) {
        *(undefined2 *)(DAT_005912b0 + 0x94 + iVar19) = 0;
      }
      else {
        iVar18 = FUN_004bba90(DAT_00596d1c);
        sVar14 = *(short *)(iVar18 + 2);
        iVar18 = FUN_004bba90(DAT_00596d1c);
        local_28 = (undefined *)
                   ((float)(int)*(short *)(DAT_005912b0 + 0x94 + iVar19) *
                   ((float)((int)*(short *)(iVar18 + 6) - (int)sVar14) / (float)_DAT_00575e50));
        local_14 = (int)ROUND((float)local_28);
        local_24 = (float)local_28 - (float)local_14;
        if ((int)local_28 < 0) {
          uVar6 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)local_24);
        }
        *(ushort *)(DAT_005912b0 + 0x94 + iVar19) = (short)local_14 + uVar6;
        if (0x10 < *(short *)(DAT_005912b0 + 0x94 + iVar19)) {
          *(undefined2 *)(DAT_005912b0 + 0x94 + iVar19) = 0x10;
        }
      }
      *(undefined2 *)(DAT_005912b0 + 500 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x94);
      *(undefined2 *)(DAT_005912b0 + iVar19) = *(undefined2 *)*DAT_00860240;
      *(undefined2 *)(DAT_005912b0 + 2 + iVar19) = *(undefined2 *)(*DAT_00860240 + 2);
      sVar14 = *(short *)(DAT_005912b0 + 8 + iVar19);
      if ((sVar14 < 0x80) || (0x17f < sVar14)) {
        *(undefined2 *)(DAT_005912b0 + 8 + iVar19) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912b0 + 8 + iVar19);
        *psVar1 = *psVar1 + -0x80;
      }
      *(short *)(DAT_005912b0 + 0x1ee + iVar19) =
           (short)((*(uint *)(*DAT_00860240 + 0x8e) >> 0x10 & 0xff) << 8);
      *(short *)(DAT_005912b0 + 0x1f0 + iVar19) =
           (short)((*(uint *)(*DAT_00860240 + 0x8e) >> 8 & 0xff) << 8);
      *(short *)(DAT_005912b0 + 0x1f2 + iVar19) = *(short *)(*DAT_00860240 + 0x8e) << 8;
      if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
        uVar16 = FUN_004b6960(DAT_005912b0 + iVar19 + 0x1ee);
        *(undefined4 *)(DAT_005912b0 + 0x1f8 + iVar19) = uVar16;
      }
      else {
        puVar3 = (ushort *)(DAT_005912b0 + 0x1ee + iVar19);
        *puVar3 = *puVar3 & 0xfc00;
        puVar3 = (ushort *)(DAT_005912b0 + 0x1f0 + iVar19);
        *puVar3 = *puVar3 & 0xfc00;
        puVar3 = (ushort *)(DAT_005912b0 + 0x1f2 + iVar19);
        *puVar3 = *puVar3 & 0xfc00;
        *(uint *)(DAT_005912b0 + 0x1f8 + iVar19) =
             ((int)(*(ushort *)(DAT_005912b0 + 0x1f0 + iVar19) + 0x801) >> 0xb & 0x1fU) << 5 |
             ((int)(*(ushort *)(DAT_005912b0 + 0x1ee + iVar19) + 0x801) >> 0xb & 0x1fU) << 10 |
             (int)(*(ushort *)(DAT_005912b0 + 0x1f2 + iVar19) + 0x801) >> 0xb & 0x1fU;
      }
      *(undefined2 *)(DAT_005912b0 + 0xbc + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x92);
      sVar14 = *(short *)(DAT_005912b0 + 0xbc + iVar19);
      if (sVar14 < 0x65) {
        if ((sVar14 < 8) && (0 < sVar14)) {
          *(undefined2 *)(DAT_005912b0 + 0xbc + iVar19) = 0;
        }
        else if (sVar14 < 0) {
          *(undefined2 *)(DAT_005912b0 + 0xbc + iVar19) = 0xffff;
        }
      }
      else {
        *(undefined2 *)(DAT_005912b0 + 0xbc + iVar19) = 100;
      }
      local_150 = 0;
      *(undefined2 *)(DAT_005912b0 + 0x8a + iVar19) = 0;
      *(undefined2 *)(DAT_005912b0 + 0x8c + iVar19) = 0;
      local_20 = (undefined *)0x0;
      do {
        iVar18 = (int)(short)local_20;
        uVar6 = *(ushort *)(iVar24 * 2 + DAT_005912b0 + 0x4a + iVar18 * 2);
        if (((short)uVar6 < 0x80) || (0x27f < (short)uVar6)) {
          if (((short)uVar6 < -0x7f) && (-0x180 < (short)uVar6)) {
            *(ushort *)
             (iVar24 * 2 + DAT_005912b0 + 0x6a + *(short *)(iVar19 + 0x8a + DAT_005912b0) * 2) =
                 ((uVar6 ^ (short)uVar6 >> 0xf) - ((short)uVar6 >> 0xf)) + -0x80;
            *(undefined2 *)
             (iVar24 * 2 + DAT_005912b0 + 0x7a + *(short *)(iVar19 + 0x8a + DAT_005912b0) * 2) =
                 *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x5a + iVar18 * 2);
            iVar15 = DAT_005912b0;
            psVar1 = (short *)(iVar19 + 0x8a + DAT_005912b0);
            *psVar1 = *psVar1 + 1;
            psVar1 = (short *)(iVar19 + 0x8c + iVar15);
            *psVar1 = *psVar1 + *(short *)(iVar24 * 2 + iVar15 + 0x5a + iVar18 * 2);
          }
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x4a + iVar18 * 2) = 0xffff;
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x5a + iVar18 * 2) = 0;
        }
        else {
          psVar1 = (short *)(iVar24 * 2 + DAT_005912b0 + 0x4a + iVar18 * 2);
          *psVar1 = *psVar1 + -0x80;
          local_150 = (uint)(ushort)((short)local_150 +
                                    *(short *)(iVar24 * 2 + DAT_005912b0 + 0x5a + iVar18 * 2));
        }
        local_20 = (undefined *)((int)local_20 + 1);
      } while ((short)local_20 < 8);
      if (((short)local_150 != 100) && (0 < (short)local_150)) {
        fVar9 = (float)_DAT_00575e48 / (float)(int)(short)local_150;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 0x5a + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 0x5a + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 0x5c + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 0x5c + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 0x5e + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 0x5e + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 0x60 + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 0x60 + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 0x62 + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 0x62 + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 100 + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 100 + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(int)*(short *)(DAT_005912b0 + 0x66 + iVar24 * 2) * fVar9;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        *(ushort *)(DAT_005912b0 + 0x66 + iVar24 * 2) = (short)(int)ROUND(fVar4) + uVar6;
        local_28 = (undefined *)((float)(int)*(short *)(DAT_005912b0 + 0x68 + iVar24 * 2) * fVar9);
        local_14 = (int)ROUND((float)local_28);
        local_24 = (float)local_28 - (float)local_14;
        if ((int)local_28 < 0) {
          uVar6 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)local_24);
        }
        *(ushort *)(DAT_005912b0 + 0x68 + iVar24 * 2) = (short)local_14 + uVar6;
      }
      sVar14 = 0;
      do {
        iVar18 = (int)sVar14;
        sVar22 = *(short *)(*DAT_00860240 + 4 + iVar18 * 2);
        if ((sVar22 < 0x80) || (0x87f < sVar22)) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 10 + iVar18 * 2) = 0xffff;
        }
        else {
          *(short *)(iVar24 * 2 + DAT_005912b0 + 10 + iVar18 * 2) = sVar22 + -0x80;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 0x10);
      sVar14 = 0;
      local_148 = (int *)((int)local_130 + 0x80);
      do {
        iVar18 = (int)sVar14;
        sVar22 = *(short *)(*DAT_00860240 + 0x24 + iVar18 * 2);
        if ((sVar22 < 0x80) || (0x87f < sVar22)) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x2a + iVar18 * 2) = 0xffff;
        }
        else {
          *(short *)(iVar24 * 2 + DAT_005912b0 + 0x2a + iVar18 * 2) = sVar22 + -0x80;
          if (*(char *)(DAT_005912a8 + 0x45 +
                       *(short *)(iVar24 * 2 + DAT_005912b0 + 0x2a + iVar18 * 2) * 0x498) == '\0') {
            FUN_00470120("warning: ignoring reference to nonexistent stellar ID ");
            FUN_004701f0(*(short *)(iVar24 * 2 + DAT_005912b0 + 0x2a + iVar18 * 2) + 0x80);
            FUN_00470120(" in system ");
            FUN_00470150(DAT_005912b0 + iVar19 + 0xcc);
            FUN_00470120(&DAT_0056de7d);
            FUN_004701f0(local_148);
            FUN_00470120(&DAT_0056de49);
            *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x2a + iVar18 * 2) = 0xffff;
          }
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 0x10);
      sVar14 = 0;
      do {
        iVar18 = (int)sVar14;
        *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x98 + iVar18 * 2) =
             *(undefined2 *)(*DAT_00860240 + 0x6e + iVar18 * 2);
        *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0xa8 + iVar18 * 2) =
             *(undefined2 *)(*DAT_00860240 + 0x7e + iVar18 * 2);
        sVar22 = *(short *)(iVar24 * 2 + DAT_005912b0 + 0x98 + iVar18 * 2);
        if ((sVar22 < 0x80) || (0x47e < sVar22)) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0x98 + iVar18 * 2) = 0xffff;
        }
        else {
          psVar1 = (short *)(iVar24 * 2 + DAT_005912b0 + 0x98 + iVar18 * 2);
          *psVar1 = *psVar1 + -0x80;
        }
        if (*(short *)(iVar24 * 2 + DAT_005912b0 + 0xa8 + iVar18 * 2) < 0) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0xa8 + iVar18 * 2) = 0;
        }
        if (100 < *(short *)(iVar24 * 2 + DAT_005912b0 + 0xa8 + iVar18 * 2)) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b0 + 0xa8 + iVar18 * 2) = 100;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 8);
      *(undefined2 *)(DAT_005912b0 + 0xbe + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x196);
      *(undefined2 *)(DAT_005912b0 + 0xc0 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x198);
      *(undefined2 *)(DAT_005912b0 + 0xc2 + iVar19) = *(undefined2 *)(*DAT_00860240 + 0x19a);
      if (*(short *)(DAT_005912b0 + 0xbe + iVar19) < 0x80) {
        *(undefined2 *)(DAT_005912b0 + 0xbe + iVar19) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912b0 + 0xbe + iVar19);
        *psVar1 = *psVar1 + -0x80;
        if (*(short *)(DAT_005912b0 + 0xc2 + iVar19) < 1) {
          *(undefined2 *)(DAT_005912b0 + 0xc2 + iVar19) = 1;
        }
      }
      *(undefined4 *)(DAT_005912b0 + 200 + iVar19) = 0;
      *(undefined2 *)(DAT_005912b0 + 0xc4 + iVar19) = 0;
      FUN_004d6010(DAT_005912b0 + iVar19 + 0xec,*DAT_00860240 + 0x96);
      FUN_004cd100(DAT_00860240,0x1ac);
      FUN_004d8ba0(DAT_00860240);
      FUN_004ce370(DAT_00860240);
      FUN_004ab8d0(0);
    }
    if ((short)local_170 <= local_1c._0_2_) break;
    iVar19 = iVar19 + 0x1fc;
    iVar24 = iVar24 + 0xfe;
    local_158 = (undefined1 *)((int)local_158 + 1);
  } while ((short)local_158 < 0x800);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  sVar14 = 0;
  iVar19 = 0;
  do {
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar19) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar19) = 0xffff;
    iVar24 = (short)(sVar14 + 1) * 0x1fc;
    iVar19 = iVar19 + 0xfe0;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar24) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar24) = 0xffff;
    iVar24 = (short)(sVar14 + 2) * 0x1fc;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar24) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar24) = 0xffff;
    iVar24 = (short)(sVar14 + 3) * 0x1fc;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar24) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar24) = 0xffff;
    iVar24 = (short)(sVar14 + 4) * 0x1fc;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar24) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar24) = 0xffff;
    iVar24 = (short)(sVar14 + 5) * 0x1fc;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar24) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar24) = 0xffff;
    iVar18 = (short)(sVar14 + 6) * 0x1fc;
    sVar22 = sVar14 + 7;
    sVar14 = sVar14 + 8;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar18) = 0xffff;
    iVar24 = sVar22 * 0x1fc;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xba + iVar24) = 0xffff;
    *(undefined2 *)(DAT_005912b0 + 0xb8 + iVar24) = 0xffff;
  } while (sVar14 < 0x800);
  sVar14 = 0;
  iVar19 = 0;
  do {
    if ((*(char *)(DAT_005912b0 + 0x1eb + iVar19) != '\0') &&
       (*(short *)(DAT_005912b0 + 0xba + iVar19) == -1)) {
      sVar17 = 0;
      *(short *)(DAT_005912b0 + 0xba + iVar19) = sVar14;
      iVar24 = 0;
      sVar22 = sVar14;
      do {
        if ((((*(char *)(DAT_005912b0 + 0x1eb + iVar24) != '\0') &&
             (*(short *)(DAT_005912b0 + iVar24) == *(short *)(iVar19 + DAT_005912b0))) &&
            (*(short *)(DAT_005912b0 + 2 + iVar24) == *(short *)(iVar19 + 2 + DAT_005912b0))) &&
           ((*(short *)(DAT_005912b0 + 0xba + iVar24) == -1 || (sVar14 < sVar17)))) {
          *(short *)(DAT_005912b0 + 0xb8 + sVar22 * 0x1fc) = sVar17;
          *(short *)(DAT_005912b0 + 0xba + iVar24) = sVar14;
          sVar22 = sVar17;
        }
        sVar17 = sVar17 + 1;
        iVar24 = iVar24 + 0x1fc;
      } while (sVar17 < 0x800);
    }
    sVar14 = sVar14 + 1;
    iVar19 = iVar19 + 0x1fc;
  } while (sVar14 < 0x800);
  iVar24 = 0;
  local_134 = (undefined *)0x0;
  iVar19 = 0;
  do {
    if (*(char *)(DAT_005912b0 + 0x1ed + iVar24) != '\0') {
      sVar14 = 0;
      local_144 = (short)local_134 + 0x80;
      do {
        sVar22 = *(short *)(iVar19 * 2 + DAT_005912b0 + 10 + sVar14 * 2);
        if ((sVar22 != -1) && (*(char *)(DAT_005912b0 + 0x1ed + sVar22 * 0x1fc) == '\0')) {
          *(undefined2 *)(iVar19 * 2 + DAT_005912b0 + 10 + sVar14 * 2) = 0xffff;
          FUN_00470120("warning: ignoring link from ");
          FUN_00470150(DAT_005912b0 + iVar24 + 0xcc);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(local_144);
          FUN_00470120(") to nonexistent system ");
          FUN_004701f0(sVar22 + 0x80);
          FUN_00470120(&DAT_0056dfbd);
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 0x10);
    }
    iVar24 = iVar24 + 0x1fc;
    iVar19 = iVar19 + 0xfe;
    local_134 = (undefined *)((int)local_134 + 1);
  } while ((short)local_134 < 0x800);
  local_130 = (undefined *)0x0;
  local_140 = 0;
  local_18 = 0;
  do {
    if (*(char *)(DAT_005912b0 + 0x1ed + local_140) != '\0') {
      sVar14 = 0;
      do {
        iVar19 = (int)sVar14;
        sVar22 = *(short *)(local_18 * 2 + DAT_005912b0 + 10 + iVar19 * 2);
        if (sVar22 != -1) {
          uVar13 = FUN_0046b9b0((int)sVar22);
          *(undefined2 *)(local_18 * 2 + DAT_005912b0 + 10 + iVar19 * 2) = uVar13;
          sVar22 = FUN_0046b9b0((int)(short)local_130);
          if (*(short *)(local_18 * 2 + DAT_005912b0 + 10 + iVar19 * 2) == sVar22) {
            *(undefined2 *)(local_18 * 2 + DAT_005912b0 + 10 + iVar19 * 2) = 0xffff;
          }
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 0x10);
      sVar14 = 0;
      do {
        local_12c = (uint)sVar14;
        sVar22 = *(short *)(local_18 * 2 + DAT_005912b0 + 10 + local_12c * 2);
        if (sVar22 != -1) {
          sVar23 = 0;
          sVar26 = 0;
          sVar17 = 0;
          if (-1 < sVar14) {
            do {
              sVar23 = sVar17;
              if (*(short *)(local_18 * 2 + DAT_005912b0 + 10 + sVar26 * 2) == sVar22) {
                sVar23 = sVar23 + 1;
              }
              sVar26 = sVar26 + 1;
              sVar17 = sVar23;
            } while (sVar26 <= sVar14);
          }
          if (1 < sVar23) {
            *(undefined2 *)(local_18 * 2 + DAT_005912b0 + 10 + local_12c * 2) = 0xffff;
          }
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 0x10);
    }
    local_140 = local_140 + 0x1fc;
    local_18 = local_18 + 0xfe;
    local_130 = (undefined *)((int)local_130 + 1);
  } while ((short)local_130 < 0x800);
  local_18 = 0;
  local_1c = 0.0;
  local_16c = 0;
  do {
    if (*(char *)(DAT_005912b0 + 0x1ed + (int)local_1c) != '\0') {
      local_150 = (int)(short)local_18 + 0x80;
      local_130 = (undefined *)0x0;
      do {
        sVar14 = *(short *)(local_16c * 2 + DAT_005912b0 + 10 + (short)local_130 * 2);
        if (sVar14 != -1) {
          local_14 = FUN_0046b9b0((int)sVar14);
          sVar14 = (short)local_14;
          if (((-1 < sVar14) && (sVar14 < 0x800)) && (sVar14 != (short)local_18)) {
            iVar19 = (int)sVar14;
            sVar14 = 0;
            bVar7 = false;
            local_20 = (undefined *)iVar19;
            do {
              if (*(short *)(iVar19 * 0x1fc + DAT_005912b0 + 10 + sVar14 * 2) != -1) {
                sVar22 = FUN_0046b9b0((int)(short)local_18);
                sVar17 = FUN_0046b9b0((int)*(short *)(iVar19 * 0x1fc + DAT_005912b0 + 10 +
                                                     sVar14 * 2));
                if (sVar17 == sVar22) {
                  bVar7 = true;
                  break;
                }
              }
              sVar14 = sVar14 + 1;
            } while (sVar14 < 0x10);
            if (!bVar7) {
              FUN_00470120("warning: assuming implicit reciprocal link from ");
              FUN_00470150(DAT_005912b0 + (int)local_1c + 0xcc);
              FUN_00470120(&DAT_0056de7d);
              FUN_004701f0(local_150);
              FUN_00470120(") to ");
              FUN_00470150((int)local_20 * 0x1fc + DAT_005912b0 + 0xcc);
              FUN_00470120(&DAT_0056de7d);
              FUN_004701f0((short)local_14 + 0x80);
              FUN_00470120(&DAT_0056de49);
              sVar14 = 0;
              do {
                if (*(short *)(DAT_005912b0 + iVar19 * 0x1fc + 10 + sVar14 * 2) == -1) {
                  uVar13 = FUN_0046b9b0((int)(short)local_18);
                  *(undefined2 *)(DAT_005912b0 + 10 + (iVar19 * 0xfe + (int)sVar14) * 2) = uVar13;
                  break;
                }
                sVar14 = sVar14 + 1;
              } while (sVar14 < 0x10);
            }
          }
        }
        local_130 = (undefined *)((int)local_130 + 1);
      } while ((short)local_130 < 0x10);
    }
    local_1c = (float)((int)local_1c + 0x1fc);
    local_16c = local_16c + 0xfe;
    local_18 = local_18 + 1;
  } while ((short)local_18 < 0x800);
  cVar12 = FUN_004703c0();
  if (cVar12 != '\0') {
    sVar14 = 0;
    do {
      acStack_978[sVar14] = '\0';
      acStack_978[(short)(sVar14 + 1)] = '\0';
      sVar17 = sVar14 + 5;
      sVar23 = sVar14 + 6;
      sVar22 = sVar14 + 7;
      acStack_978[(short)(sVar14 + 2)] = '\0';
      acStack_978[(short)(sVar14 + 3)] = '\0';
      acStack_978[(short)(sVar14 + 4)] = '\0';
      sVar14 = sVar14 + 8;
      acStack_978[sVar17] = '\0';
      acStack_978[sVar23] = '\0';
      acStack_978[sVar22] = '\0';
    } while (sVar14 < 0x800);
    sVar14 = 0;
    iVar19 = 0;
    do {
      sVar22 = 0;
      do {
        sVar17 = *(short *)(DAT_005912b0 + iVar19 * 2 + 0x2a + sVar22 * 2);
        if ((-1 < sVar17) && (sVar17 < 0x800)) {
          acStack_978[sVar17] = '\x01';
        }
        sVar22 = sVar22 + 1;
      } while (sVar22 < 0x10);
      sVar14 = sVar14 + 1;
      iVar19 = iVar19 + 0xfe;
    } while (sVar14 < 0x800);
    sVar14 = 0;
    iVar19 = 0;
    do {
      if ((*(char *)(DAT_005912a8 + 0x45 + iVar19) != '\0') && (acStack_978[sVar14] == '\0')) {
        *(undefined1 *)(DAT_005912a8 + 0x44 + iVar19) = 0;
        *(undefined1 *)(DAT_005912a8 + 0x45 + iVar19) = 0;
        FUN_00470120("warning: stellar ");
        if (*(char *)(DAT_005912a8 + 0x48 + iVar19) == '\0') {
          FUN_00470120(&DAT_0056e0b5);
        }
        else {
          FUN_00470150(DAT_005912a8 + iVar19 + 0x48);
        }
        FUN_00470120(&DAT_0056de7d);
        FUN_004701f0(sVar14 + 0x80);
        FUN_00470120(") does not exist in any system\n");
      }
      sVar14 = sVar14 + 1;
      iVar19 = iVar19 + 0x498;
    } while (sVar14 < 0x800);
  }
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_170 = 0;
  local_14 = FUN_004ce470(0x6f9f7466);
  iVar19 = 0;
  iVar24 = 0;
  local_134 = (undefined *)0x0;
  local_174 = &DAT_005dc1cc;
  local_158 = &DAT_0063cccc;
  local_20 = &DAT_0065cccc;
  do {
    local_130 = (undefined *)(int)(short)local_134;
    iVar18 = (int)local_130 + 0x80;
    DAT_00860e1c = (int *)FUN_004ce250(0x6f9f7466,(int)(short)iVar18);
    if (DAT_00860e1c == (int *)0x0) {
      *(undefined1 *)(DAT_005912c8 + iVar19 + 0x6a) = DAT_0056df7d;
      *(undefined1 *)(DAT_005912c8 + iVar19 + 0x169) = DAT_0056df7d;
      *(undefined1 *)(DAT_005912c8 + iVar19 + 0x268) = DAT_0056df7d;
      *(undefined2 *)(DAT_005912c8 + iVar19) = 0x7fff;
      *(undefined2 *)(DAT_005912c8 + 2 + iVar19) = 0;
      *(undefined2 *)(DAT_005912c8 + 4 + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 0xc + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 6 + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 0xe + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 8 + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 0x10 + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 10 + iVar24 * 2) = 0;
      *(undefined2 *)(DAT_005912c8 + 0x12 + iVar24 * 2) = 0;
    }
    else {
      local_170 = local_170 + 1;
      FUN_004d8b80(DAT_00860e1c);
      *(undefined2 *)(DAT_005912c8 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 4);
      *(undefined4 *)(DAT_005912c8 + 0x24 + iVar19) = *(undefined4 *)(*DAT_00860e1c + 0xe);
      *(undefined2 *)(DAT_005912c8 + 2 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 2);
      *(undefined2 *)(DAT_005912c8 + 4 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 6);
      *(undefined2 *)(DAT_005912c8 + 0xc + iVar19) = *(undefined2 *)(*DAT_00860e1c + 8);
      *(undefined2 *)(DAT_005912c8 + 0x14 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 10);
      *(undefined2 *)(DAT_005912c8 + 0x18 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x3ec);
      *(undefined2 *)(DAT_005912c8 + 0x1a + iVar19) = *(undefined2 *)*DAT_00860e1c;
      *(undefined2 *)(DAT_005912c8 + 0x28 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x3ee);
      *(undefined2 *)(DAT_005912c8 + 0x1c + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x3f0);
      if (*(short *)(DAT_005912c8 + 0x1c + iVar19) < 0) {
        *(undefined2 *)(DAT_005912c8 + 0x1c + iVar19) = 0;
      }
      if (100 < *(short *)(DAT_005912c8 + 0x1c + iVar19)) {
        *(undefined2 *)(DAT_005912c8 + 0x1c + iVar19) = 100;
      }
      *(undefined2 *)(DAT_005912c8 + 0x22 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x3f2);
      sVar14 = *(short *)(DAT_005912c8 + 0x22 + iVar19);
      if (((((sVar14 < 0x80) || (0x17f < sVar14)) && ((sVar14 < 0x468 || (0x567 < sVar14)))) &&
          ((sVar14 < 0x850 || (0x94f < sVar14)))) && ((sVar14 < 0xc38 || (0xd37 < sVar14)))) {
        *(undefined2 *)(DAT_005912c8 + 0x22 + iVar19) = 0xffff;
      }
      FUN_004d6010(DAT_005912c8 + iVar19 + 0x6a,*DAT_00860e1c + 0x2e);
      FUN_004d6010(DAT_005912c8 + iVar19 + 0x169,*DAT_00860e1c + 0x12d);
      FUN_004d6010(DAT_005912c8 + iVar19 + 0x268,*DAT_00860e1c + 0x22c);
      FUN_004cd100(DAT_00860e1c,0x404);
      *(undefined1 *)(DAT_005912c8 + 0x378 + iVar19) = 0;
      *(undefined2 *)(DAT_005912c8 + 0x16 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0xc);
      if ((*(ushort *)(DAT_005912c8 + 0x16 + iVar19) & 4) != 0) {
        *(undefined1 *)(DAT_005912c8 + 0x378 + iVar19) = 1;
      }
      FUN_004ce480(DAT_00860e1c,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005912c8 + iVar19 + 0x2a,local_128,0x3f);
      *(undefined2 *)(DAT_005912c8 + 6 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x12);
      *(undefined2 *)(DAT_005912c8 + 0xe + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x14);
      *(undefined2 *)(DAT_005912c8 + 8 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x16);
      *(undefined2 *)(DAT_005912c8 + 0x10 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x18);
      *(undefined2 *)(DAT_005912c8 + 10 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x1a);
      *(undefined2 *)(DAT_005912c8 + 0x12 + iVar19) = *(undefined2 *)(*DAT_00860e1c + 0x1c);
      sVar14 = 0;
      do {
        iVar15 = (int)sVar14;
        sVar22 = *(short *)(iVar24 * 2 + DAT_005912c8 + 4 + iVar15 * 2);
        if ((((sVar22 == 1) || (sVar22 == 3)) || (sVar22 == 0x15)) &&
           (0x7f < *(short *)(iVar24 * 2 + DAT_005912c8 + 0xc + iVar15 * 2))) {
          psVar1 = (short *)(iVar24 * 2 + DAT_005912c8 + 0xc + iVar15 * 2);
          *psVar1 = *psVar1 + -0x80;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 4);
      *(undefined4 *)(DAT_005912c8 + 0x368 + iVar19) = *(undefined4 *)(*DAT_00860e1c + 0x1e);
      *(undefined4 *)(DAT_005912c8 + 0x36c + iVar19) = *(undefined4 *)(*DAT_00860e1c + 0x22);
      *(undefined4 *)(DAT_005912c8 + 0x370 + iVar19) = *(undefined4 *)(*DAT_00860e1c + 0x26);
      *(undefined4 *)(DAT_005912c8 + 0x374 + iVar19) = *(undefined4 *)(*DAT_00860e1c + 0x2a);
      FUN_004d6010(local_174,*DAT_00860e1c + 0x32b);
      FUN_004d6010(local_158,*DAT_00860e1c + 0x36b);
      FUN_004d6010(local_20,*DAT_00860e1c + 0x3ab);
      FUN_0046d380(local_174);
      FUN_0046d380(local_158);
      FUN_0046d380(local_20);
      FUN_004d8ba0(DAT_00860e1c);
      FUN_004ce370(DAT_00860e1c);
      if ((0 < *(short *)(DAT_005912c8 + 0x1c + iVar19)) &&
         (cVar12 = FUN_004703c0(), cVar12 != '\0')) {
        cVar12 = FUN_0047b7a0(0x50494354,(int)(short)((short)local_130 + 6000));
        if (cVar12 == '\0') {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912c8 + iVar19 + 0x2a);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(iVar18);
          FUN_00470120(") lacks outfit picture\n");
        }
        cVar12 = FUN_0047b7a0(0x64917363,(int)(short)((short)local_130 + 3000));
        if (cVar12 == '\0') {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912c8 + iVar19 + 0x2a);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(iVar18);
          FUN_00470120(") lacks description\n");
        }
      }
      FUN_004ab8d0(0);
    }
    if ((short)local_14 <= (short)local_170) break;
    iVar19 = iVar19 + 0x37c;
    iVar24 = iVar24 + 0x1be;
    local_174 = local_174 + 0x100;
    local_158 = local_158 + 0x100;
    local_20 = local_20 + 0x100;
    local_134 = (undefined *)((int)local_134 + 1);
  } while ((short)local_134 < 0x200);
  local_1c = 0.0;
  local_20 = (undefined *)0x0;
  iVar19 = 0;
  do {
    iVar24 = DAT_005912c8;
    *(short *)(DAT_005912c8 + 0x20 + (int)local_20) = local_1c._0_2_;
    if (*(short *)(iVar24 + (int)local_20) < 0x7fff) {
      bVar5 = (&DAT_0063cccc)[iVar19];
      local_130 = (undefined *)(uint)bVar5;
      if ((bVar5 != 0) && (local_14 = 0, 0 < local_1c._0_2_)) {
        local_12c = 0;
        iVar24 = 0;
        do {
          if (((*(short *)(DAT_005912c8 + local_12c) < 0x7fff) && ((&DAT_0063cccc)[iVar24] != 0)) &&
             (bVar5 == (&DAT_0063cccc)[iVar24])) {
            sVar14 = 0;
            while ((uVar27 = (uint)sVar14, (int)uVar27 < (int)local_130 &&
                   ((&DAT_0063cccd)[iVar19 + uVar27] == (&DAT_0063cccd)[iVar24 + uVar27]))) {
              sVar14 = sVar14 + 1;
            }
            if ((undefined *)uVar27 == local_130) {
              *(short *)(DAT_005912c8 + 0x20 + (int)local_20) = (short)local_14;
              break;
            }
          }
          local_12c = local_12c + 0x37c;
          iVar24 = iVar24 + 0x100;
          local_14 = local_14 + 1;
        } while ((short)local_14 < local_1c._0_2_);
      }
    }
    local_20 = (undefined *)((int)local_20 + 0x37c);
    iVar19 = iVar19 + 0x100;
    local_1c = (float)((int)local_1c + 1);
  } while (local_1c._0_2_ < 0x200);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_170 = 0;
  local_174 = (undefined *)FUN_004ce470(0x77916170);
  sVar14 = 0;
  iVar19 = 0;
  do {
    *(undefined2 *)(DAT_005912b4 + 6 + iVar19) = 0xd8f1;
    *(undefined2 *)(DAT_005912b4 + 6 + (short)(sVar14 + 1) * 200) = 0xd8f1;
    *(undefined2 *)(DAT_005912b4 + 6 + (short)(sVar14 + 2) * 200) = 0xd8f1;
    *(undefined2 *)(DAT_005912b4 + 6 + (short)(sVar14 + 3) * 200) = 0xd8f1;
    *(undefined2 *)(DAT_005912b4 + 6 + (short)(sVar14 + 4) * 200) = 0xd8f1;
    *(undefined2 *)(DAT_005912b4 + 6 + (short)(sVar14 + 5) * 200) = 0xd8f1;
    sVar22 = sVar14 + 7;
    *(undefined2 *)(DAT_005912b4 + 6 + (short)(sVar14 + 6) * 200) = 0xd8f1;
    sVar14 = sVar14 + 8;
    iVar19 = iVar19 + 0x640;
    *(undefined2 *)(DAT_005912b4 + 6 + sVar22 * 200) = 0xd8f1;
  } while (sVar14 < 0x100);
  iVar19 = 0;
  iVar24 = 0;
  local_154 = 0;
  local_148 = (int *)&DAT_00599bcc;
  local_20 = (undefined *)0x0;
  do {
    DAT_00860a14 = (int *)FUN_004ce250(0x77916170,(int)(short)((short)local_154 + 0x80));
    if (DAT_00860a14 != (int *)0x0) {
      local_170 = local_170 + 1;
      FUN_004d8b80(DAT_00860a14);
      *(float *)(DAT_005912b4 + 0x30 + iVar19) = (float)(int)*(short *)*DAT_00860a14;
      *(undefined2 *)(DAT_005912b4 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 2);
      *(undefined2 *)(DAT_005912b4 + 2 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 4);
      *(undefined2 *)(DAT_005912b4 + 4 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 6);
      *(undefined2 *)(DAT_005912b4 + 6 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 8);
      *(float *)(DAT_005912b4 + 0x2c + iVar19) =
           (float)(int)*(short *)(*DAT_00860a14 + 10) / (float)_DAT_00575e48;
      *(undefined2 *)(DAT_005912b4 + 8 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0xc);
      *(undefined2 *)(DAT_005912b4 + 10 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0xe);
      *(undefined2 *)(DAT_005912b4 + 0xc + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x10);
      *(undefined2 *)(DAT_005912b4 + 0xe + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x12);
      *(undefined2 *)(DAT_005912b4 + 0x10 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x14);
      *(undefined2 *)(DAT_005912b4 + 0x12 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x56);
      *(undefined2 *)(DAT_005912b4 + 0x14 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x16);
      *(undefined2 *)(DAT_005912b4 + 0x16 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x18);
      *(undefined2 *)(DAT_005912b4 + 0x18 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x1a);
      *(undefined2 *)(DAT_005912b4 + 0x20 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x1c);
      *(undefined2 *)(DAT_005912b4 + 0x22 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x48);
      *(undefined2 *)(DAT_005912b4 + 0x24 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x66);
      *(undefined2 *)(DAT_005912b4 + 0x6e + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x68);
      *(undefined2 *)(DAT_005912b4 + 0x1e + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x6c);
      *(undefined2 *)(DAT_005912b4 + 0x26 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x1e);
      *(undefined2 *)(DAT_005912b4 + 0x6a + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x4a);
      *(undefined2 *)(DAT_005912b4 + 0x6c + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x58);
      *(undefined2 *)(DAT_005912b4 + 0xb4 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x5a);
      *(undefined2 *)(DAT_005912b4 + 0xb6 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x5c);
      local_14 = (int)*(short *)(*DAT_00860a14 + 0x6a);
      local_1c = (float)local_14 * (float)_DAT_00575e58;
      *(float *)(DAT_005912b4 + 0x58 + iVar19) = local_1c;
      if (*(short *)(DAT_005912b4 + 0xc + iVar19) == -1) {
        *(undefined2 *)(DAT_005912b4 + 0xc + iVar19) = 0;
      }
      sVar14 = 0;
      do {
        iVar18 = (int)sVar14;
        *(undefined2 *)(iVar24 * 2 + DAT_005912b4 + 0xba + iVar18 * 2) =
             *(undefined2 *)(*DAT_00860a14 + 0x5e + iVar18 * 2);
        if (*(short *)(iVar24 * 2 + DAT_005912b4 + 0xba + iVar18 * 2) < 0) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b4 + 0xba + iVar18 * 2) = 0;
        }
        if (100 < *(short *)(iVar24 * 2 + DAT_005912b4 + 0xba + iVar18 * 2)) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912b4 + 0xba + iVar18 * 2) = 100;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 4);
      if (*(uint *)(*DAT_00860a14 + 0x72) == 0) {
        local_13c = 0x200;
        local_13a = 0xffff0200;
      }
      else {
        local_13c = (ushort)((*(uint *)(*DAT_00860a14 + 0x72) >> 0x10 & 0xff) << 8);
        local_13a._0_2_ = (undefined2)((*(uint *)(*DAT_00860a14 + 0x72) >> 8 & 0xff) << 8);
        local_13a = CONCAT22(*(short *)(*DAT_00860a14 + 0x72) << 8,(undefined2)local_13a);
      }
      uVar16 = FUN_004b6960(&local_13c);
      *(undefined4 *)(DAT_005912b4 + 0xb0 + iVar19) = uVar16;
      if (*(short *)(DAT_005912b4 + 0xb4 + iVar19) < 1) {
        *(undefined2 *)(DAT_005912b4 + 0xb4 + iVar19) = 0xffff;
      }
      *(undefined2 *)(DAT_005912b4 + 0x70 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x30);
      *(undefined2 *)(DAT_005912b4 + 0x72 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x32);
      *(undefined2 *)(DAT_005912b4 + 0x74 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x34);
      *(undefined4 *)(DAT_005912b4 + 0x84 + iVar19) = *(undefined4 *)(*DAT_00860a14 + 0x36);
      *(undefined4 *)(DAT_005912b4 + 0x88 + iVar19) = *(undefined4 *)(*DAT_00860a14 + 0x3a);
      if ((0 < *(short *)(DAT_005912b4 + 0x70 + iVar19)) &&
         (*(short *)(DAT_005912b4 + 0x74 + iVar19) < 1)) {
        *(undefined2 *)(DAT_005912b4 + 0x74 + iVar19) = 0x10;
      }
      *(undefined2 *)(DAT_005912b4 + 0x76 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x6e);
      *(undefined2 *)(DAT_005912b4 + 0x78 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x70);
      sVar14 = *(short *)(DAT_005912b4 + 0x76 + iVar19);
      if (0 < sVar14) {
        if (sVar14 < 2) {
          *(undefined2 *)(DAT_005912b4 + 0x76 + iVar19) = 2;
        }
        *(undefined2 *)(DAT_005912b4 + 0x74 + iVar19) = 0;
        if (*(short *)(DAT_005912b4 + 0x72 + iVar19) < 1) {
          *(undefined2 *)(DAT_005912b4 + 0x72 + iVar19) = 1;
        }
        if (*(short *)(DAT_005912b4 + 0x78 + iVar19) < 1) {
          *(undefined2 *)(DAT_005912b4 + 0x78 + iVar19) = 1;
        }
      }
      *(undefined2 *)(DAT_005912b4 + 0x7a + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x3e);
      *(undefined2 *)(DAT_005912b4 + 0x7c + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x40);
      *(undefined2 *)(DAT_005912b4 + 0x7e + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x42);
      *(undefined2 *)(DAT_005912b4 + 0x80 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x44);
      if (*(short *)(DAT_005912b4 + 0x7e + iVar19) == -1) {
        *(undefined2 *)(DAT_005912b4 + 0x7e + iVar19) = 0;
      }
      sVar14 = *(short *)(DAT_005912b4 + 0x7c + iVar19);
      if ((sVar14 < 0x80) || (0x17f < sVar14)) {
        *(undefined2 *)(DAT_005912b4 + 0x7c + iVar19) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912b4 + 0x7c + iVar19);
        *psVar1 = *psVar1 + -0x80;
      }
      sVar14 = *(short *)(DAT_005912b4 + 6 + iVar19);
      if (((sVar14 == 0) || (sVar14 == 3)) || (sVar14 == 10)) {
        *(undefined2 *)(DAT_005912b4 + 0xb8 + iVar19) = 0;
      }
      else {
        *(undefined2 *)(DAT_005912b4 + 0xb8 + iVar19) =
             *(undefined2 *)(DAT_005912b4 + 0x74 + iVar19);
      }
      *(undefined2 *)(DAT_005912b4 + 0x1c + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x46);
      if ((*(short *)(DAT_005912b4 + 0x7a + iVar19) < 1) ||
         (*(short *)(DAT_005912b4 + 0x7c + iVar19) < 0)) {
        *(undefined2 *)(DAT_005912b4 + 0x7a + iVar19) = 0;
        *(undefined2 *)(DAT_005912b4 + 0x7c + iVar19) = 0xffff;
      }
      sVar14 = *(short *)(DAT_005912b4 + 6 + iVar19);
      if (((sVar14 == 0) || (sVar14 == 3)) || (sVar14 == 10)) {
        *(short *)(DAT_005912b4 + 0xc2 + iVar19) =
             (short)((*(uint *)(DAT_005912b4 + 0x84 + iVar19) >> 0x10 & 0xff) << 8);
        *(short *)(DAT_005912b4 + 0xc4 + iVar19) =
             (short)((*(uint *)(DAT_005912b4 + 0x84 + iVar19) >> 8 & 0xff) << 8);
        *(short *)(DAT_005912b4 + 0xc6 + iVar19) = *(short *)(DAT_005912b4 + 0x84 + iVar19) << 8;
        if (*(short *)(DAT_00596d10 + 0xc4) == 0x10) {
          uVar27 = *(uint *)(DAT_005912b4 + 0x84 + iVar19);
          *(uint *)(DAT_005912b4 + 0x84 + iVar19) =
               uVar27 >> 6 & 0x3e0 | uVar27 >> 9 & 0x7c00 | uVar27 >> 3 & 0x1f;
          uVar27 = *(uint *)(DAT_005912b4 + 0x88 + iVar19);
          *(uint *)(DAT_005912b4 + 0x88 + iVar19) =
               uVar27 >> 6 & 0x3e0 | uVar27 >> 9 & 0x7c00 | uVar27 >> 3 & 0x1f;
        }
        else {
          uVar16 = FUN_004b6960(DAT_005912b4 + iVar19 + 0xc2);
          *(undefined4 *)(DAT_005912b4 + 0x84 + iVar19) = uVar16;
          local_13c = (ushort)((*(uint *)(DAT_005912b4 + 0x88 + iVar19) >> 0x10 & 0xff) << 7);
          local_13a._0_2_ = (undefined2)((*(uint *)(DAT_005912b4 + 0x88 + iVar19) >> 8 & 0xff) << 7)
          ;
          local_13a = CONCAT22((*(ushort *)(DAT_005912b4 + 0x88 + iVar19) & 0xff) << 7,
                               (undefined2)local_13a);
          uVar16 = FUN_004b6960(&local_13c);
          *(undefined4 *)(DAT_005912b4 + 0x88 + iVar19) = uVar16;
        }
      }
      *(undefined2 *)(DAT_005912b4 + 0x66 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x4c);
      local_13c = (ushort)((*(uint *)(*DAT_00860a14 + 0x52) >> 0x10 & 0xff) << 8);
      local_13a._0_2_ = (undefined2)((*(uint *)(*DAT_00860a14 + 0x52) >> 8 & 0xff) << 8);
      local_13a = CONCAT22(*(short *)(*DAT_00860a14 + 0x52) << 8,(undefined2)local_13a);
      uVar16 = FUN_004b6960(&local_13c);
      *(undefined4 *)(DAT_005912b4 + 0xac + iVar19) = uVar16;
      *(undefined2 *)(DAT_005912b4 + 0x68 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x4e);
      local_14 = (int)*(short *)(*DAT_00860a14 + 0x50);
      local_1c = (float)local_14 * (float)_DAT_00575e60;
      *(float *)(DAT_005912b4 + 0x54 + iVar19) = local_1c;
      if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
        uVar27 = (uint)*(short *)(DAT_005912b4 + 0x68 + iVar19);
        *(short *)(DAT_005912b4 + 0x68 + iVar19) =
             (short)((int)((uVar27 + 1) - (uint)(uVar27 < 0x80000000)) >> 1);
      }
      FUN_004ce480(DAT_00860a14,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_0046eeb0(local_148,local_128);
      *(undefined2 *)(DAT_005912b4 + 0x28 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x20);
      *(undefined2 *)(DAT_005912b4 + 0x1a + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x22);
      *(undefined2 *)(DAT_005912b4 + 0x60 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x24);
      *(undefined2 *)(DAT_005912b4 + 0x62 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x28);
      *(undefined2 *)(DAT_005912b4 + 100 + iVar19) = *(undefined2 *)(*DAT_00860a14 + 0x2a);
      local_14 = (int)*(short *)(*DAT_00860a14 + 0x26);
      local_134 = (undefined *)((float)local_14 * (float)_DAT_00575e60);
      local_13c = (ushort)((*(uint *)(*DAT_00860a14 + 0x2c) >> 0x10 & 0xff) << 8);
      local_13a._0_2_ = (undefined2)((*(uint *)(*DAT_00860a14 + 0x2c) >> 8 & 0xff) << 8);
      local_13a = CONCAT22(*(short *)(*DAT_00860a14 + 0x2c) << 8,(undefined2)local_13a);
      sVar14 = 0;
      local_1c = (float)local_134;
      do {
        sVar22 = FUN_004683b0(0x51);
        local_1c = (float)(sVar22 + 0x3c) * (float)_DAT_00575e60;
        fVar4 = (float)local_13c * local_1c;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        local_9a4 = (short)(int)ROUND(fVar4) + uVar6;
        fVar4 = (float)(local_13a & 0xffff) * local_1c;
        fVar8 = fVar4 - (float)(int)ROUND(fVar4);
        if ((int)fVar4 < 0) {
          uVar6 = (ushort)(0 < (int)fVar8);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)fVar8);
        }
        local_9a2 = (short)(int)ROUND(fVar4) + uVar6;
        local_28 = (undefined *)((float)(local_13a >> 0x10) * local_1c);
        local_14 = (int)ROUND((float)local_28);
        local_24 = (float)local_28 - (float)local_14;
        if ((int)local_28 < 0) {
          uVar6 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar6 = -(ushort)(0x80000000 < (uint)local_24);
        }
        local_9a0 = (short)local_14 + uVar6;
        iVar18 = (int)sVar14;
        uVar16 = FUN_004b6960(&local_9a4);
        *(undefined4 *)((int)local_20 * 4 + DAT_005912b4 + 0x8c + iVar18 * 4) = uVar16;
        sVar14 = sVar14 + 1;
        *(float *)((int)local_20 * 4 + DAT_005912b4 + 0x34 + iVar18 * 4) =
             (float)local_134 * local_1c;
      } while (sVar14 < 8);
      if (7 < *(ushort *)(DAT_005912b4 + 0x28 + iVar19)) {
        *(undefined2 *)(DAT_005912b4 + 0x28 + iVar19) = 0;
      }
      if (*(short *)(DAT_005912b4 + 6 + iVar19) == 2) {
        *(undefined2 *)(DAT_005912b4 + 6 + iVar19) = 1;
        *(undefined2 *)(DAT_005912b4 + 0x26 + iVar19) = 0x30fe;
      }
      FUN_004d8ba0(DAT_00860a14);
      FUN_004cd100(DAT_00860a14,0x86);
      FUN_004ce370(DAT_00860a14);
      FUN_004ab8d0(0);
    }
    if ((short)local_174 <= (short)local_170) break;
    iVar19 = iVar19 + 200;
    iVar24 = iVar24 + 100;
    local_148 = (int *)((int)local_148 + 0x100);
    local_20 = (undefined *)((int)local_20 + 0x32);
    local_154 = local_154 + 1;
  } while ((short)local_154 < 0x100);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  cVar12 = FUN_004703c0();
  if (cVar12 != '\0') {
    sVar14 = 0;
    iVar19 = 0;
    do {
      sVar22 = *(short *)(DAT_005912b4 + 6 + iVar19);
      if (((((sVar22 != -9999) && (sVar17 = *(short *)(DAT_005912b4 + 8 + iVar19), -1 < sVar17)) &&
           (sVar17 < 0x100)) && (sVar22 != 99)) &&
         ((sVar17 != *(short *)(DAT_005912b4 + 8 + sVar17 * 200) ||
          (*(short *)(DAT_005912b4 + 6 + sVar17 * 200) == 99)))) {
        FUN_00470120("warning: weapon ");
        FUN_004701f0(sVar14 + 0x80);
        FUN_00470120(" probably shouldn\'t draw ammo from weapon ");
        FUN_004701f0(sVar17 + 0x80);
        FUN_00470120(&DAT_0056dfbd);
      }
      sVar14 = sVar14 + 1;
      iVar19 = iVar19 + 200;
    } while (sVar14 < 0x100);
    local_140 = 0;
    local_144 = 0;
    local_12c = 0;
    do {
      if (*(short *)(DAT_005912c8 + local_144) < 0x7fff) {
        iVar19 = (int)(short)local_140;
        sVar14 = 0;
        do {
          if (*(short *)(local_12c * 2 + DAT_005912c8 + 4 + sVar14 * 2) == 3) {
            sVar22 = *(short *)(local_12c * 2 + DAT_005912c8 + 0xc + sVar14 * 2);
            iVar24 = sVar22 * 200;
            sVar17 = *(short *)(DAT_005912b4 + 6 + iVar24);
            if (sVar17 == -9999) {
              FUN_00470120("warning: outfit item ");
              FUN_004701f0(iVar19 + 0x80);
              pcVar28 = " grants ammo to nonexisent weapon\n";
            }
            else {
              if ((sVar17 == 99) || (sVar22 == *(short *)(DAT_005912b4 + 8 + iVar24)))
              goto LAB_004c0f8d;
              FUN_00470120("warning: outfit item ");
              FUN_004701f0(iVar19 + 0x80);
              FUN_00470120(" grants ammo to weapon ");
              FUN_004701f0(sVar22 + 0x80);
              sVar22 = *(short *)(DAT_005912b4 + 8 + iVar24);
              if ((sVar22 < 0) || (0xff < sVar22)) {
                pcVar28 = ", which doesn\'t use ammo\n";
              }
              else {
                pcVar28 = ", which doesn\'t use its own ammo\n";
              }
            }
            FUN_00470120(pcVar28);
          }
LAB_004c0f8d:
          sVar14 = sVar14 + 1;
        } while (sVar14 < 4);
      }
      local_144 = local_144 + 0x37c;
      local_12c = local_12c + 0x1be;
      local_140 = local_140 + 1;
    } while ((short)local_140 < 0x200);
  }
  sVar14 = 0;
  iVar19 = 0;
  do {
    iVar24 = DAT_005912b4;
    *(undefined4 *)(DAT_005912b4 + 0x5c + iVar19) = 0;
    sVar22 = *(short *)(iVar24 + 6 + iVar19);
    sVar17 = sVar14;
    if ((((sVar22 == -1) || (sVar22 == 1)) || (sVar22 == 4)) || ((ushort)(sVar22 - 6U) < 4)) {
      do {
        iVar24 = sVar17 * 200;
        local_14 = (int)*(short *)(DAT_005912b4 + iVar24);
        local_1c = (float)local_14 * *(float *)(DAT_005912b4 + 0x2c + iVar24) +
                   *(float *)(iVar19 + 0x5c + DAT_005912b4);
        *(float *)(iVar19 + 0x5c + DAT_005912b4) = local_1c;
        if (*(short *)(DAT_005912b4 + 0x7a + iVar24) < 1) {
          sVar22 = -1;
        }
        else {
          sVar22 = *(short *)(DAT_005912b4 + 0x7c + iVar24);
          if (sVar17 == sVar22) {
            sVar22 = *(short *)(DAT_005912b4 + 0x80 + iVar24);
            if (0 < sVar22) {
              local_14 = (int)*(short *)(DAT_005912b4 + iVar24);
              local_1c = (float)local_14 *
                         (float)(int)sVar22 * *(float *)(DAT_005912b4 + 0x2c + iVar24) +
                         *(float *)(iVar19 + 0x5c + DAT_005912b4);
              *(float *)(iVar19 + 0x5c + DAT_005912b4) = local_1c;
            }
            sVar22 = -1;
          }
        }
        sVar17 = sVar22;
      } while (sVar22 != -1);
    }
    else if (((sVar22 == 0) || (sVar22 == 3)) || (sVar22 == 10)) {
      local_14 = (int)*(short *)(DAT_005912b4 + 0x70 + iVar19);
      *(float *)(DAT_005912b4 + 0x5c + iVar19) = (float)local_14;
    }
    sVar14 = sVar14 + 1;
    iVar19 = iVar19 + 200;
  } while (sVar14 < 0x100);
  sVar14 = FUN_004ce470(0x73689570);
  if (sVar14 == 0) {
    FUN_00470390(&DAT_0056e139);
  }
  local_170 = 0;
  local_18 = 0;
  local_140 = 0;
  local_134 = &DAT_005fc1cc;
  local_130 = &DAT_005a9bcc;
  local_148 = (int *)&DAT_006bd2cc;
  local_174 = &DAT_006ed2cc;
  do {
    local_158 = (undefined1 *)(int)(short)local_170;
    local_20 = (undefined *)((int)local_158 + 0x80);
    DAT_00860988 = (int *)FUN_004ce250(0x73689570,(int)(short)local_20);
    if (DAT_00860988 == (int *)0x0) {
      *(undefined1 *)(DAT_005912a4 + local_18 + 0xec) = DAT_0056df7d;
      *(undefined1 *)(DAT_005912a4 + local_18 + 0x2ea) = DAT_0056df7d;
      *(undefined1 *)(DAT_005912a4 + local_18 + 0x1eb) = DAT_0056df7d;
      *(undefined1 *)(DAT_005912a4 + local_18 + 0x3e9) = DAT_0056df7d;
      *(undefined1 *)(DAT_005912a4 + local_18 + 0x4e8) = DAT_0056df7d;
      iVar19 = DAT_005912a4;
      *(undefined2 *)(DAT_005912a4 + 10 + local_18) = 0xd8f1;
      *(undefined4 *)(iVar19 + 0x5c + local_18) = 1;
    }
    else {
      FUN_004d8b80(DAT_00860988);
      *(undefined2 *)(DAT_005912a4 + local_18) = *(undefined2 *)*DAT_00860988;
      *(int *)(DAT_005912a4 + 0x5c + local_18) = (int)*(short *)(*DAT_00860988 + 2);
      *(float *)(DAT_005912a4 + 0x3c + local_18) =
           (float)(int)*(short *)(*DAT_00860988 + 4) / (float)_DAT_00575e68;
      *(float *)(DAT_005912a4 + 0x40 + local_18) =
           (float)(int)*(short *)(*DAT_00860988 + 6) / (float)_DAT_00575e48;
      local_1c = (float)(int)*(short *)(*DAT_00860988 + 8) * (float)_DAT_00575e58;
      *(float *)(DAT_005912a4 + 0x38 + local_18) = local_1c;
      *(undefined2 *)(DAT_005912a4 + 2 + local_18) = *(undefined2 *)(*DAT_00860988 + 10);
      *(undefined2 *)(DAT_005912a4 + 4 + local_18) = *(undefined2 *)(*DAT_00860988 + 0xc);
      *(int *)(DAT_005912a4 + 0x60 + local_18) = (int)*(short *)(*DAT_00860988 + 0xe);
      *(undefined2 *)(DAT_005912a4 + 6 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x2a);
      *(undefined2 *)(DAT_005912a4 + 8 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x2c);
      *(undefined2 *)(DAT_005912a4 + 10 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x2e);
      piVar10 = DAT_00860988;
      iVar19 = DAT_005912a4;
      *(undefined4 *)(DAT_005912a4 + 0x58 + local_18) = *(undefined4 *)(*DAT_00860988 + 0x30);
      *(undefined2 *)(iVar19 + 0x10 + local_18) = *(undefined2 *)(*piVar10 + 0x34);
      *(undefined2 *)(DAT_005912a4 + 0x9ee + local_18) = *(undefined2 *)(*DAT_00860988 + 0x3e);
      *(undefined2 *)(DAT_005912a4 + 0x9f0 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x40);
      *(undefined2 *)(DAT_005912a4 + 0x12 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x42);
      *(undefined2 *)(DAT_005912a4 + 0x9f2 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x44);
      *(undefined2 *)(DAT_005912a4 + 0xc + local_18) = *(undefined2 *)(*DAT_00860988 + 0x46);
      *(undefined2 *)(DAT_005912a4 + 0x9e8 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x4a);
      *(undefined2 *)(DAT_005912a4 + 0x9ea + local_18) = *(undefined2 *)(*DAT_00860988 + 0x62);
      *(undefined2 *)(DAT_005912a4 + 0x9ec + local_18) = *(undefined2 *)(*DAT_00860988 + 0x726);
      *(undefined2 *)(DAT_005912a4 + 0xa0e + local_18) = *(undefined2 *)(*DAT_00860988 + 0x3c);
      *(undefined2 *)(DAT_005912a4 + 0xa20 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x4c);
      *(undefined2 *)(DAT_005912a4 + 0xa28 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x388);
      *(undefined2 *)(DAT_005912a4 + 0xa26 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x38a);
      iVar19 = DAT_005912a4;
      sVar14 = *(short *)(*DAT_00860988 + 0x48);
      if ((sVar14 < 0x80) || (0x17f < sVar14)) {
        if ((sVar14 < 0x468) || (0x567 < sVar14)) {
          if ((sVar14 < 0x850) || (0x94f < sVar14)) {
            *(undefined2 *)(DAT_005912a4 + 0x9f4 + local_18) = 0xffff;
            *(undefined2 *)(DAT_005912a4 + 0x9f6 + local_18) = 0xffff;
          }
          else {
            *(short *)(DAT_005912a4 + 0x9f4 + local_18) = sVar14 + -0x850;
            *(undefined2 *)(iVar19 + 0x9f6 + local_18) = 0xffff;
          }
        }
        else {
          *(undefined2 *)(DAT_005912a4 + 0x9f4 + local_18) = 0xffff;
          *(short *)(DAT_005912a4 + 0x9f6 + local_18) = *(short *)(*DAT_00860988 + 0x48) + -0x468;
        }
      }
      else {
        *(short *)(DAT_005912a4 + 0x9f4 + local_18) = sVar14 + -0x80;
        *(undefined2 *)(DAT_005912a4 + 0x9f6 + local_18) =
             *(undefined2 *)(DAT_005912a4 + 0x9f4 + local_18);
      }
      if (100 < *(ushort *)(DAT_005912a4 + 0xa28 + local_18)) {
        *(undefined2 *)(DAT_005912a4 + 0xa28 + local_18) = 100;
      }
      if (100 < *(ushort *)(DAT_005912a4 + 0xa26 + local_18)) {
        *(undefined2 *)(DAT_005912a4 + 0xa26 + local_18) = 100;
      }
      if (*(short *)(DAT_005912a4 + 0xc + local_18) < 1) {
        *(undefined2 *)(DAT_005912a4 + 0xc + local_18) = 1;
      }
      *(undefined2 *)(DAT_005912a4 + 0xa22 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x728);
      *(undefined4 *)(DAT_005912a4 + 100 + local_18) = *(undefined4 *)(*DAT_00860988 + 0x72a);
      iVar19 = DAT_005912a4;
      *(undefined4 *)(DAT_005912a4 + 0x68 + local_18) = *(undefined4 *)(*DAT_00860988 + 0x72e);
      if (*(short *)(iVar19 + 0xa22 + local_18) < 0x80) {
        *(undefined2 *)(DAT_005912a4 + 0xa22 + local_18) = 0xffff;
      }
      else {
        psVar1 = (short *)(iVar19 + 0xa22 + local_18);
        *psVar1 = *psVar1 + -0x80;
      }
      if (*(int *)(DAT_005912a4 + 100 + local_18) < 0) {
        *(undefined4 *)(DAT_005912a4 + 100 + local_18) = 0;
      }
      if (*(int *)(DAT_005912a4 + 0x68 + local_18) < 1) {
        local_28 = (undefined *)
                   ((float)*(int *)(DAT_005912a4 + 0x58 + local_18) * (float)_DAT_00575e58);
        local_24 = (float)local_28 - (float)(int)ROUND((float)local_28);
        if ((int)local_28 < 0) {
          uVar27 = (uint)(0 < (int)local_24);
        }
        else {
          uVar27 = -(uint)(0x80000000 < (uint)local_24);
        }
        *(uint *)(DAT_005912a4 + 0x68 + local_18) = (int)ROUND((float)local_28) + uVar27;
      }
      *(undefined2 *)(DAT_005912a4 + 0xe + local_18) = *(undefined2 *)(*DAT_00860988 + 0x732);
      sVar14 = *(short *)(DAT_005912a4 + 0xe + local_18);
      if ((sVar14 < 0) || (3 < sVar14)) {
        if (*(short *)(DAT_005912a4 + 0x12 + local_18) < 3) {
          *(undefined2 *)(DAT_005912a4 + 0xe + local_18) = 3;
        }
        else {
          sVar14 = *(short *)(DAT_005912a4 + 0x9ee + local_18);
          if (sVar14 < 0x32) {
            *(undefined2 *)(DAT_005912a4 + 0xe + local_18) = 0;
          }
          else if (sVar14 < 200) {
            *(undefined2 *)(DAT_005912a4 + 0xe + local_18) = 1;
          }
          else {
            *(undefined2 *)(DAT_005912a4 + 0xe + local_18) = 2;
          }
        }
      }
      sVar14 = *(short *)(DAT_005912a4 + 0xe + local_18);
      if (sVar14 == 0) {
        *(undefined2 *)(DAT_005912a4 + 0xa10 + local_18) = 0x50;
      }
      else if (sVar14 == 1) {
        *(undefined2 *)(DAT_005912a4 + 0xa10 + local_18) = 0x5a;
      }
      else {
        *(undefined2 *)(DAT_005912a4 + 0xa10 + local_18) = 100;
      }
      *(undefined2 *)(DAT_005912a4 + 0xa1c + local_18) = *(undefined2 *)(*DAT_00860988 + 0x38);
      *(undefined2 *)(DAT_005912a4 + 0xa1e + local_18) = *(undefined2 *)(*DAT_00860988 + 0x3a);
      *(float *)(DAT_005912a4 + 0x50 + local_18) = (float)(int)*(short *)(*DAT_00860988 + 0x10);
      *(float *)(DAT_005912a4 + 0x54 + local_18) = (float)(int)*(short *)(*DAT_00860988 + 0x36);
      if (*(float *)(DAT_005912a4 + 0x50 + local_18) <= _DAT_00575e70) {
        *(undefined4 *)(DAT_005912a4 + 0x50 + local_18) = 0;
      }
      else {
        local_1c = *(float *)(DAT_005912a4 + 0x50 + local_18) * (float)_DAT_00575e78;
        *(float *)(DAT_005912a4 + 0x50 + local_18) = local_1c;
      }
      if (*(float *)(DAT_005912a4 + 0x54 + local_18) <= _DAT_00575e70) {
        *(undefined4 *)(DAT_005912a4 + 0x54 + local_18) = 0;
      }
      else {
        local_1c = *(float *)(DAT_005912a4 + 0x54 + local_18) * (float)_DAT_00575e78;
        *(float *)(DAT_005912a4 + 0x54 + local_18) = local_1c;
      }
      *(float *)(DAT_005912a4 + 0x48 + local_18) = (float)(int)*(short *)(*DAT_00860988 + 0x36a);
      *(undefined2 *)(DAT_005912a4 + 0x9fa + local_18) = *(undefined2 *)(*DAT_00860988 + 0x36c);
      if (*(float *)(DAT_005912a4 + 0x48 + local_18) <= _DAT_00575e70) {
        *(undefined4 *)(DAT_005912a4 + 0x48 + local_18) = 0x3f800000;
      }
      else {
        local_1c = *(float *)(DAT_005912a4 + 0x48 + local_18) * (float)_DAT_00575e60;
        *(float *)(DAT_005912a4 + 0x48 + local_18) = local_1c;
      }
      if (*(short *)(DAT_005912a4 + 0x9fa + local_18) < 1) {
        *(undefined2 *)(DAT_005912a4 + 0x9fa + local_18) = 0;
      }
      *(undefined2 *)(DAT_005912a4 + 0xa04 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x36e);
      if (*(short *)(DAT_005912a4 + 0xa04 + local_18) < 0x80) {
        *(undefined2 *)(DAT_005912a4 + 0xa04 + local_18) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912a4 + 0xa04 + local_18);
        *psVar1 = *psVar1 + -0x80;
      }
      if (*(short *)(DAT_005912a4 + 0xc + local_18) < 1) {
        *(undefined2 *)(DAT_005912a4 + 0xc + local_18) = 1;
      }
      if (*(short *)(DAT_005912a4 + local_18) < 0) {
        *(short *)(DAT_005912a4 + local_18) = -(short)*(undefined4 *)(DAT_005912a4 + local_18);
        *(undefined1 *)(DAT_005912a4 + 0xa40 + local_18) = 0;
      }
      else {
        *(undefined1 *)(DAT_005912a4 + 0xa40 + local_18) = 1;
      }
      if (*(int *)(DAT_005912a4 + 0x5c + local_18) < 0) {
        *(int *)(DAT_005912a4 + 0x5c + local_18) = *(int *)(DAT_005912a4 + 0x5c + local_18) * -5;
      }
      if (*(short *)(DAT_005912a4 + 0x9f2 + local_18) < 0) {
        *(undefined2 *)(DAT_005912a4 + 0x9f2 + local_18) = 0;
      }
      local_14 = 0;
      iVar19 = *DAT_00860988;
      do {
        iVar24 = (int)(short)local_14;
        iVar18 = (short)local_14 + 4;
        local_168[iVar18] = -1;
        local_168[iVar24] = (short)*(undefined4 *)(local_168 + iVar18);
        sVar14 = *(short *)(iVar19 + 0x12 + iVar24 * 2);
        if ((sVar14 < 0x80) || (0x17f < sVar14)) {
          local_168[iVar24] = -1;
        }
        else {
          iVar15 = *DAT_00860988;
          local_168[iVar24] = sVar14;
          *(undefined2 *)((int)&local_99c + iVar24 * 2) =
               *(undefined2 *)(iVar15 + 0x1a + iVar24 * 2);
          *(undefined2 *)((int)&local_98c + iVar24 * 2) =
               *(undefined2 *)(iVar15 + 0x22 + iVar24 * 2);
        }
        sVar14 = *(short *)(iVar19 + 0x6ce + iVar24 * 2);
        if ((sVar14 < 0x80) || (0x17f < sVar14)) {
          local_168[iVar18] = -1;
        }
        else {
          iVar15 = *DAT_00860988;
          local_168[iVar18] = sVar14;
          *(undefined2 *)((int)&local_99c + iVar18 * 2) =
               *(undefined2 *)(iVar15 + 0x6d6 + iVar24 * 2);
          *(undefined2 *)((int)&local_98c + iVar18 * 2) =
               *(undefined2 *)(iVar15 + 0x6de + iVar24 * 2);
        }
        local_14 = local_14 + 1;
        iVar24 = local_14;
        bVar7 = (short)local_14 < 4;
        local_14 = iVar24;
      } while (bVar7);
      *(undefined2 *)(DAT_005912a4 + 0x14 + local_18) = *(undefined2 *)(iVar19 + 0x4e);
      *(undefined2 *)(DAT_005912a4 + 0x16 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x50);
      *(undefined2 *)(DAT_005912a4 + 0x18 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x52);
      *(undefined2 *)(DAT_005912a4 + 0x1a + local_18) = *(undefined2 *)(*DAT_00860988 + 0x54);
      *(undefined2 *)(DAT_005912a4 + 0x1c + local_18) = *(undefined2 *)(*DAT_00860988 + 0x370);
      *(undefined2 *)(DAT_005912a4 + 0x1e + local_18) = *(undefined2 *)(*DAT_00860988 + 0x372);
      *(undefined2 *)(DAT_005912a4 + 0x20 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x374);
      *(undefined2 *)(DAT_005912a4 + 0x22 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x376);
      *(undefined2 *)(DAT_005912a4 + 0x24 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x56);
      *(undefined2 *)(DAT_005912a4 + 0x26 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x58);
      *(undefined2 *)(DAT_005912a4 + 0x28 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x5a);
      *(undefined2 *)(DAT_005912a4 + 0x2a + local_18) = *(undefined2 *)(*DAT_00860988 + 0x5c);
      *(undefined2 *)(DAT_005912a4 + 0x2c + local_18) = *(undefined2 *)(*DAT_00860988 + 0x378);
      *(undefined2 *)(DAT_005912a4 + 0x2e + local_18) = *(undefined2 *)(*DAT_00860988 + 0x37a);
      *(undefined2 *)(DAT_005912a4 + 0x30 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x37c);
      *(undefined2 *)(DAT_005912a4 + 0x32 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x37e);
      sVar14 = 0;
      do {
        iVar19 = (int)sVar14;
        sVar22 = *(short *)(local_140 * 2 + DAT_005912a4 + 0x14 + iVar19 * 2);
        if ((sVar22 < 0x80) || (0x27f < sVar22)) {
          *(undefined2 *)(local_140 * 2 + DAT_005912a4 + 0x14 + iVar19 * 2) = 0xffff;
          *(undefined2 *)(local_140 * 2 + DAT_005912a4 + 0x24 + iVar19 * 2) = 0;
        }
        else {
          psVar1 = (short *)(local_140 * 2 + DAT_005912a4 + 0x14 + iVar19 * 2);
          *psVar1 = *psVar1 + -0x80;
          if (*(short *)(local_140 * 2 + DAT_005912a4 + 0x24 + iVar19 * 2) < 0) {
            *(undefined2 *)(local_140 * 2 + DAT_005912a4 + 0x24 + iVar19 * 2) = 0;
          }
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 8);
      *(undefined2 *)(DAT_005912a4 + 0x34 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x5e);
      *(undefined2 *)(DAT_005912a4 + 0x9f8 + local_18) = *(undefined2 *)(*DAT_00860988 + 0x60);
      if (*(short *)(DAT_005912a4 + 0x9f8 + local_18) < 1) {
        *(undefined2 *)(DAT_005912a4 + 0x9f8 + local_18) = 1;
      }
      if (0x32 < *(short *)(DAT_005912a4 + 0x9f8 + local_18)) {
        *(undefined2 *)(DAT_005912a4 + 0x9f8 + local_18) = 0x32;
      }
      *(undefined4 *)(DAT_005912a4 + 0xa30 + local_18) = *(undefined4 *)(*DAT_00860988 + 100);
      piVar10 = DAT_00860988;
      iVar19 = DAT_005912a4;
      *(undefined4 *)(DAT_005912a4 + 0xa34 + local_18) = *(undefined4 *)(*DAT_00860988 + 0x68);
      *(undefined4 *)(iVar19 + 0xa38 + local_18) = *(undefined4 *)(*piVar10 + 0x380);
      iVar19 = DAT_005912a4;
      *(undefined4 *)(DAT_005912a4 + 0xa3c + local_18) = *(undefined4 *)(*DAT_00860988 + 900);
      local_28 = (undefined *)((float)*(int *)(iVar19 + 0x58 + local_18) * (float)_DAT_00575e80);
      local_14 = (int)ROUND((float)local_28);
      local_24 = (float)local_28 - (float)local_14;
      if ((int)local_28 < 0) {
        local_144 = local_14 + (uint)(0 < (int)local_24);
      }
      else {
        local_144 = local_14 - (uint)(0x80000000 < (uint)local_24);
      }
      local_16c = 0;
      local_154 = 0;
      local_150 = 0;
      do {
        iVar19 = (int)(short)local_150;
        sVar14 = (short)*(undefined4 *)(local_168 + iVar19);
        if ((0x7f < sVar14) && (sVar14 < 0x180)) {
          local_14c = *(int *)((int)&local_99c + iVar19 * 2);
          uVar27 = local_14c;
          uVar25 = (int)local_168[iVar19] - 0x80;
          sVar22 = (short)local_14c;
          local_12c = uVar25;
          *(short *)(local_140 * 2 + DAT_005912a4 + 0x5e8 + uVar25 * 2) = (short)local_14c;
          local_1c = *(float *)((int)&local_98c + iVar19 * 2);
          fVar4 = local_1c;
          *(short *)(local_140 * 2 + DAT_005912a4 + 0x7e8 + uVar25 * 2) = local_1c._0_2_;
          local_1c = fVar4;
          if (0 < (short)local_14c) {
            sVar17 = 0;
            iVar19 = 0;
            do {
              if (((*(short *)(DAT_005912c8 + 4 + iVar19) == 1) &&
                  ((int)*(short *)(DAT_005912c8 + 0xc + iVar19) == sVar14 + -0x80)) &&
                 (*(short *)(DAT_005912c8 + iVar19) < 0x7fff)) {
                iVar24 = sVar17 * 0x37c;
                iVar19 = (int)(short)local_14c;
                local_14c = uVar27;
                sVar14 = FUN_0046e950(DAT_005912c8 + iVar24,DAT_005912a4 + local_18);
                psVar1 = (short *)(local_18 + 4 + DAT_005912a4);
                *psVar1 = *psVar1 + sVar14 * sVar22;
                if (*(char *)(DAT_005912c8 + 0x378 + iVar24) == '\0') {
                  iVar18 = FUN_0046e910(DAT_005912c8 + iVar24,DAT_005912a4 + local_18);
                  local_28 = (undefined *)
                             ((float)local_144 + (float)(iVar18 * iVar19) * (float)_DAT_00575e88);
                  local_14 = (int)ROUND((float)local_28);
                  local_24 = (float)local_28 - (float)local_14;
                  if ((int)local_28 < 0) {
                    local_144 = local_14 + (uint)(0 < (int)local_24);
                  }
                  else {
                    local_144 = local_14 - (uint)(0x80000000 < (uint)local_24);
                  }
                }
                uVar6 = *(ushort *)(DAT_005912c8 + 0x16 + iVar24);
                if ((uVar6 & 1) != 0) {
                  local_16c = local_16c + local_14c;
                }
                uVar27 = local_14c;
                if ((uVar6 & 2) != 0) {
                  local_154 = local_154 + local_14c;
                }
                break;
              }
              sVar17 = sVar17 + 1;
              iVar19 = iVar19 + 0x37c;
            } while (sVar17 < 0x200);
          }
          local_14c = uVar27;
          if (0 < local_1c._0_2_) {
            if (*(short *)(DAT_005912b4 + 6 + local_12c * 200) != 99) {
              uVar6 = *(ushort *)(DAT_005912b4 + 8 + local_12c * 200);
              uVar25 = (uint)uVar6;
              if (((short)uVar6 < 0) || (0xff < (short)uVar6)) {
                uVar25 = 0xffffffff;
              }
            }
            if ((short)uVar25 != -1) {
              iVar19 = 0;
              sVar14 = 0;
              do {
                if (((*(short *)(DAT_005912c8 + 4 + iVar19) == 3) &&
                    ((short)uVar25 == *(short *)(DAT_005912c8 + 0xc + iVar19))) &&
                   (*(short *)(DAT_005912c8 + iVar19) < 0x7fff)) {
                  iVar19 = sVar14 * 0x37c;
                  sVar14 = FUN_0046e950(DAT_005912c8 + iVar19,DAT_005912a4 + local_18);
                  psVar1 = (short *)(local_18 + 4 + DAT_005912a4);
                  *psVar1 = *psVar1 + sVar14 * local_1c._0_2_;
                  if (*(char *)(DAT_005912c8 + 0x378 + iVar19) == '\0') {
                    iVar19 = FUN_0046e910(iVar19 + DAT_005912c8,DAT_005912a4 + local_18);
                    local_28 = (undefined *)
                               ((float)local_144 +
                               (float)(iVar19 * (short)local_14c) * (float)_DAT_00575e88);
                    local_14 = (int)ROUND((float)local_28);
                    local_24 = (float)local_28 - (float)local_14;
                    if ((int)local_28 < 0) {
                      local_144 = local_14 + (uint)(0 < (int)local_24);
                    }
                    else {
                      local_144 = local_14 - (uint)(0x80000000 < (uint)local_24);
                    }
                  }
                  break;
                }
                sVar14 = sVar14 + 1;
                iVar19 = iVar19 + 0x37c;
              } while (sVar14 < 0x200);
            }
          }
        }
        local_150 = local_150 + 1;
        uVar27 = local_150;
        bVar7 = (short)local_150 < 8;
        local_150 = uVar27;
      } while (bVar7);
      local_12c = (uint)*(ushort *)(DAT_005912a4 + 6 + local_18);
      sVar14 = *(short *)(DAT_005912a4 + 8 + local_18);
      local_150 = 0;
      do {
        iVar19 = (int)(short)local_150;
        sVar22 = *(short *)(local_140 * 2 + DAT_005912a4 + 0x14 + iVar19 * 2);
        if (((sVar22 != -1) && (0 < *(short *)(local_140 * 2 + DAT_005912a4 + 0x24 + iVar19 * 2)))
           && (iVar24 = sVar22 * 0x37c, *(short *)(DAT_005912c8 + iVar24) < 0x7fff)) {
          sVar22 = FUN_0046e950(iVar24 + DAT_005912c8,DAT_005912a4 + local_18);
          psVar1 = (short *)(local_18 + 4 + DAT_005912a4);
          *psVar1 = *psVar1 + sVar22 * *(short *)(local_140 * 2 + DAT_005912a4 + 0x24 + iVar19 * 2);
          iVar24 = *(short *)(local_140 * 2 + DAT_005912a4 + 0x14 + iVar19 * 2) * 0x37c;
          if (*(char *)(DAT_005912c8 + 0x378 + iVar24) == '\0') {
            iVar24 = FUN_0046e910(iVar24 + DAT_005912c8,DAT_005912a4 + local_18);
            local_28 = (undefined *)
                       ((float)local_144 +
                       (float)(iVar24 * *(short *)(local_140 * 2 + DAT_005912a4 + 0x24 + iVar19 * 2)
                              ) * (float)_DAT_00575e88);
            local_14 = (int)ROUND((float)local_28);
            local_24 = (float)local_28 - (float)local_14;
            if ((int)local_28 < 0) {
              local_144 = local_14 + (uint)(0 < (int)local_24);
            }
            else {
              local_144 = local_14 - (uint)(0x80000000 < (uint)local_24);
            }
          }
          cVar12 = FUN_004703c0();
          if (cVar12 != '\0') {
            iVar19 = (int)*(short *)(local_140 * 2 + DAT_005912a4 + 0x14 + iVar19 * 2);
            sVar22 = 0;
            do {
              iVar24 = (int)sVar22;
              sVar17 = *(short *)(DAT_005912c8 + iVar19 * 0x37c + 4 + iVar24 * 2);
              if (sVar17 == 0x2d) {
                local_12c = CONCAT22(local_12c._2_2_,
                                     (short)local_12c +
                                     *(short *)(DAT_005912c8 + iVar19 * 0x37c + 0xc + iVar24 * 2));
              }
              if (sVar17 == 0x2e) {
                sVar14 = sVar14 + *(short *)(DAT_005912c8 + iVar19 * 0x37c + 0xc + iVar24 * 2);
              }
              sVar22 = sVar22 + 1;
            } while (sVar22 < 4);
          }
        }
        local_150 = local_150 + 1;
      } while ((short)local_150 < 8);
      uVar6 = *(ushort *)(DAT_005912a4 + 0x9e8 + local_18);
      if ((uVar6 & 1) == 0) {
        if ((uVar6 & 2) == 0) {
          if ((uVar6 & 4) == 0) {
            *(undefined4 *)(DAT_005912a4 + 0x44 + local_18) = 0x3f800000;
          }
          else {
            *(undefined4 *)(DAT_005912a4 + 0x44 + local_18) = 0x3fcccccd;
          }
        }
        else {
          *(undefined4 *)(DAT_005912a4 + 0x44 + local_18) = 0x3fa66666;
        }
      }
      else {
        *(undefined4 *)(DAT_005912a4 + 0x44 + local_18) = 0x3f333333;
      }
      local_1c = *(float *)(DAT_005912a4 + 0x44 + local_18) * (float)_DAT_00575e90;
      *(float *)(DAT_005912a4 + 0x44 + local_18) = local_1c;
      fVar4 = *(float *)(DAT_005912a4 + 0x44 + local_18);
      if ((byte)(fVar4 < _DAT_00575e70 |
                (byte)((ushort)((ushort)(NAN(fVar4) || NAN(_DAT_00575e70)) << 10) >> 8)) == 1) {
        *(undefined4 *)(DAT_005912a4 + 0x44 + local_18) = 0x3f000000;
      }
      FUN_004d6010(DAT_005912a4 + local_18 + 0xec,*DAT_00860988 + 0x6c);
      FUN_004d6010(DAT_005912a4 + local_18 + 0x2ea,*DAT_00860988 + 0x16b);
      FUN_004d6010(DAT_005912a4 + local_18 + 0x1eb,*DAT_00860988 + 0x26a);
      FUN_004d6010(DAT_005912a4 + local_18 + 0x3e9,*DAT_00860988 + 0x3d0);
      FUN_004d6010(DAT_005912a4 + local_18 + 0x4e8,*DAT_00860988 + 0x4cf);
      FUN_004cd100(DAT_00860988,0x744);
      FUN_004ce480(DAT_00860988,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005912a4 + local_18 + 0x6c,local_128,0x3f);
      FUN_004d6010(local_134,*DAT_00860988 + 0x5ce);
      FUN_004d6010(local_130,*DAT_00860988 + 0x62e);
      FUN_004d6010(local_148,*DAT_00860988 + 0x60e);
      FUN_004d6010(local_174,*DAT_00860988 + 0x6ae);
      FUN_004d6010(DAT_005912a4 + local_18 + 0xac,*DAT_00860988 + 0x6e6);
      FUN_0046d380(local_134);
      FUN_0046d380(local_130);
      FUN_0046d380(local_148);
      FUN_0046d380(local_174);
      FUN_0046d380(DAT_005912a4 + local_18 + 0xac);
      cVar12 = FUN_004703c0();
      if (cVar12 != '\0') {
        if ((short)local_12c < 0) {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(local_20);
          FUN_00470120(") has a maximum gun count of ");
          FUN_004701f0((int)(short)local_12c);
          FUN_00470120(&DAT_0056dfbd);
        }
        if (sVar14 < 0) {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(local_20);
          FUN_00470120(") has a maximum turret count of ");
          FUN_004701f0((int)sVar14);
          FUN_00470120(&DAT_0056dfbd);
        }
        if ((short)local_12c < (short)local_16c) {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(local_20);
          FUN_00470120(") has ");
          FUN_004701f0((int)(short)local_16c);
          FUN_00470120(" gun-type weapon");
          if (1 < (short)local_16c) {
            FUN_00470120(&DAT_0056e179);
          }
          FUN_00470120(" but its maximum is ");
          FUN_004701f0((int)(short)local_12c);
          FUN_00470120(&DAT_0056dfbd);
        }
        if (sVar14 < (short)local_154) {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(local_20);
          FUN_00470120(") has ");
          FUN_004701f0((int)(short)local_154);
          FUN_00470120(" turreted weapon");
          if (1 < (short)local_154) {
            FUN_00470120(&DAT_0056e179);
          }
          FUN_00470120(" but its maximum is ");
          FUN_004701f0((int)sVar14);
          FUN_00470120(&DAT_0056dfbd);
        }
      }
      if ((*(int *)(DAT_005912a4 + 0x58 + local_18) < local_144) &&
         (*(short *)(DAT_005912a4 + 0xa28 + local_18) != 0)) {
        FUN_00470120("warning: ");
        FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
        FUN_00470120(&DAT_0056de7d);
        FUN_004701f0(local_20);
        FUN_00470120(") has a trade-in value of ");
        FUN_004701f0(local_144);
        FUN_00470120(" but costs only ");
        FUN_004701f0(*(undefined4 *)(DAT_005912a4 + 0x58 + local_18));
        FUN_00470120(&DAT_0056dfbd);
      }
      FUN_004d8ba0(DAT_00860988);
      FUN_004ce370(DAT_00860988);
      cVar12 = FUN_004703c0();
      if (cVar12 != '\0') {
        if (*(short *)(DAT_005912a4 + 0xa28 + local_18) != 0) {
          cVar12 = FUN_0047b7a0(0x64917363,(int)(short)((short)local_158 + 13000));
          if (cVar12 == '\0') {
            FUN_00470120("warning: ");
            FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
            FUN_00470120(&DAT_0056de7d);
            FUN_004701f0(local_20);
            FUN_00470120(") lacks purchase description\n");
          }
          local_12c = 0;
          local_14c = (int)local_158 + 0x80;
          do {
            if (0 < *(short *)(local_140 * 2 + DAT_005912a4 + 0x5e8 + (short)local_12c * 2)) {
              sVar22 = 0;
              sVar14 = 0;
              iVar19 = 0;
              do {
                sVar17 = 0;
                do {
                  iVar24 = DAT_005912c8 + iVar19 * 2;
                  if ((*(short *)(iVar24 + 4 + sVar17 * 2) == 1) &&
                     ((short)local_12c == *(short *)(iVar24 + 0xc + sVar17 * 2))) {
                    sVar22 = sVar22 + 1;
                    break;
                  }
                  sVar17 = sVar17 + 1;
                } while (sVar17 < 4);
                if (0 < sVar22) break;
                sVar14 = sVar14 + 1;
                iVar19 = iVar19 + 0x1be;
              } while (sVar14 < 0x200);
              if (sVar22 == 0) {
                FUN_00470120("warning: weapon ID ");
                FUN_004701f0((short)local_12c + 0x80);
                FUN_00470120(" on ship type ");
                FUN_004701f0(local_14c);
                FUN_00470120(&DAT_0056e2d5);
              }
            }
            local_12c = local_12c + 1;
          } while ((short)local_12c < 0x100);
        }
        if ((*(short *)(DAT_005912a4 + 0xa26 + local_18) != 0) &&
           (cVar12 = FUN_0047b7a0(0x64917363,(int)(short)((short)local_158 + 14000)), cVar12 == '\0'
           )) {
          FUN_00470120("warning: ");
          FUN_00470150(DAT_005912a4 + local_18 + 0x6c);
          FUN_00470120(&DAT_0056de7d);
          FUN_004701f0(local_20);
          FUN_00470120(") lacks hiring description\n");
        }
      }
      FUN_004ab8d0(0);
    }
    local_18 = local_18 + 0xabc;
    local_140 = local_140 + 0x55e;
    local_134 = local_134 + 0x100;
    local_130 = local_130 + 0x100;
    local_148 = (int *)((int)local_148 + 0x100);
    local_174 = local_174 + 0x100;
    local_170 = local_170 + 1;
  } while ((short)local_170 < 0x300);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_174 = (undefined *)0x0;
  local_1c = (float)FUN_004ce470(0x649f6465);
  iVar24 = 0;
  local_154 = 0;
  iVar19 = 0;
  do {
    iVar18 = (int)(short)local_154;
    DAT_00860e78 = (int *)FUN_004ce250(0x649f6465,(int)(short)((short)local_154 + 0x80));
    if (DAT_00860e78 == (int *)0x0) {
      *(undefined1 *)(DAT_005912cc + 0x48 + iVar24) = 0;
    }
    else {
      local_174 = (undefined *)((int)local_174 + 1);
      FUN_004d8b80(DAT_00860e78);
      *(undefined2 *)(DAT_005912cc + iVar24) = *(undefined2 *)*DAT_00860e78;
      *(undefined2 *)(DAT_005912cc + 2 + iVar24) = *(undefined2 *)(*DAT_00860e78 + 2);
      *(undefined2 *)(DAT_005912cc + 0x44 + iVar24) = *(undefined2 *)(*DAT_00860e78 + 4);
      *(undefined2 *)(DAT_005912cc + 0x46 + iVar24) = *(undefined2 *)(*DAT_00860e78 + 6);
      sVar14 = *(short *)(DAT_005912cc + 2 + iVar24);
      if ((sVar14 < 0x80) || (0x17f < sVar14)) {
        *(undefined2 *)(DAT_005912cc + 2 + iVar24) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912cc + 2 + iVar24);
        *psVar1 = *psVar1 + -0x80;
      }
      sVar14 = 0;
      local_12c = iVar18 + 0x80;
      do {
        iVar18 = (int)sVar14;
        *(undefined2 *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2) =
             *(undefined2 *)(*DAT_00860e78 + 8 + iVar18 * 2);
        *(undefined2 *)(iVar19 * 2 + DAT_005912cc + 0x24 + iVar18 * 2) =
             *(undefined2 *)(*DAT_00860e78 + 0x28 + iVar18 * 2);
        sVar22 = *(short *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2);
        if ((sVar22 < 0x80) || (0x37f < sVar22)) {
          *(undefined2 *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2) = 0xffff;
          *(undefined2 *)(iVar19 * 2 + DAT_005912cc + 0x24 + iVar18 * 2) = 0;
        }
        else {
          psVar1 = (short *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2);
          *psVar1 = *psVar1 + -0x80;
          if (*(short *)(DAT_005912a4 + 10 +
                        *(short *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2) * 0xabc) == -9999) {
            FUN_00470120(&DAT_0056e1e1);
            FUN_004701f0(local_12c);
            FUN_00470120(" refers to nonexistent ship type ");
            FUN_004701f0(*(short *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2) + 0x80);
            FUN_00470120(&DAT_0056dfbd);
            *(undefined2 *)(iVar19 * 2 + DAT_005912cc + 4 + iVar18 * 2) = 0xffff;
          }
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 0x10);
      FUN_004d8ba0(DAT_00860e78);
      FUN_004cd100(DAT_00860e78,0x58);
      FUN_004ce370(DAT_00860e78);
      *(undefined1 *)(DAT_005912cc + 0x48 + iVar24) = 1;
      FUN_004ab8d0(0);
    }
    if (local_1c._0_2_ <= (short)local_174) break;
    iVar24 = iVar24 + 0x4a;
    iVar19 = iVar19 + 0x25;
    local_154 = local_154 + 1;
  } while ((short)local_154 < 0x200);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_154 = 0;
  local_16c = FUN_004ce470(0x679a7674);
  sVar14 = 0;
  iVar19 = 0;
  iVar24 = 0;
  local_28 = &DAT_0062cccc;
  local_134 = &DAT_006ad2cc;
  local_130 = &DAT_0071d3cc;
  do {
    DAT_00860f3c = (int *)FUN_004ce250(0x679a7674,(int)(short)(sVar14 + 0x80));
    if (DAT_00860f3c == (int *)0x0) {
      *(undefined1 *)(DAT_005912d0 + 0x86 + iVar19) = 0;
    }
    else {
      local_154 = local_154 + 1;
      FUN_004d8b80(DAT_00860f3c);
      *(undefined1 *)(DAT_005912d0 + 0x86 + iVar19) = 1;
      *(undefined2 *)(DAT_005912d0 + 0x20 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 2);
      *(undefined2 *)(DAT_005912d0 + 0x22 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 4);
      *(undefined2 *)(DAT_005912d0 + 0x46 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 8);
      *(undefined2 *)(DAT_005912d0 + 0x54 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 6);
      *(undefined2 *)(DAT_005912d0 + 0x52 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 0x14);
      *(undefined2 *)(DAT_005912d0 + 0x3e + iVar19) = *(undefined2 *)*DAT_00860f3c;
      sVar22 = *(short *)(DAT_005912d0 + 0x3e + iVar19);
      if ((sVar22 < 0) || (7 < sVar22)) {
        if ((sVar22 < 1000) || (0x3ef < sVar22)) {
          if ((sVar22 < 2000) || (0x7d7 < sVar22)) {
            *(undefined2 *)(DAT_005912d0 + 0x3e + iVar19) = 0xffff;
            *(undefined2 *)(DAT_005912d0 + 0x40 + iVar19) = 0xffff;
          }
          else {
            psVar1 = (short *)(DAT_005912d0 + 0x3e + iVar19);
            *psVar1 = *psVar1 + -2000;
            *(undefined2 *)(DAT_005912d0 + 0x40 + iVar19) = 0;
          }
        }
        else {
          psVar1 = (short *)(DAT_005912d0 + 0x3e + iVar19);
          *psVar1 = *psVar1 + -1000;
          *(undefined2 *)(DAT_005912d0 + 0x40 + iVar19) = 1;
        }
      }
      else {
        *(undefined2 *)(DAT_005912d0 + 0x40 + iVar19) = 0xffff;
      }
      sVar22 = 0;
      do {
        iVar18 = (int)sVar22;
        *(undefined2 *)(iVar24 * 2 + DAT_005912d0 + 0x56 + iVar18 * 2) =
             *(undefined2 *)(*DAT_00860f3c + 0x5c + iVar18 * 2);
        if (100 < *(short *)(iVar24 * 2 + DAT_005912d0 + 0x56 + iVar18 * 2)) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912d0 + 0x56 + iVar18 * 2) = 100;
        }
        if (*(short *)(iVar24 * 2 + DAT_005912d0 + 0x56 + iVar18 * 2) < 0) {
          *(undefined2 *)(iVar24 * 2 + DAT_005912d0 + 0x56 + iVar18 * 2) = 0;
        }
        sVar22 = sVar22 + 1;
      } while (sVar22 < 4);
      if (*(short *)(*DAT_00860f3c + 0x30) < 1) {
        *(undefined4 *)(DAT_005912d0 + 100 + iVar19) = 0x3f800000;
      }
      else {
        *(float *)(DAT_005912d0 + 100 + iVar19) =
             (float)(int)*(short *)(*DAT_00860f3c + 0x30) * (float)_DAT_00575e60;
      }
      local_14 = (int)*(short *)(*DAT_00860f3c + 0x16);
      local_1c = (float)local_14 * (float)_DAT_00575e60;
      *(float *)(DAT_005912d0 + 0x60 + iVar19) = local_1c;
      fVar4 = *(float *)(DAT_005912d0 + 0x60 + iVar19);
      if ((byte)(fVar4 < (float)_DAT_00575e60 |
                (byte)((ushort)((ushort)(NAN(fVar4) || NAN((float)_DAT_00575e60)) << 10) >> 8)) == 1
         ) {
        *(undefined4 *)(DAT_005912d0 + 0x60 + iVar19) = 0x3c23d70a;
      }
      *(undefined2 *)(DAT_005912d0 + 0x48 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 10);
      *(undefined2 *)(DAT_005912d0 + 0x4a + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0xc);
      *(undefined2 *)(DAT_005912d0 + 0x4c + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0xe);
      *(undefined2 *)(DAT_005912d0 + 0x4e + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x10);
      *(undefined2 *)(DAT_005912d0 + 0x50 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x12);
      *(undefined2 *)(DAT_005912d0 + 0x26 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x18);
      *(undefined2 *)(DAT_005912d0 + 0x2e + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x20);
      *(undefined2 *)(DAT_005912d0 + 0x36 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x28);
      *(undefined2 *)(DAT_005912d0 + 0x28 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x1a);
      *(undefined2 *)(DAT_005912d0 + 0x30 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x22);
      *(undefined2 *)(DAT_005912d0 + 0x38 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x2a);
      *(undefined2 *)(DAT_005912d0 + 0x2a + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x1c);
      *(undefined2 *)(DAT_005912d0 + 0x32 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x24);
      *(undefined2 *)(DAT_005912d0 + 0x3a + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x2c);
      *(undefined2 *)(DAT_005912d0 + 0x2c + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x1e);
      *(undefined2 *)(DAT_005912d0 + 0x34 + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x26);
      *(undefined2 *)(DAT_005912d0 + 0x3c + iVar24 * 2) = *(undefined2 *)(*DAT_00860f3c + 0x2e);
      *(undefined2 *)(DAT_005912d0 + 0x24 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 0x32);
      *(undefined4 *)(DAT_005912d0 + 0x68 + iVar19) = *(undefined4 *)(*DAT_00860f3c + 0x54);
      *(undefined4 *)(DAT_005912d0 + 0x6c + iVar19) = *(undefined4 *)(*DAT_00860f3c + 0x58);
      *(short *)(DAT_005912d0 + 0x70 + iVar19) =
           (short)((*(uint *)(*DAT_00860f3c + 0xa4) >> 0x10 & 0xff) << 8);
      *(short *)(DAT_005912d0 + 0x72 + iVar19) =
           (short)((*(uint *)(*DAT_00860f3c + 0xa4) >> 8 & 0xff) << 8);
      *(short *)(DAT_005912d0 + 0x74 + iVar19) = *(short *)(*DAT_00860f3c + 0xa4) << 8;
      *(short *)(DAT_005912d0 + 0x76 + iVar19) =
           (short)((*(uint *)(*DAT_00860f3c + 0xa8) >> 0x10 & 0xff) << 8);
      *(short *)(DAT_005912d0 + 0x78 + iVar19) =
           (short)((*(uint *)(*DAT_00860f3c + 0xa8) >> 8 & 0xff) << 8);
      *(short *)(DAT_005912d0 + 0x7a + iVar19) = *(short *)(*DAT_00860f3c + 0xa8) << 8;
      *(ushort *)(DAT_005912d0 + 0x7c + iVar19) = *(ushort *)(DAT_005912d0 + 0x70 + iVar19) >> 8;
      *(ushort *)(DAT_005912d0 + 0x7e + iVar19) = *(ushort *)(DAT_005912d0 + 0x72 + iVar19) >> 8;
      *(ushort *)(DAT_005912d0 + 0x80 + iVar19) = *(ushort *)(DAT_005912d0 + 0x74 + iVar19) >> 8;
      *(undefined2 *)(DAT_005912d0 + 0x42 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 0xac);
      if (*(short *)(DAT_005912d0 + 0x42 + iVar19) < 0x80) {
        *(undefined2 *)(DAT_005912d0 + 0x42 + iVar19) = 0xffff;
      }
      *(undefined2 *)(DAT_005912d0 + 0x44 + iVar19) = *(undefined2 *)(*DAT_00860f3c + 0xae);
      if (*(short *)(DAT_005912d0 + 0x44 + iVar19) < 0x80) {
        *(undefined2 *)(DAT_005912d0 + 0x44 + iVar19) = 0xffff;
      }
      FUN_004ce480(DAT_00860f3c,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005912d0 + iVar19,local_128,0x1f);
      FUN_004d6010(local_28,*DAT_00860f3c + 0x44);
      FUN_004d6010(local_134,*DAT_00860f3c + 0x34);
      FUN_004d6010(local_130,*DAT_00860f3c + 100);
      FUN_0046d380(local_28);
      FUN_0046d380(local_134);
      FUN_0046d380(local_130);
      FUN_004d8ba0(DAT_00860f3c);
      FUN_004cd100(DAT_00860f3c,0xc0);
      FUN_004ce370(DAT_00860f3c);
      FUN_004ab8d0(0);
    }
    if ((short)local_16c <= (short)local_154) break;
    sVar14 = sVar14 + 1;
    iVar19 = iVar19 + 0x88;
    iVar24 = iVar24 + 0x44;
    local_28 = local_28 + 0x100;
    local_134 = local_134 + 0x100;
    local_130 = local_130 + 0x100;
  } while (sVar14 < 0x100);
  cVar12 = FUN_004703c0();
  if (cVar12 != '\0') {
    sVar14 = 0;
    local_144 = 0;
    do {
      if (*(char *)(DAT_005912d0 + 0x86 + local_144) != '\0') {
        iVar19 = sVar14 + 1;
        if ((short)iVar19 < 0x100) {
          iVar24 = (short)iVar19 * 0x88;
          do {
            if (*(char *)(DAT_005912d0 + 0x86 + iVar24) != '\0') {
              sVar22 = (short)iVar19;
              cVar12 = FUN_0046bdf0((int)sVar14,(int)sVar22);
              if ((cVar12 != '\0') &&
                 (cVar12 = FUN_0046bc90((int)sVar14,(int)sVar22), cVar12 != '\0')) {
                FUN_00470120("warning: govts ");
                FUN_004701f0(sVar14 + 0x80);
                FUN_00470120(" and ");
                FUN_004701f0(sVar22 + 0x80);
                FUN_00470120(" are simultaneously allies and enemies\n");
              }
            }
            iVar19 = iVar19 + 1;
            iVar24 = iVar24 + 0x88;
          } while ((short)iVar19 < 0x100);
        }
      }
      sVar14 = sVar14 + 1;
      local_144 = local_144 + 0x88;
    } while (sVar14 < 0x100);
  }
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_130 = (undefined *)0x0;
  local_28 = (undefined *)FUN_004ce470(0x70917273);
  iVar19 = 0;
  local_134 = (undefined *)0x0;
  iVar24 = 0;
  do {
    *(undefined1 *)(DAT_005912d4 + 0x620 + iVar19) = 0;
    *(undefined2 *)(DAT_005912d4 + 4 + iVar19) = 0xffff;
    iVar18 = (int)(short)local_134;
    DAT_008610d0 = (int *)FUN_004ce250(0x70917273,(int)(short)(iVar18 + 0x80));
    if (DAT_008610d0 == (int *)0x0) {
      *(undefined1 *)(DAT_005912d4 + iVar19 + 0x644) = DAT_0056df7d;
      uVar27 = DAT_005912d4;
      *(undefined1 *)(DAT_005912d4 + 0x624 + iVar19) = 0;
      *(undefined2 *)(uVar27 + 10 + iVar19) = 0;
      *(undefined2 *)(DAT_005912d4 + 2 + iVar19) = 0xffff;
      *(undefined1 *)(DAT_005912d4 + 0x623 + iVar19) = 0;
    }
    else {
      local_130 = (undefined *)((int)local_130 + 1);
      FUN_004d8b80(DAT_008610d0);
      *(undefined2 *)(DAT_005912d4 + iVar19) = *(undefined2 *)*DAT_008610d0;
      *(undefined2 *)(DAT_005912d4 + 2 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 2);
      *(undefined2 *)(DAT_005912d4 + 4 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 4);
      *(undefined2 *)(DAT_005912d4 + 6 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 6);
      *(undefined2 *)(DAT_005912d4 + 8 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 8);
      *(undefined2 *)(DAT_005912d4 + 10 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 10);
      sVar14 = *(short *)(DAT_005912d4 + 10 + iVar19);
      if ((sVar14 < 0x80) || (0x37f < sVar14)) {
        *(undefined2 *)(DAT_005912d4 + 10 + iVar19) = 0;
      }
      else {
        psVar1 = (short *)(DAT_005912d4 + 10 + iVar19);
        *psVar1 = *psVar1 + -0x80;
        if (*(short *)(DAT_005912a4 + 10 + *(short *)(DAT_005912d4 + 10 + iVar19) * 0xabc) == -9999)
        {
          FUN_00470120(&DAT_0056e21d);
          FUN_004701f0(iVar18 + 0x80);
          FUN_00470120(" refers to nonexistent ship type ");
          FUN_004701f0(*(short *)(DAT_005912d4 + 10 + iVar19) + 0x80);
          FUN_00470120(&DAT_0056dfbd);
          *(undefined2 *)(DAT_005912d4 + 10 + iVar19) = 0xffff;
        }
      }
      *(undefined4 *)(DAT_005912d4 + 0x618 + iVar19) = *(undefined4 *)(*DAT_008610d0 + 0x24);
      local_14 = (int)*(short *)(*DAT_008610d0 + 0x28);
      *(float *)(DAT_005912d4 + 0x61c + iVar19) = (float)(int)*(short *)(*DAT_008610d0 + 0x28);
      uVar27 = DAT_005912d4;
      local_1c = *(float *)(DAT_005912d4 + 0x61c + iVar19) / (float)_DAT_00575e48;
      *(float *)(DAT_005912d4 + 0x61c + iVar19) = local_1c;
      *(undefined2 *)(uVar27 + 0xc + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x2c);
      *(undefined2 *)(DAT_005912d4 + 0xe + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x2e);
      *(undefined2 *)(DAT_005912d4 + 0x10 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x30);
      *(undefined2 *)(DAT_005912d4 + 0x14 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x32);
      *(undefined2 *)(DAT_005912d4 + 0x16 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x17e);
      *(undefined2 *)(DAT_005912d4 + 0x12 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x2a);
      *(ushort *)(DAT_005912d4 + 0x78c + iVar19) =
           (ushort)((uint)*(undefined4 *)(*DAT_008610d0 + 0x17a) >> 0x13) & 0x1f;
      piVar10 = DAT_008610d0;
      uVar27 = DAT_005912d4;
      *(ushort *)(DAT_005912d4 + 0x78e + iVar19) =
           (ushort)(*(uint *)(*DAT_008610d0 + 0x17a) >> 5) & 0x1f;
      *(ushort *)(uVar27 + 0x790 + iVar19) = (ushort)(*(uint *)(*piVar10 + 0x17a) >> 3) & 0x1f;
      if (*(short *)(DAT_005912d4 + 0x10 + iVar19) < 0x80) {
        *(undefined2 *)(DAT_005912d4 + 0x10 + iVar19) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912d4 + 0x10 + iVar19);
        *psVar1 = *psVar1 + -0x80;
      }
      if (*(short *)(DAT_005912d4 + 0x12 + iVar19) < 0x80) {
        *(undefined2 *)(DAT_005912d4 + 0x12 + iVar19) = 0xffff;
      }
      sVar14 = *(short *)(DAT_005912d4 + 2 + iVar19);
      if ((sVar14 < 0x80) || (0x17f < sVar14)) {
        *(undefined2 *)(DAT_005912d4 + 2 + iVar19) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005912d4 + 2 + iVar19);
        *psVar1 = *psVar1 + -0x80;
      }
      *(undefined2 *)(DAT_005912d4 + 0x784 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x134);
      *(undefined2 *)(DAT_005912d4 + 0x788 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x136);
      *(undefined2 *)(DAT_005912d4 + 0x786 + iVar19) = *(undefined2 *)(*DAT_008610d0 + 0x138);
      if (*(short *)(DAT_005912d4 + 0x784 + iVar19) < 1) {
        *(undefined2 *)(DAT_005912d4 + 0x784 + iVar19) = 0xffff;
        uVar27 = DAT_005912d4;
        *(undefined2 *)(DAT_005912d4 + 0x788 + iVar19) = 0;
        *(undefined2 *)(uVar27 + 0x786 + iVar19) = 0;
      }
      else {
        if (*(short *)(DAT_005912d4 + 0x786 + iVar19) < 0) {
          *(undefined2 *)(DAT_005912d4 + 0x786 + iVar19) = 0;
        }
        if (*(short *)(DAT_005912d4 + 0x788 + iVar19) < 0) {
          *(undefined2 *)(DAT_005912d4 + 0x788 + iVar19) = 0;
        }
        if (100 < *(short *)(DAT_005912d4 + 0x786 + iVar19)) {
          *(undefined2 *)(DAT_005912d4 + 0x786 + iVar19) = 100;
        }
      }
      iVar18 = *DAT_008610d0;
      local_168[1] = *(undefined2 *)(iVar18 + 0xe);
      local_168[0] = *(short *)(iVar18 + 0xc);
      local_168[3] = *(undefined2 *)(iVar18 + 0x12);
      local_168[2] = *(undefined2 *)(iVar18 + 0x10);
      local_99c._2_2_ = *(undefined2 *)(iVar18 + 0x16);
      local_99c._0_2_ = *(undefined2 *)(iVar18 + 0x14);
      local_996 = *(undefined2 *)(iVar18 + 0x1a);
      local_998 = *(undefined2 *)(iVar18 + 0x18);
      local_98c._2_2_ = *(undefined2 *)(iVar18 + 0x1e);
      local_98c._0_2_ = *(undefined2 *)(iVar18 + 0x1c);
      local_986 = *(undefined2 *)(iVar18 + 0x22);
      local_988 = *(undefined2 *)(iVar18 + 0x20);
      sVar14 = 0;
      do {
        iVar15 = (int)sVar14;
        iVar18 = iVar24 * 2;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x18 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x418 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x1a + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x41a + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x1c + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x41c + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x1e + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x41e + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x20 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x420 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x22 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x422 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x24 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x424 + iVar15 * 2) = 0;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x26 + iVar15 * 2) = 0;
        sVar14 = sVar14 + 8;
        *(undefined2 *)(iVar18 + DAT_005912d4 + 0x426 + iVar15 * 2) = 0;
      } while (sVar14 < 0x100);
      sVar14 = 0;
      do {
        iVar18 = (int)sVar14;
        if (0x7f < local_168[iVar18]) {
          sVar22 = local_168[iVar18];
          *(short *)(iVar24 * 2 + DAT_005912d4 + 0x18 + (sVar22 + -0x80) * 2) =
               (short)*(undefined4 *)((int)&local_99c + iVar18 * 2);
          *(short *)(iVar24 * 2 + DAT_005912d4 + 0x418 + (sVar22 + -0x80) * 2) =
               (short)*(undefined4 *)((int)&local_98c + iVar18 * 2);
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 4);
      FUN_004d6010(DAT_005912d4 + iVar19 + 0x743,*DAT_008610d0 + 0x13a);
      FUN_004d6010(DAT_005912d4 + iVar19 + 0x644,*DAT_008610d0 + 0x34);
      FUN_0046d380(DAT_005912d4 + iVar19 + 0x743);
      FUN_004cd100(DAT_008610d0,400);
      *(undefined1 *)(DAT_005912d4 + 0x620 + iVar19) = 1;
      FUN_004ce480(DAT_008610d0,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005912d4 + iVar19 + 0x624,local_128,0x1e);
      FUN_004d8ba0(DAT_008610d0);
      FUN_004ce370(DAT_008610d0);
      *(undefined1 *)(DAT_005912d4 + 0x623 + iVar19) = 1;
      FUN_004ab8d0(0);
    }
    if ((short)local_28 <= (short)local_130) break;
    iVar19 = iVar19 + 0x794;
    iVar24 = iVar24 + 0x3ca;
    local_134 = (undefined *)((int)local_134 + 1);
  } while ((short)local_134 < 0x400);
  *(undefined2 *)(DAT_005912d4 + 0x1e486c) = 0xffff;
  *(undefined2 *)(DAT_005912d4 + 0x1e486e) = 0xffff;
  *(undefined2 *)(DAT_005912d4 + 0x1e4870) = 3;
  uVar27 = DAT_005912d4;
  *(undefined2 *)(DAT_005912d4 + 0x1e4872) = 4;
  *(undefined2 *)(uVar27 + 0x1e4874) = 0xffff;
  *(undefined4 *)(DAT_005912d4 + 0x1e4e84) = 0;
  *(undefined4 *)(DAT_005912d4 + 0x1e4e88) = 0xbf800000;
  *(undefined2 *)(DAT_005912d4 + 0x1e4878) = 8;
  *(undefined2 *)(DAT_005912d4 + 0x1e487a) = 0xffff;
  *(undefined2 *)(DAT_005912d4 + 0x1e487c) = 0xffff;
  uVar27 = DAT_005912d4;
  *(undefined2 *)(DAT_005912d4 + 0x1e4880) = 2;
  *(undefined2 *)(uVar27 + 0x1e4ffc) = 0;
  uVar25 = DAT_005912d4;
  *(undefined2 *)(DAT_005912d4 + 0x1e4ffa) = *(undefined2 *)(uVar27 + 0x1e4ffc);
  *(undefined2 *)(DAT_005912d4 + 0x1e4ff8) = *(undefined2 *)(uVar25 + 0x1e4ffa);
  *(undefined1 *)(DAT_005912d4 + 0x1e4e8c) = 1;
  FUN_004fc170(DAT_005912d4 + 0x1e4e90,"Captain Hector");
  FUN_004fc170(DAT_005912d4 + 0x1e4faf,"Shareware Enforcer");
  iVar19 = 0;
  sVar14 = 0;
  sVar22 = 0;
  iVar24 = 0;
  do {
    if ((*(short *)(DAT_005912a4 + 10 + iVar24) != -9999) &&
       (_DAT_00575e98 < *(float *)(DAT_005912a4 + 0x38 + iVar24))) {
      iVar19 = iVar19 + *(int *)(DAT_005912a4 + 0x5c + iVar24);
      sVar14 = sVar14 + 1;
    }
    sVar22 = sVar22 + 1;
    iVar24 = iVar24 + 0xabc;
  } while (sVar22 < 0x300);
  if (sVar14 < 1) {
    iVar19 = 300;
  }
  else {
    iVar19 = iVar19 / (int)sVar14;
  }
  *(undefined2 *)(DAT_005912d4 + 0x1e4876) = 0xffff;
  sVar14 = 0;
  iVar24 = 0;
  do {
    if ((((*(short *)(DAT_005912a4 + 10 + iVar24) != 9999) &&
         (1 < *(short *)(DAT_005912a4 + 0x12 + iVar24))) &&
        ((double)iVar19 * _DAT_00575ea0 <= (double)*(int *)(DAT_005912a4 + 0x5c + iVar24))) &&
       (_DAT_00575e98 < *(float *)(DAT_005912a4 + 0x38 + iVar24))) {
      *(short *)(DAT_005912d4 + 0x1e4876) = sVar14;
      break;
    }
    sVar14 = sVar14 + 1;
    iVar24 = iVar24 + 0xabc;
  } while (sVar14 < 0x300);
  if (*(short *)(DAT_005912d4 + 0x1e4876) == -1) {
    *(undefined2 *)(DAT_005912d4 + 0x1e4876) = 0;
  }
  sVar14 = 0;
  do {
    iVar24 = (int)sVar14;
    *(undefined2 *)(DAT_005912d4 + 0x1e4884 + iVar24 * 2) = 0;
    *(undefined2 *)(DAT_005912d4 + 0x1e4886 + iVar24 * 2) = 0;
    uVar27 = DAT_005912d4;
    *(undefined2 *)(DAT_005912d4 + 0x1e4888 + iVar24 * 2) = 0;
    *(undefined2 *)(uVar27 + 0x1e488a + iVar24 * 2) = 0;
    *(undefined2 *)(DAT_005912d4 + 0x1e488c + iVar24 * 2) = 0;
    *(undefined2 *)(DAT_005912d4 + 0x1e488e + iVar24 * 2) = 0;
    uVar27 = DAT_005912d4;
    sVar14 = sVar14 + 8;
    *(undefined2 *)(DAT_005912d4 + 0x1e4890 + iVar24 * 2) = 0;
    *(undefined2 *)(uVar27 + 0x1e4892 + iVar24 * 2) = 0;
  } while (sVar14 < 0x100);
  sVar14 = 0;
  sVar22 = 0;
  iVar24 = 0;
  do {
    if ((((-2 < *(short *)(DAT_005912b4 + 6 + iVar24)) &&
         (sVar17 = *(short *)(DAT_005912b4 + 2 + iVar24), 0 < sVar17)) &&
        ((sVar23 = *(short *)(DAT_005912b4 + 4 + iVar24), 0 < sVar23 &&
         (*(short *)(DAT_005912b4 + 0x7a + iVar24) < 1)))) &&
       (((double)iVar19 / _DAT_00575ea8 <= (double)(int)sVar17 ||
        ((double)iVar19 / _DAT_00575ea8 <= (double)(int)sVar23)))) {
      *(undefined2 *)(DAT_005912d4 + 0x1e4884 + sVar22 * 2) = 10;
      *(undefined2 *)(DAT_005912d4 + 0x1e4c84 + sVar22 * 2) = 1000;
      sVar14 = sVar14 + 1;
      if ((((DAT_0059799e < 0x23) && (2 < sVar14)) ||
          ((((DAT_0059799e < 0x28 && (3 < sVar14)) || ((DAT_0059799e < 0x2d && (4 < sVar14)))) ||
           ((DAT_0059799e < 0x32 && (5 < sVar14)))))) || ((DAT_0059799e < 0x37 && (6 < sVar14))))
      break;
    }
    sVar22 = sVar22 + 1;
    iVar24 = iVar24 + 200;
  } while (sVar22 < 0x100);
  sVar14 = 0;
  iVar19 = 0;
  do {
    *(short *)(DAT_005912d4 + 0x78a + iVar19) = sVar14;
    *(short *)(DAT_005912d4 + 0x78a + (short)(sVar14 + 1) * 0x794) = sVar14 + 1;
    *(short *)(DAT_005912d4 + 0x78a + (short)(sVar14 + 2) * 0x794) = sVar14 + 2;
    *(short *)(DAT_005912d4 + 0x78a + (short)(sVar14 + 3) * 0x794) = sVar14 + 3;
    *(short *)(DAT_005912d4 + 0x78a + (short)(sVar14 + 4) * 0x794) = sVar14 + 4;
    *(short *)(DAT_005912d4 + 0x78a + (short)(sVar14 + 5) * 0x794) = sVar14 + 5;
    sVar17 = sVar14 + 7;
    *(short *)(DAT_005912d4 + 0x78a + (short)(sVar14 + 6) * 0x794) = sVar14 + 6;
    sVar22 = sVar14 + 7;
    sVar14 = sVar14 + 8;
    iVar19 = iVar19 + 0x3ca0;
    *(short *)(DAT_005912d4 + 0x78a + sVar17 * 0x794) = sVar22;
  } while (sVar14 < 0x400);
  iVar19 = 0;
  local_14 = 0;
  do {
    bVar5 = *(byte *)(DAT_005912d4 + 0x624 + iVar19);
    local_14c = (uint)bVar5;
    if ('\0' < (char)bVar5) {
      sVar14 = 0;
      if (0 < (short)local_14) {
        iVar24 = 0;
        local_12c = DAT_005912d4;
        local_148 = (int *)(DAT_005912d4 + iVar19 + 0x625);
        do {
          if (('\0' < *(char *)(DAT_005912d4 + 0x624 + iVar24)) &&
             (sVar14 == *(short *)(DAT_005912d4 + 0x78a + iVar24))) {
            iVar18 = FUN_004d60e0(local_148,local_12c + 0x625,(int)(char)local_14c);
            if (iVar18 == 0) {
              *(short *)(DAT_005912d4 + 0x78a + iVar19) = sVar14;
              break;
            }
          }
          sVar14 = sVar14 + 1;
          iVar24 = iVar24 + 0x794;
          local_12c = local_12c + 0x794;
        } while (sVar14 < (short)local_14);
      }
    }
    iVar19 = iVar19 + 0x794;
    local_14 = local_14 + 1;
  } while ((short)local_14 < 0x400);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_20 = (undefined *)0x0;
  local_140 = 0;
  iVar19 = 0;
  do {
    if (*(char *)(DAT_005912b0 + 0x1ed + local_140) != '\0') {
      local_148 = (int *)(int)(short)local_20;
      sVar14 = 0;
      puVar20 = (undefined *)((int)local_148 + 0x80);
      do {
        iVar24 = (int)sVar14;
        sVar22 = *(short *)(iVar19 * 2 + DAT_005912b0 + 0x4a + iVar24 * 2);
        if ((sVar22 != -1) && (*(char *)(DAT_005912cc + 0x48 + sVar22 * 0x4a) == '\0')) {
          FUN_00470120("warning: system ");
          FUN_004701f0(puVar20);
          FUN_00470120(&DAT_0056e36d);
          FUN_004701f0(*(short *)(iVar19 * 2 + DAT_005912b0 + 0x4a + iVar24 * 2) + 0x80);
          FUN_00470120(&DAT_0056dfbd);
          *(undefined2 *)(iVar19 * 2 + DAT_005912b0 + 0x4a + iVar24 * 2) = 0xffff;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 8);
      sVar14 = 0;
      puVar20 = (undefined *)((int)local_148 + 0x80);
      do {
        iVar24 = (int)sVar14;
        sVar22 = *(short *)(iVar19 * 2 + DAT_005912b0 + 0x98 + iVar24 * 2);
        if ((sVar22 != -1) && (*(char *)(DAT_005912d4 + 0x623 + sVar22 * 0x794) == '\0')) {
          FUN_00470120("warning: system ");
          FUN_004701f0(puVar20);
          FUN_00470120(&DAT_0056e39d);
          FUN_004701f0(*(short *)(iVar19 * 2 + DAT_005912b0 + 0x98 + iVar24 * 2) + 0x80);
          FUN_00470120(&DAT_0056dfbd);
          *(undefined2 *)(iVar19 * 2 + DAT_005912b0 + 0x98 + iVar24 * 2) = 0xffff;
        }
        sVar14 = sVar14 + 1;
      } while (sVar14 < 8);
    }
    local_140 = local_140 + 0x1fc;
    iVar19 = iVar19 + 0xfe;
    local_20 = (undefined *)((int)local_20 + 1);
  } while ((short)local_20 < 0x800);
  sVar22 = 0;
  local_1c = (float)FUN_004ce470(0x9a6f7073);
  sVar14 = 0;
  iVar19 = 0;
  do {
    *(undefined2 *)(DAT_0059149c + 10 + iVar19) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar19) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar19) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar19) = 0xffff;
    iVar24 = (short)(sVar14 + 1) * 0x210;
    *(undefined2 *)(DAT_0059149c + iVar19) = 0x8001;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar19) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar24) = 0x8001;
    iVar18 = (short)(sVar14 + 2) * 0x210;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar24) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar18) = 0x8001;
    iVar24 = (short)(sVar14 + 3) * 0x210;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar18) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar24) = 0x8001;
    iVar18 = (short)(sVar14 + 4) * 0x210;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar24) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar18) = 0x8001;
    iVar24 = (short)(sVar14 + 5) * 0x210;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar18) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar24) = 0x8001;
    iVar18 = (short)(sVar14 + 6) * 0x210;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar24) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar18) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar18) = 0x8001;
    iVar24 = (short)(sVar14 + 7) * 0x210;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar18) = 0;
    *(undefined2 *)(DAT_0059149c + 10 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 0xc + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 8 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + 2 + iVar24) = 0xffff;
    *(undefined2 *)(DAT_0059149c + iVar24) = 0x8001;
    sVar14 = sVar14 + 8;
    iVar19 = iVar19 + 0x1080;
    *(undefined1 *)(DAT_0059149c + 0x20e + iVar24) = 0;
  } while (sVar14 < 0x100);
  sVar14 = 0;
  iVar19 = 0;
  do {
    DAT_008611f0 = (int *)FUN_004ce250(0x9a6f7073,(int)(short)(sVar14 + 0x80));
    if (DAT_008611f0 == (int *)0x0) {
      *(undefined1 *)(DAT_0059149c + iVar19 + 0xe) = DAT_0056df7d;
    }
    else {
      sVar22 = sVar22 + 1;
      FUN_004d8b80(DAT_008611f0);
      *(undefined2 *)(DAT_0059149c + iVar19) = *(undefined2 *)*DAT_008611f0;
      *(undefined2 *)(DAT_0059149c + 4 + iVar19) = *(undefined2 *)(*DAT_008611f0 + 2);
      *(undefined2 *)(DAT_0059149c + 6 + iVar19) = *(undefined2 *)(*DAT_008611f0 + 4);
      *(undefined2 *)(DAT_0059149c + 8 + iVar19) = *(undefined2 *)(*DAT_008611f0 + 6);
      *(undefined2 *)(DAT_0059149c + 10 + iVar19) = *(undefined2 *)(*DAT_008611f0 + 8);
      *(undefined2 *)(DAT_0059149c + 0xc + iVar19) = 0;
      if (5 < *(short *)(DAT_0059149c + 4 + iVar19)) {
        *(undefined2 *)(DAT_0059149c + 4 + iVar19) = 5;
      }
      if (*(short *)(DAT_0059149c + 4 + iVar19) < 0) {
        *(undefined2 *)(DAT_0059149c + 4 + iVar19) = 0xffff;
      }
      FUN_004d6010(DAT_0059149c + iVar19 + 0xe,*DAT_008611f0 + 10);
      *(undefined1 *)(DAT_0059149c + 0x20e + iVar19) = 1;
      FUN_004cd100(DAT_008611f0,0x11a);
      FUN_004ce480(DAT_008611f0,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_0046eeb0(DAT_0059149c + iVar19 + 0x10d,local_128);
      FUN_004d8ba0(DAT_008611f0);
      FUN_004ce370(DAT_008611f0);
      FUN_004ab8d0(0);
    }
    if (local_1c._0_2_ <= sVar22) break;
    sVar14 = sVar14 + 1;
    iVar19 = iVar19 + 0x210;
  } while (sVar14 < 0x100);
  sVar14 = 0;
  iVar19 = 0;
  do {
    iVar24 = DAT_005914a0;
    *(undefined2 *)(DAT_005914a0 + 6 + iVar19) = 0;
    *(undefined2 *)(iVar24 + 4 + iVar19) = *(undefined2 *)(iVar24 + 6 + iVar19);
    *(undefined1 *)(DAT_005914a0 + 9 + iVar19) = 0;
    DAT_008613fc = (int *)FUN_004ce250(0x6e916275,(int)(short)(sVar14 + 0x80));
    if (DAT_008613fc != (int *)0x0) {
      *(undefined2 *)(DAT_005914a0 + iVar19) = *(undefined2 *)*DAT_008613fc;
      *(undefined2 *)(DAT_005914a0 + 2 + iVar19) = *(undefined2 *)(*DAT_008613fc + 2);
      *(undefined2 *)(DAT_005914a0 + 4 + iVar19) = *(undefined2 *)(*DAT_008613fc + 4);
      *(undefined2 *)(DAT_005914a0 + 6 + iVar19) = *(undefined2 *)(*DAT_008613fc + 6);
      FUN_004d6010(DAT_005914a0 + iVar19 + 10,*DAT_008613fc + 8);
      FUN_004d6010(DAT_005914a0 + iVar19 + 0x109,*DAT_008613fc + 0x107);
      FUN_004ce370(DAT_008613fc);
      FUN_004ab8d0(0);
    }
    sVar14 = sVar14 + 1;
    iVar19 = iVar19 + 0x208;
  } while (sVar14 < 0x20);
  sVar14 = 0;
  do {
    iVar19 = (int)sVar14;
    *(undefined4 *)(DAT_005912c0 + iVar19 * 8) = 0x3e800000;
    *(undefined2 *)(DAT_005912c0 + 4 + iVar19 * 8) = 0xffff;
    *(short *)(DAT_005912c0 + 6 + iVar19 * 8) = sVar14;
    DAT_00861408 = (int *)FUN_004ce250(0x629a9a6d,(int)(short)(sVar14 + 0x80));
    if (DAT_00861408 != (int *)0x0) {
      local_14 = (int)*(short *)*DAT_00861408;
      *(float *)(DAT_005912c0 + iVar19 * 8) = (float)local_14;
      *(undefined2 *)(DAT_005912c0 + 4 + iVar19 * 8) = *(undefined2 *)(*DAT_00861408 + 2);
      *(undefined2 *)(DAT_005912c0 + 6 + iVar19 * 8) = *(undefined2 *)(*DAT_00861408 + 4);
      local_1c = *(float *)(DAT_005912c0 + iVar19 * 8) * (float)_DAT_00575e60;
      *(float *)(DAT_005912c0 + iVar19 * 8) = local_1c;
      FUN_004ce370(DAT_00861408);
      FUN_004ab8d0(0);
    }
    sVar14 = sVar14 + 1;
  } while (sVar14 < 0x40);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_158 = (undefined1 *)0x0;
  local_28 = (undefined *)FUN_004ce470(0x666c9174);
  sVar14 = 0;
  iVar24 = 0;
  iVar19 = 0;
  do {
    *(undefined2 *)(DAT_005914a4 + iVar24) = 0xffff;
    DAT_00861540 = (int *)FUN_004ce250(0x666c9174,(int)(short)(sVar14 + 0x80));
    if (DAT_00861540 == (int *)0x0) {
      *(undefined1 *)(DAT_005914a4 + iVar24 + 0x20) = DAT_0056df7d;
    }
    else {
      local_158 = (undefined1 *)((int)local_158 + 1);
      FUN_004d8b80(DAT_00861540);
      *(undefined2 *)(DAT_005914a4 + iVar24) = *(undefined2 *)*DAT_00861540;
      if (*(short *)(DAT_005914a4 + iVar24) < 0x80) {
        *(undefined2 *)(DAT_005914a4 + iVar24) = 0;
      }
      else {
        *(short *)(DAT_005914a4 + iVar24) = *(short *)(DAT_005914a4 + iVar24) + -0x80;
      }
      *(undefined2 *)(DAT_005914a4 + 2 + iVar24) = *(undefined2 *)(*DAT_00861540 + 0x1a);
      *(undefined2 *)(DAT_005914a4 + 0x1c + iVar24) = *(undefined2 *)(*DAT_00861540 + 0x1c);
      *(undefined2 *)(DAT_005914a4 + 0x1e + iVar24) = *(undefined2 *)(*DAT_00861540 + 0x11e);
      *(undefined2 *)(DAT_005914a4 + 0x120 + iVar24) = *(undefined2 *)(*DAT_00861540 + 0x120);
      if (*(short *)(DAT_005914a4 + 2 + iVar24) < 0x80) {
        *(undefined2 *)(DAT_005914a4 + 2 + iVar24) = 0xffff;
      }
      else {
        psVar1 = (short *)(DAT_005914a4 + 2 + iVar24);
        *psVar1 = *psVar1 + -0x80;
      }
      sVar22 = 0;
      do {
        iVar18 = (int)sVar22;
        *(undefined2 *)(iVar19 * 2 + DAT_005914a4 + 4 + iVar18 * 2) =
             *(undefined2 *)(*DAT_00861540 + 2 + iVar18 * 2);
        if (*(short *)(iVar19 * 2 + DAT_005914a4 + 4 + iVar18 * 2) < 0x80) {
          *(undefined2 *)(iVar19 * 2 + DAT_005914a4 + 4 + iVar18 * 2) = 0xffff;
          *(undefined2 *)(iVar19 * 2 + DAT_005914a4 + 0xc + iVar18 * 2) = 0;
          *(undefined2 *)(iVar19 * 2 + DAT_005914a4 + 0x14 + iVar18 * 2) = 0;
        }
        else {
          psVar1 = (short *)(iVar19 * 2 + DAT_005914a4 + 4 + iVar18 * 2);
          *psVar1 = *psVar1 + -0x80;
          *(undefined2 *)(iVar19 * 2 + DAT_005914a4 + 0xc + iVar18 * 2) =
               *(undefined2 *)(*DAT_00861540 + 10 + iVar18 * 2);
          *(undefined2 *)(iVar19 * 2 + DAT_005914a4 + 0x14 + iVar18 * 2) =
               *(undefined2 *)(*DAT_00861540 + 0x12 + iVar18 * 2);
        }
        sVar22 = sVar22 + 1;
      } while (sVar22 < 4);
      FUN_004d6010(DAT_005914a4 + iVar24 + 0x20,*DAT_00861540 + 0x1e);
      FUN_004cd100(DAT_00861540,0x132);
      FUN_004d8ba0(DAT_00861540);
      FUN_004ce370(DAT_00861540);
      FUN_004ab8d0(0);
    }
    if ((short)local_28 <= (short)local_158) break;
    sVar14 = sVar14 + 1;
    iVar24 = iVar24 + 0x124;
    iVar19 = iVar19 + 0x92;
  } while (sVar14 < 0x100);
  if (DAT_00596d27 == '\0') {
    FUN_00497500(10);
  }
  local_14 = 0;
  local_148 = (int *)FUN_004ce470(0x6a9f6e6b);
  iVar19 = 0;
  iVar24 = 0;
  sVar14 = 0;
  do {
    iVar18 = DAT_005914bc;
    *(undefined2 *)(DAT_005914bc + 0x10 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(iVar18 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 0x12 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 2 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 0x14 + iVar19 * 2) = 0xffff;
    iVar18 = DAT_005914bc;
    *(undefined2 *)(DAT_005914bc + 4 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(iVar18 + 0x16 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 6 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 0x18 + iVar19 * 2) = 0xffff;
    iVar18 = DAT_005914bc;
    *(undefined2 *)(DAT_005914bc + 8 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(iVar18 + 0x1a + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 10 + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 0x1c + iVar19 * 2) = 0xffff;
    iVar18 = DAT_005914bc;
    *(undefined2 *)(DAT_005914bc + 0xc + iVar19 * 2) = 0xffff;
    *(undefined2 *)(iVar18 + 0x1e + iVar19 * 2) = 0xffff;
    *(undefined2 *)(DAT_005914bc + 0xe + iVar19 * 2) = 0xffff;
    sVar14 = sVar14 + 1;
    *(undefined2 *)(DAT_005914bc + 0x20 + iVar24) = 0xffff;
    iVar19 = iVar19 + 0x293;
    iVar24 = iVar24 + 0x526;
  } while (sVar14 < 0x80);
  sVar14 = 0;
  iVar19 = 0;
  iVar24 = 0;
  do {
    *(undefined2 *)(DAT_005914bc + 0x22 + iVar19) = 0;
    DAT_008617e8 = (int *)FUN_004ce250(0x6a9f6e6b,(int)(short)(sVar14 + 0x80));
    if (DAT_008617e8 != (int *)0x0) {
      local_14 = local_14 + 1;
      FUN_004d8b80(DAT_008617e8);
      *(undefined2 *)(DAT_005914bc + 0x20 + iVar19) = *(undefined2 *)(*DAT_008617e8 + 0x20);
      *(undefined2 *)(DAT_005914bc + 0x24 + iVar19) = *(undefined2 *)(*DAT_008617e8 + 0x22);
      *(undefined2 *)(DAT_005914bc + 0x26 + iVar19) = *(undefined2 *)(*DAT_008617e8 + 0x24);
      if (*(short *)(DAT_005914bc + 0x20 + iVar19) < 0) {
        FUN_00470120("warning: junk type ");
        FUN_004701f0(sVar14 + 0x80);
        FUN_00470120(" has invalid base price\n");
        *(undefined2 *)(DAT_005914bc + 0x20 + iVar19) = 0;
      }
      sVar22 = 0;
      do {
        iVar18 = (int)sVar22;
        *(undefined2 *)(iVar24 * 2 + DAT_005914bc + 0x10 + iVar18 * 2) =
             *(undefined2 *)(*DAT_008617e8 + 0x10 + iVar18 * 2);
        *(undefined2 *)(iVar24 * 2 + DAT_005914bc + iVar18 * 2) =
             *(undefined2 *)(*DAT_008617e8 + iVar18 * 2);
        if (*(short *)(iVar24 * 2 + DAT_005914bc + 0x10 + iVar18 * 2) < 0x80) {
          *(undefined2 *)(iVar24 * 2 + DAT_005914bc + 0x10 + iVar18 * 2) = 0xffff;
        }
        else {
          psVar1 = (short *)(iVar24 * 2 + DAT_005914bc + 0x10 + iVar18 * 2);
          *psVar1 = *psVar1 + -0x80;
        }
        if (*(short *)(iVar24 * 2 + DAT_005914bc + iVar18 * 2) < 0x80) {
          *(undefined2 *)(iVar24 * 2 + DAT_005914bc + iVar18 * 2) = 0xffff;
        }
        else {
          psVar1 = (short *)(iVar24 * 2 + DAT_005914bc + iVar18 * 2);
          *psVar1 = *psVar1 + -0x80;
        }
        sVar22 = sVar22 + 1;
      } while (sVar22 < 8);
      FUN_004ce480(DAT_008617e8,local_97a,local_178,local_128);
      FUN_004cd230(local_128);
      FUN_004d6030(DAT_005914bc + iVar19 + 0x28,local_128,0x3f);
      FUN_004d6010(DAT_005914bc + iVar19 + 0x228,*DAT_008617e8 + 0x26);
      FUN_004d6010(DAT_005914bc + iVar19 + 0x128,*DAT_008617e8 + 0x66);
      FUN_004d6010(DAT_005914bc + iVar19 + 0x328,*DAT_008617e8 + 0xa6);
      FUN_004d6010(DAT_005914bc + iVar19 + 0x427,*DAT_008617e8 + 0x1a5);
      FUN_004d8ba0(DAT_008617e8);
      FUN_004ce370(DAT_008617e8);
      FUN_004ab8d0(0);
    }
    if ((short)local_148 <= (short)local_14) break;
    sVar14 = sVar14 + 1;
    iVar19 = iVar19 + 0x526;
    iVar24 = iVar24 + 0x293;
  } while (sVar14 < 0x80);
  sVar14 = 0;
  local_14c = 0;
  do {
    if ((((*(char *)(DAT_005912a8 + 0x45 + local_14c) != '\0') &&
         (uVar27 = *(uint *)(DAT_005912a8 + 0x30 + local_14c), (uVar27 & 3) == 3)) &&
        ((*(ushort *)(DAT_005912a8 + 0x34 + local_14c) & 0x3000) == 0)) &&
       ((uVar27 & 0x77777700) == 0)) {
      sVar17 = 0;
      sVar22 = 0;
      iVar19 = 0;
      do {
        sVar23 = 0;
        do {
          if ((sVar14 == *(short *)(DAT_005914bc + iVar19 * 2 + 0x10 + sVar23 * 2)) ||
             (sVar14 == *(short *)(DAT_005914bc + iVar19 * 2 + sVar23 * 2))) {
            sVar17 = sVar17 + 1;
            break;
          }
          sVar23 = sVar23 + 1;
        } while (sVar23 < 8);
        sVar22 = sVar22 + 1;
        iVar19 = iVar19 + 0x293;
      } while (sVar22 < 0x80);
      if (sVar17 == 0) {
        FUN_00470120("warning: ");
        FUN_00470150(DAT_005912a8 + local_14c + 0x48);
        FUN_00470120(&DAT_0056de7d);
        FUN_004701f0(sVar14 + 0x80);
        FUN_00470120(") has a trade center but trades no goods\n");
        puVar2 = (uint *)(DAT_005912a8 + 0x30 + local_14c);
        *puVar2 = *puVar2 & 0xfffffffd;
      }
    }
    sVar14 = sVar14 + 1;
    local_14c = local_14c + 0x498;
    if (0x7ff < sVar14) {
      FUN_004ce470(0x63729a6e);
      iVar18 = 0;
      iVar24 = 0;
      local_20 = (undefined *)0x0;
      iVar19 = 0;
      do {
        *(undefined1 *)(DAT_005914c0 + iVar18) = 0;
        *(undefined1 *)(DAT_005914c0 + 1 + iVar18) = 0;
        *(undefined2 *)(DAT_005914c0 + 0x1e + iVar18) = 0xffff;
        *(undefined2 *)(DAT_005914c0 + 0x20 + iVar18) = 0xffff;
        iVar15 = DAT_005914c0;
        *(undefined2 *)(DAT_005914c0 + 0x26 + iVar18) = 0;
        *(undefined2 *)(iVar15 + 0x28 + iVar18) = 0;
        DAT_00863b28 = (int *)FUN_004ce250(0x63729a6e,(int)(short)((short)local_20 + 0x80));
        if (DAT_00863b28 != (int *)0x0) {
          FUN_004d8b80(DAT_00863b28);
          *(undefined2 *)(DAT_005914c0 + 6 + iVar18) = *(undefined2 *)*DAT_00863b28;
          *(undefined2 *)(DAT_005914c0 + 4 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 2);
          *(undefined2 *)(DAT_005914c0 + 2 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 4);
          *(undefined2 *)(DAT_005914c0 + 0x14 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 6);
          *(undefined2 *)(DAT_005914c0 + 0x12 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 8);
          *(undefined2 *)(DAT_005914c0 + 0x10 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 10);
          *(undefined2 *)(DAT_005914c0 + 0x1e + iVar18) = *(undefined2 *)(*DAT_00863b28 + 0xc);
          *(undefined2 *)(DAT_005914c0 + 0x20 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 0xe);
          *(undefined2 *)(DAT_005914c0 + 0x22 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 0x10);
          *(undefined2 *)(DAT_005914c0 + 0x24 + iVar18) = *(undefined2 *)(*DAT_00863b28 + 0x12);
          *(undefined2 *)(DAT_005914c0 + 0x3c + iVar18) = *(undefined2 *)(*DAT_00863b28 + 0x16);
          sVar14 = 0;
          do {
            iVar15 = (int)sVar14;
            *(undefined2 *)(iVar24 * 2 + DAT_005914c0 + 0x2a + iVar15 * 2) =
                 *(undefined2 *)(*DAT_00863b28 + 0x326 + iVar15 * 2);
            *(undefined2 *)(iVar24 * 2 + DAT_005914c0 + 0x32 + iVar15 * 2) =
                 *(undefined2 *)(*DAT_00863b28 + 0x32e + iVar15 * 2);
            if (*(short *)(iVar24 * 2 + DAT_005914c0 + 0x2a + iVar15 * 2) < 0x80) {
              *(undefined2 *)(iVar24 * 2 + DAT_005914c0 + 0x2a + iVar15 * 2) = 0xffff;
              *(undefined2 *)(iVar24 * 2 + DAT_005914c0 + 0x32 + iVar15 * 2) = 0xffff;
            }
            else {
              psVar1 = (short *)(iVar24 * 2 + DAT_005914c0 + 0x2a + iVar15 * 2);
              *psVar1 = *psVar1 + -0x80;
            }
            if (*(short *)(iVar24 * 2 + DAT_005914c0 + 0x32 + iVar15 * 2) < -1) {
              *(undefined2 *)(iVar24 * 2 + DAT_005914c0 + 0x32 + iVar15 * 2) = 0xffff;
            }
            sVar14 = sVar14 + 1;
          } while (sVar14 < 4);
          *(undefined2 *)(DAT_005914c0 + 0x3a + iVar18) = *(undefined2 *)(*DAT_00863b28 + 0x14);
          piVar10 = DAT_00863b28;
          iVar15 = DAT_005914c0;
          *(undefined4 *)(DAT_005914c0 + 0x40 + iVar19 * 4) = *(undefined4 *)(*DAT_00863b28 + 0x316)
          ;
          *(undefined4 *)(iVar15 + 0x48 + iVar19 * 4) = *(undefined4 *)(*piVar10 + 0x31e);
          *(undefined4 *)(iVar15 + 0x44 + iVar19 * 4) = *(undefined4 *)(*piVar10 + 0x31a);
          *(undefined4 *)(iVar15 + 0x4c + iVar19 * 4) = *(undefined4 *)(*piVar10 + 0x322);
          FUN_004d6010(DAT_005914c0 + iVar18 + 0x50,*piVar10 + 0x18);
          FUN_004d6010(DAT_005914c0 + iVar18 + 0x14f,*DAT_00863b28 + 0x117);
          FUN_004d6010(DAT_005914c0 + iVar18 + 0x24e,*DAT_00863b28 + 0x216);
          *(undefined1 *)(DAT_005914c0 + 1 + iVar18) = 1;
          FUN_004d8ba0(DAT_00863b28);
          FUN_004cd100(DAT_00863b28,0x336);
          FUN_004ce370(DAT_00863b28);
          FUN_004ab8d0(0);
        }
        iVar18 = iVar18 + 0x350;
        iVar24 = iVar24 + 0x1a8;
        iVar19 = iVar19 + 0xd4;
        local_20 = (undefined *)((int)local_20 + 1);
      } while ((short)local_20 < 0x200);
      sVar14 = 0;
      iVar19 = 0;
      do {
        *(undefined2 *)(DAT_005914c4 + 6 + iVar19) = 0xffff;
        *(undefined1 *)(DAT_005914c4 + iVar19) = 0;
        DAT_00863bf0 = (int *)FUN_004ce250(0x728a6e6b,(int)(short)(sVar14 + 0x80));
        if (DAT_00863bf0 == (int *)0x0) {
          *(undefined1 *)(DAT_005914c4 + 1 + iVar19) = 0;
          *(undefined1 *)(DAT_005914c4 + iVar19 + 0x1e) = DAT_0056df7d;
          *(undefined1 *)(DAT_005914c4 + iVar19 + 0x9e) = DAT_0056df7d;
          *(undefined1 *)(DAT_005914c4 + iVar19 + 0xde) = DAT_0056df7d;
        }
        else {
          FUN_004d8b80(DAT_00863bf0);
          *(undefined1 *)(DAT_005914c4 + 1 + iVar19) = 1;
          *(undefined2 *)(DAT_005914c4 + 6 + iVar19) = *(undefined2 *)(*DAT_00863bf0 + 2);
          if (*(short *)(DAT_005914c4 + 6 + iVar19) < 0x80) {
            *(undefined2 *)(DAT_005914c4 + 6 + iVar19) = 0xffff;
          }
          else {
            psVar1 = (short *)(DAT_005914c4 + 6 + iVar19);
            *psVar1 = *psVar1 + -0x80;
          }
          *(undefined2 *)(DAT_005914c4 + 4 + iVar19) = *(undefined2 *)*DAT_00863bf0;
          *(undefined4 *)(DAT_005914c4 + 0x14 + iVar19) = *(undefined4 *)(*DAT_00863bf0 + 0xe);
          *(undefined4 *)(DAT_005914c4 + 0x18 + iVar19) = *(undefined4 *)(*DAT_00863bf0 + 0x12);
          *(undefined2 *)(DAT_005914c4 + 0x1c + iVar19) = *(undefined2 *)(*DAT_00863bf0 + 0x16);
          *(undefined4 *)(DAT_005914c4 + 0xc + iVar19) = *(undefined4 *)(*DAT_00863bf0 + 6);
          *(undefined4 *)(DAT_005914c4 + 0x10 + iVar19) = *(undefined4 *)(*DAT_00863bf0 + 10);
          *(undefined2 *)(DAT_005914c4 + 8 + iVar19) = *(undefined2 *)(*DAT_00863bf0 + 4);
          if (*(short *)(DAT_005914c4 + 8 + iVar19) < 1) {
            *(undefined2 *)(DAT_005914c4 + 8 + iVar19) = 100;
          }
          FUN_004ce480(DAT_00863bf0,local_97a,local_178,local_128);
          FUN_004cd230(local_128);
          FUN_0046d250(local_128);
          FUN_004d6030(DAT_005914c4 + iVar19 + 0x1e,local_128,0x7f);
          FUN_004d6010(DAT_005914c4 + iVar19 + 0x9e,*DAT_00863bf0 + 0x18);
          FUN_004d6010(DAT_005914c4 + iVar19 + 0xde,*DAT_00863bf0 + 0x58);
          FUN_004d8ba0(DAT_00863bf0);
          FUN_004cd100(DAT_00863bf0,0x98);
          FUN_004ce370(DAT_00863bf0);
          FUN_004ab8d0(0);
        }
        sVar14 = sVar14 + 1;
        iVar19 = iVar19 + 0x120;
      } while (sVar14 < 0x80);
      iVar24 = 0;
      local_134 = (undefined *)0x0;
      iVar19 = 0;
      do {
        DAT_00863b54 = (int *)FUN_004ce250(0x729a6964,(int)(short)((short)local_134 + 0x80));
        if (DAT_00863b54 != (int *)0x0) {
          FUN_004d8b80(DAT_00863b54);
          piVar10 = DAT_00863b54;
          *(undefined2 *)((int)&DAT_005912dc + iVar24) = *(undefined2 *)*DAT_00863b54;
          if (*(short *)((int)&DAT_005912dc + iVar24) < 1) {
            *(undefined2 *)((int)&DAT_005912dc + iVar24) = 1;
          }
          piVar11 = DAT_00863b54;
          local_14 = (int)*(short *)(*DAT_00863b54 + 2);
          local_1c = (float)local_14 * (float)_DAT_00575e60;
          *(float *)((int)&DAT_005912f0 + iVar24) = local_1c;
          *(undefined2 *)((int)&DAT_005912e0 + iVar24) = *(undefined2 *)(*piVar11 + 4);
          *(undefined2 *)((int)&DAT_005912de + iVar24) = *(undefined2 *)(*piVar11 + 6);
          if (*(short *)((int)&DAT_005912de + iVar24) < 0) {
            *(undefined2 *)((int)&DAT_005912de + iVar24) = 0;
            *(undefined2 *)((int)&DAT_005912e0 + iVar24) = 0xffff;
          }
          sVar14 = *(short *)((int)&DAT_005912e0 + iVar24);
          if (((sVar14 < 0) || ((6 < sVar14 && (sVar14 < 1000)))) || (0x467 < sVar14)) {
            *(undefined2 *)((int)&DAT_005912e0 + iVar24) = 0xffff;
            *(undefined2 *)((int)&DAT_005912de + iVar24) = 0;
          }
          *(undefined2 *)((int)&DAT_005912e8 + iVar24) = *(undefined2 *)(*piVar10 + 8);
          if (*(short *)((int)&DAT_005912e8 + iVar24) < 0) {
            *(undefined2 *)((int)&DAT_005912e8 + iVar24) = 0;
          }
          *(undefined4 *)((int)&DAT_005912f4 + iVar24) = *(undefined4 *)(*piVar10 + 10);
          uVar27 = *(uint *)((int)&DAT_005912f4 + iVar24);
          iVar21 = (uVar27 >> 8 & 0xff) << 8;
          iVar18 = (uVar27 >> 0x10 & 0xff) << 8;
          local_13c = (ushort)iVar18;
          iVar15 = (uVar27 & 0xff) << 8;
          local_13a._0_2_ = (undefined2)iVar21;
          local_13a = CONCAT22((short)iVar15,(undefined2)local_13a);
          if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
            uVar16 = FUN_004b6960(&local_13c);
            *(undefined4 *)((int)&DAT_005912f4 + iVar24) = uVar16;
          }
          else {
            *(int *)((int)&DAT_005912f4 + iVar24) =
                 (iVar21 >> 0xb) << 5 | (iVar18 >> 0xb) << 10 | iVar15 >> 0xb;
          }
          piVar10 = DAT_00863b54;
          *(undefined2 *)((int)&DAT_005912e6 + iVar24) = *(undefined2 *)(*DAT_00863b54 + 0x12);
          if (*(short *)((int)&DAT_005912e6 + iVar24) < 0) {
            *(undefined2 *)((int)&DAT_005912e6 + iVar24) = 0;
          }
          piVar11 = DAT_00863b54;
          sVar14 = 0;
          local_148 = DAT_00863b54;
          do {
            iVar18 = (int)sVar14;
            (&DAT_005912e2)[iVar19 + iVar18] = *(undefined2 *)(*piVar11 + 0xe + iVar18 * 2);
            sVar22 = (&DAT_005912e2)[iVar19 + iVar18];
            if ((sVar22 < 0x80) || (0x8f < sVar22)) {
              if ((sVar22 < 0) || (0xf < sVar22)) {
                (&DAT_005912e2)[iVar19 + iVar18] = 0xffff;
              }
            }
            else {
              (&DAT_005912e2)[iVar19 + iVar18] = (&DAT_005912e2)[iVar19 + iVar18] + -0x80;
            }
            sVar14 = sVar14 + 1;
          } while (sVar14 < 2);
          *(undefined2 *)((int)&DAT_005912ec + iVar24) = *(undefined2 *)(*piVar10 + 0x14);
          sVar14 = *(short *)((int)&DAT_005912ec + iVar24);
          if ((sVar14 < 0) || (((0x3f < sVar14 && (sVar14 < 1000)) || (0x427 < sVar14)))) {
            *(undefined2 *)((int)&DAT_005912ec + iVar24) = 0xffff;
          }
          *(undefined2 *)((int)&DAT_005912ea + iVar24) = *(undefined2 *)(*piVar10 + 0x16);
          FUN_004d8ba0(DAT_00863b54);
          FUN_004cd100(DAT_00863b54,0x28);
          FUN_004ce370(DAT_00863b54);
          FUN_004ab8d0(0);
        }
        iVar24 = iVar24 + 0x1c;
        iVar19 = iVar19 + 0xe;
        local_134 = (undefined *)((int)local_134 + 1);
      } while ((short)local_134 < 0x10);
      DAT_00863f04 = (int *)FUN_004ce2a0(0x639a6c72,1);
      if (DAT_00863f04 != (int *)0x0) {
        FUN_004d8b80(DAT_00863f04);
        _DAT_00735650 = *(short *)(*DAT_00863f04 + 0x4e) << 8;
        _DAT_0073564e = (undefined2)((*(uint *)(*DAT_00863f04 + 0x4e) >> 8 & 0xff) << 8);
        _DAT_0073564c = (undefined2)((*(uint *)(*DAT_00863f04 + 0x4e) >> 0x10 & 0xff) << 8);
        _DAT_00735656 = *(short *)(*DAT_00863f04 + 0x52) << 8;
        _DAT_00735654 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x52) >> 8 & 0xff) << 8);
        _DAT_00735652 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x52) >> 0x10 & 0xff) << 8);
        _DAT_007d8280 = *(short *)(*DAT_00863f04 + 0x56) << 8;
        _DAT_007d827e = (undefined2)((*(uint *)(*DAT_00863f04 + 0x56) >> 8 & 0xff) << 8);
        _DAT_007d827c = (undefined2)((*(uint *)(*DAT_00863f04 + 0x56) >> 0x10 & 0xff) << 8);
        _DAT_007d8286 = *(short *)(*DAT_00863f04 + 0x5a) << 8;
        _DAT_007d8284 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x5a) >> 8 & 0xff) << 8);
        _DAT_007d8282 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x5a) >> 0x10 & 0xff) << 8);
        _DAT_0085d188 = *(short *)(*DAT_00863f04 + 0x66) << 8;
        _DAT_0085d186 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x66) >> 8 & 0xff) << 8);
        _DAT_0085d184 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x66) >> 0x10 & 0xff) << 8);
        _DAT_0085d18e = *(short *)(*DAT_00863f04 + 0x6a) << 8;
        _DAT_0085d18c = (undefined2)((*(uint *)(*DAT_00863f04 + 0x6a) >> 8 & 0xff) << 8);
        _DAT_0085d18a = (undefined2)((*(uint *)(*DAT_00863f04 + 0x6a) >> 0x10 & 0xff) << 8);
        _DAT_0085d194 = *(short *)(*DAT_00863f04 + 0x6e) << 8;
        _DAT_0085d192 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x6e) >> 8 & 0xff) << 8);
        _DAT_0085d190 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x6e) >> 0x10 & 0xff) << 8);
        DAT_007d8354 = *(short *)*DAT_00863f04 << 8;
        DAT_007d8352 = (undefined2)((*(uint *)*DAT_00863f04 >> 8 & 0xff) << 8);
        _DAT_007d8350 = (undefined2)((*(uint *)*DAT_00863f04 >> 0x10 & 0xff) << 8);
        DAT_007d835a = *(short *)(*DAT_00863f04 + 4) << 8;
        DAT_007d8358 = (undefined2)((*(uint *)(*DAT_00863f04 + 4) >> 8 & 0xff) << 8);
        _DAT_007d8356 = (undefined2)((*(uint *)(*DAT_00863f04 + 4) >> 0x10 & 0xff) << 8);
        DAT_007d8360 = *(short *)(*DAT_00863f04 + 8) << 8;
        DAT_007d835e = (undefined2)((*(uint *)(*DAT_00863f04 + 8) >> 8 & 0xff) << 8);
        _DAT_007d835c = (undefined2)((*(uint *)(*DAT_00863f04 + 8) >> 0x10 & 0xff) << 8);
        DAT_007d24cc = *(undefined2 *)(*DAT_00863f04 + 0x72);
        DAT_007d24ce = *(undefined2 *)(*DAT_00863f04 + 0x74);
        _DAT_007d24d0 = *(undefined2 *)(*DAT_00863f04 + 0x76);
        _DAT_007d24d2 = *(undefined2 *)(*DAT_00863f04 + 0x78);
        _DAT_007d24d4 = *(undefined2 *)(*DAT_00863f04 + 0x7a);
        _DAT_007d24d6 = *(undefined2 *)(*DAT_00863f04 + 0x7c);
        _DAT_007d24d8 = *(undefined2 *)(*DAT_00863f04 + 0x7e);
        _DAT_007d24da = *(undefined2 *)(*DAT_00863f04 + 0x80);
        _DAT_007d24dc = *(undefined2 *)(*DAT_00863f04 + 0x82);
        _DAT_007d24de = *(undefined2 *)(*DAT_00863f04 + 0x84);
        _DAT_007d24e0 = *(undefined2 *)(*DAT_00863f04 + 0x86);
        _DAT_007d24e2 = *(undefined2 *)(*DAT_00863f04 + 0x88);
        _DAT_0073565c = *(short *)(*DAT_00863f04 + 0x8a) << 8;
        _DAT_0073565a = (undefined2)((*(uint *)(*DAT_00863f04 + 0x8a) >> 8 & 0xff) << 8);
        _DAT_00735658 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x8a) >> 0x10 & 0xff) << 8);
        _DAT_00735662 = *(short *)(*DAT_00863f04 + 0x9a) << 8;
        _DAT_00735660 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x9a) >> 8 & 0xff) << 8);
        _DAT_0073565e = (undefined2)((*(uint *)(*DAT_00863f04 + 0x9a) >> 0x10 & 0xff) << 8);
        _DAT_00735668 = *(short *)(*DAT_00863f04 + 0x8e) << 8;
        _DAT_00735666 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x8e) >> 8 & 0xff) << 8);
        _DAT_00735664 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x8e) >> 0x10 & 0xff) << 8);
        _DAT_0073566e = *(short *)(*DAT_00863f04 + 0x92) << 8;
        _DAT_0073566c = (undefined2)((*(uint *)(*DAT_00863f04 + 0x92) >> 8 & 0xff) << 8);
        _DAT_0073566a = (undefined2)((*(uint *)(*DAT_00863f04 + 0x92) >> 0x10 & 0xff) << 8);
        _DAT_00735674 = *(short *)(*DAT_00863f04 + 0x96) << 8;
        _DAT_00735672 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x96) >> 8 & 0xff) << 8);
        _DAT_00735670 = (undefined2)((*(uint *)(*DAT_00863f04 + 0x96) >> 0x10 & 0xff) << 8);
        DAT_0085d131 = *(undefined2 *)(*DAT_00863f04 + 0x5e);
        DAT_0085d133 = *(undefined2 *)(*DAT_00863f04 + 0x60);
        DAT_0085d135 = *(undefined2 *)(*DAT_00863f04 + 0x62);
        DAT_0085d137 = *(undefined2 *)(*DAT_00863f04 + 100);
        FUN_004d6010(local_128,*DAT_00863f04 + 0xc);
        FUN_0046d380(local_128);
        FUN_004bc6e0(local_128,&DAT_00735680);
        DAT_00735682 = *(undefined2 *)(*DAT_00863f04 + 0x4c);
        FUN_004d6010(local_128,*DAT_00863f04 + 0x9e);
        FUN_0046d380(local_128);
        FUN_004bc6e0(local_128,&DAT_0073567c);
        DAT_0073567e = *(undefined2 *)(*DAT_00863f04 + 0xde);
        _DAT_007d2524 = *(undefined2 *)(*DAT_00863f04 + 0xe0);
        _DAT_007d2526 = *(undefined2 *)(*DAT_00863f04 + 0xe2);
        _DAT_007d2528 = *(undefined2 *)(*DAT_00863f04 + 0xe4);
        _DAT_007d252a = *(undefined2 *)(*DAT_00863f04 + 0xe6);
        _DAT_007d2538 = *(undefined2 *)(*DAT_00863f04 + 0xe8);
        _DAT_007d253a = *(undefined2 *)(*DAT_00863f04 + 0xea);
        _DAT_007d253c = *(undefined2 *)(*DAT_00863f04 + 0xec);
        _DAT_007d253e = *(undefined2 *)(*DAT_00863f04 + 0xee);
        _DAT_007d2540 = *(undefined2 *)(*DAT_00863f04 + 0xf0);
        _DAT_007d2542 = *(undefined2 *)(*DAT_00863f04 + 0xf2);
        FUN_004cd100(DAT_00863f04,0xf4);
        FUN_004d8ba0(DAT_00863f04);
        FUN_004ce370(DAT_00863f04);
        FUN_004ab8d0(0);
      }
      iVar19 = FUN_004ce470(0x6c333374);
      if (0 < iVar19) {
        DAT_007354a4 = 1;
      }
      return;
    }
  } while( true );
}

