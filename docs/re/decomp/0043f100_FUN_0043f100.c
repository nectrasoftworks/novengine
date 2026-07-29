/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_0043f100
 * Entry: 0043f100
 * DO NOT paste into novengine — clean-room reference only.
 */


uint FUN_0043f100(short param_1)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  char cVar4;
  short sVar5;
  uint in_EAX;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  int iVar11;
  undefined2 auStackY_107e4 [32750];
  undefined1 auStack_7e4 [2];
  undefined1 auStack_7e2 [2];
  undefined1 auStack_7e0 [2];
  undefined1 auStack_7de [2];
  undefined1 auStack_7dc [2];
  undefined1 auStack_7da [2];
  undefined1 auStack_7d8 [2];
  undefined4 auStack_7d6 [496];
  int local_14;
  
  sVar5 = 0;
  iVar11 = 0;
  do {
    sVar2 = sVar5;
    if (*(char *)(DAT_005914b8 + iVar11) == '\0') break;
    sVar5 = sVar5 + 1;
    iVar11 = iVar11 + 0x14;
    sVar2 = -1;
  } while (sVar5 < 0x10);
  if (sVar2 == -1) {
    return in_EAX & 0xffffff00;
  }
  iVar11 = (int)param_1;
  iVar9 = iVar11 * 0x20;
  if (0 < *(short *)(&DAT_00776b0a + iVar9)) {
    sVar5 = FUN_0046a730();
    if (sVar5 < *(short *)(&DAT_00776b0a + iVar9)) {
      DAT_00731b0c = DAT_0056bd88;
      FUN_004cd1a0(&DAT_00731b0c,0x7d2,0x163);
      uVar6 = FUN_004982a0(0,0,0);
      return uVar6 & 0xffffff00;
    }
    sVar5 = FUN_0046a7c0();
    if (sVar5 < *(short *)(&DAT_00776b0a + iVar9)) {
      DAT_00731b0c = DAT_0056bd88;
      FUN_004cd1a0(&DAT_00731b0c,0x7d2,0x164);
      uVar6 = FUN_004982a0(0,0,0);
      return uVar6 & 0xffffff00;
    }
  }
  iVar8 = (int)sVar2;
  iVar9 = iVar8 * 0x14;
  *(undefined1 *)(DAT_005914b8 + iVar9) = 1;
  *(undefined1 *)(iVar9 + 3 + DAT_005914b8) = 0;
  *(undefined1 *)(iVar9 + 1 + DAT_005914b8) = 0;
  *(undefined1 *)(iVar9 + 2 + DAT_005914b8) = 0;
  local_14 = iVar8 * 0x8e6;
  *(undefined2 *)(local_14 + 0x26 + DAT_005914b4) = 0;
  *(undefined2 *)(local_14 + 0x2e + DAT_005914b4) = 0;
  *(undefined2 *)(local_14 + 0x2c + DAT_005914b4) = 0;
  *(undefined2 *)(local_14 + 0x28 + DAT_005914b4) = 0;
  *(undefined2 *)(local_14 + 0x2a + DAT_005914b4) = 0;
  FUN_004d6030(DAT_005914b4 + local_14 + 0x7e6,&DAT_007356e8 + iVar11 * 0x100,0x7f);
  FUN_0043f8c0((int)param_1,(int)sVar2);
  *(short *)(local_14 + 0x4d + DAT_005914b4) = param_1;
  sVar5 = *(short *)(local_14 + 0x45 + DAT_005914b4);
  if (0 < sVar5) {
    FUN_0043f080(DAT_005914b8 + iVar9 + 6,(int)sVar5);
  }
  iVar8 = iVar8 * 0x8e6;
  *(undefined2 *)(iVar9 + 4 + DAT_005914b8) = *(undefined2 *)(iVar8 + 0x55 + DAT_005914b4);
  FUN_00470220("beginning mission",DAT_005914b4 + iVar8 + 0x7e6,1,
               (int)(short)(*(short *)(iVar8 + 0x4d + DAT_005914b4) + 0x80),
               DAT_005914b4 + iVar8 + 0x1ec);
  FUN_00448050(DAT_005914b4 + iVar8 + 0x1ec,(int)sVar2);
  iVar7 = *(int *)(iVar8 + 0x22 + DAT_005914b4);
  if (iVar7 < -50000) {
    *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - (-50000 - iVar7);
    if (*(int *)(DAT_005912a0 + 0xa0) < 0) {
      *(undefined4 *)(DAT_005912a0 + 0xa0) = 0;
    }
    DAT_00596d22 = 1;
  }
  if (DAT_00774ae4 != 0) {
    FUN_004d1890(DAT_00774ae4,0);
  }
  if (*(short *)(local_14 + 0x35 + DAT_005914b4) != -1) {
    FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
    FUN_004c6d50(&DAT_00774af4,(int)*(short *)(local_14 + 0x35 + DAT_005914b4));
    FUN_004444f0(0,(int)sVar2);
    FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
    if (DAT_00774ae4 != 0) {
      FUN_004d1890(DAT_00774ae4,0);
    }
    DAT_007dcf88 = 0xffff;
    DAT_007dc745 = 1;
    if ((*(ushort *)(local_14 + 0x55 + DAT_005914b4) & 0x100) != 0) {
      if (*(short *)(DAT_005914b4 + local_14) == -1) {
        sVar5 = *(short *)(local_14 + 4 + DAT_005914b4);
        if (sVar5 != -1) {
          DAT_007dcf88 = *(undefined2 *)(DAT_005912a8 + 0x14 + sVar5 * 0x498);
        }
      }
      else {
        DAT_007dcf88 = *(undefined2 *)
                        (DAT_005912a8 + 0x14 + *(short *)(DAT_005914b4 + local_14) * 0x498);
      }
    }
    if ((DAT_007d2b78 != 0) && (DAT_00773eea == '\0')) {
      FUN_00492c40();
    }
    FUN_004982a0(1,0,1);
    DAT_007dcf88 = 0xffff;
  }
  iVar7 = DAT_005914b4;
  if ((*(short *)(local_14 + 0x16 + DAT_005914b4) == 0) &&
     (*(undefined1 *)(iVar8 + 0x33 + DAT_005914b4) = 1, *(short *)(iVar8 + 0x39 + iVar7) != -1)) {
    FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
    FUN_004c6d50(&DAT_00774af4,(int)*(short *)(local_14 + 0x39 + DAT_005914b4));
    FUN_004444f0(0,(int)sVar2);
    FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
    FUN_004982a0(0,0,1);
    FUN_0046a870();
  }
  if (((*(short *)(DAT_005912a0 + 0x6c) == *(short *)(DAT_005914b4 + local_14)) &&
      (DAT_00774ae4 != 0)) || (*(short *)(DAT_005914b4 + local_14) == -1)) {
    *(undefined1 *)(iVar9 + 1 + DAT_005914b8) = 1;
  }
  uVar3 = DAT_00774308;
  if ((DAT_00773eea == '\0') && (DAT_00774ae4 != 0)) {
    DAT_00774308 = 0;
    do {
      sVar10 = 0;
      sVar5 = 0;
      do {
        iVar8 = (int)sVar5;
        sVar5 = sVar5 + 8;
        *(undefined2 *)(auStack_7e4 + iVar8 * 2) = 0xffff;
        *(undefined2 *)(auStack_7e4 + iVar8 * 2 + 2) = 0xffff;
        *(undefined2 *)(auStack_7e0 + iVar8 * 2) = 0xffff;
        *(undefined2 *)(auStack_7e0 + iVar8 * 2 + 2) = 0xffff;
        *(undefined2 *)(auStack_7dc + iVar8 * 2) = 0xffff;
        *(undefined2 *)(auStack_7dc + iVar8 * 2 + 2) = 0xffff;
        *(undefined2 *)(auStack_7d8 + iVar8 * 2) = 0xffff;
        *(undefined2 *)(auStack_7d8 + iVar8 * 2 + 2) = 0xffff;
      } while (sVar5 < 1000);
      sVar5 = 0;
      do {
        sVar1 = (&DAT_00598414)[DAT_00774308 * 1000 + (int)sVar5];
        if ((param_1 != sVar1) && (sVar1 != -1)) {
          cVar4 = FUN_00441b40((int)sVar1,1);
          if (cVar4 == '\0') {
            FUN_00470120("suppressing previously available mission ");
            FUN_004701f0((short)(&DAT_00598414)[DAT_00774308 * 1000 + (int)sVar5] + 0x80);
            FUN_00470120(&DAT_0056bdd0);
          }
          else {
            iVar8 = (int)sVar10;
            sVar10 = sVar10 + 1;
            *(undefined2 *)(auStack_7e4 + iVar8 * 2) =
                 (&DAT_00598414)[DAT_00774308 * 1000 + (int)sVar5];
          }
        }
        sVar5 = sVar5 + 1;
      } while (sVar5 < 1000);
      iVar8 = (int)DAT_00774308;
      sVar5 = 0;
      do {
        iVar7 = (int)sVar5;
        (&DAT_00598414)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7e4 + iVar7 * 2);
        (&DAT_00598416)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7e4 + iVar7 * 2 + 2);
        (&DAT_00598418)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7e0 + iVar7 * 2);
        (&DAT_0059841a)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7e0 + iVar7 * 2 + 2);
        (&DAT_0059841c)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7dc + iVar7 * 2);
        (&DAT_0059841e)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7dc + iVar7 * 2 + 2);
        (&DAT_00598420)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7d8 + iVar7 * 2);
        sVar5 = sVar5 + 8;
        (&DAT_00598422)[iVar8 * 1000 + iVar7] = (short)*(undefined4 *)(auStack_7d8 + iVar7 * 2 + 2);
      } while (sVar5 < 1000);
      DAT_00774308 = DAT_00774308 + 1;
    } while (DAT_00774308 < 2);
  }
  DAT_00774308 = uVar3;
  if (((((DAT_007354a9 != '\0') && (DAT_00773eea == '\0')) &&
       ((*(ushort *)(local_14 + 0x55 + DAT_005914b4) & 1) != 0)) &&
      ((*(char *)(iVar9 + 1 + DAT_005914b8) != '\0' &&
       (*(short *)(local_14 + 6 + DAT_005914b4) == 0)))) &&
     (*(short *)(local_14 + 4 + DAT_005914b4) == -1)) {
    FUN_00447d90((int)sVar2);
  }
  (&DAT_00734c20)[iVar11] = 0;
  return CONCAT31((int3)(char)((ushort)param_1 >> 8),1);
}

