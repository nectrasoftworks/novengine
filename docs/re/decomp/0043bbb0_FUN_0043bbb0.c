/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0043bbb0
 * Entry: 0043bbb0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_0043bbb0(void)

{
  short sVar1;
  short sVar2;
  undefined2 *puVar3;
  int iVar4;
  short sVar5;
  char cVar6;
  int *piVar7;
  int iVar8;
  short sVar9;
  int iVar10;
  undefined2 *puVar11;
  undefined1 local_126 [2];
  undefined1 local_124 [4];
  undefined4 local_120;
  undefined *local_11c;
  int local_118;
  undefined1 local_114 [256];
  undefined2 *local_14;
  
  DAT_00734c1e = 0xffff;
  DAT_00773eea = 0;
  DAT_0077430e = 0xffff;
  DAT_00774ae4 = 0;
  DAT_007dcf88 = 0xffff;
  DAT_007dc745 = 1;
  DAT_00773ee8 = FUN_004cd0b0(0xf);
  DAT_00776b00 = 0xffff;
  cVar6 = FUN_004cd0b0(1);
  if (cVar6 != '\0') {
    return;
  }
  cVar6 = FUN_004cd0b0(9);
  if (cVar6 == '\0') {
    sVar9 = 0;
    iVar8 = 0;
    do {
      *(undefined1 *)(DAT_005914b8 + iVar8) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar8) = 0;
      iVar4 = (short)(sVar9 + 1) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
      iVar4 = (short)(sVar9 + 2) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
      iVar4 = (short)(sVar9 + 3) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
      iVar4 = (short)(sVar9 + 4) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
      iVar4 = (short)(sVar9 + 5) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
      iVar4 = (short)(sVar9 + 6) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
      iVar4 = (short)(sVar9 + 7) * 0x14;
      *(undefined1 *)(DAT_005914b8 + iVar4) = 0;
      sVar9 = sVar9 + 8;
      iVar8 = iVar8 + 0xa0;
      *(undefined1 *)(DAT_005914b8 + 3 + iVar4) = 0;
    } while (sVar9 < 0x10);
    sVar9 = 0;
    do {
      *(undefined1 *)(DAT_005914cc + sVar9) = 0;
      *(undefined1 *)(DAT_005914cc + (short)(sVar9 + 1)) = 0;
      *(undefined1 *)(DAT_005914cc + (short)(sVar9 + 2)) = 0;
      *(undefined1 *)(DAT_005914cc + (short)(sVar9 + 3)) = 0;
      *(undefined1 *)(DAT_005914cc + (short)(sVar9 + 4)) = 0;
      *(undefined1 *)(DAT_005914cc + (short)(sVar9 + 5)) = 0;
      sVar5 = sVar9 + 7;
      *(undefined1 *)(DAT_005914cc + (short)(sVar9 + 6)) = 0;
      sVar9 = sVar9 + 8;
      *(undefined1 *)(DAT_005914cc + sVar5) = 0;
    } while (sVar9 < 10000);
    sVar9 = 0;
    iVar8 = 0;
    puVar11 = &DAT_0077f62c;
    do {
      *(undefined2 *)((int)&DAT_0077f62c + iVar8) = 0x8300;
      *(undefined2 *)((int)&DAT_0077f63c + iVar8) = 0xffff;
      *(undefined2 *)((int)&DAT_0077f63e + iVar8) = 0xffff;
      *(undefined2 *)((int)&DAT_0077f634 + iVar8) = 0;
      *(undefined2 *)((int)&DAT_0077f62e + iVar8) = 0xffff;
      *(undefined2 *)((int)&DAT_0077f63a + iVar8) = 0xffff;
      *(undefined2 *)((int)&DAT_0077f638 + iVar8) = 0xffff;
      *(undefined2 *)((int)&DAT_0077f636 + iVar8) = 0xffff;
      *(undefined4 *)((int)&DAT_0077f748 + iVar8) = 0;
      *(undefined4 *)((int)&DAT_0077f74c + iVar8) = 0;
      *(undefined4 *)((int)&DAT_0077f750 + iVar8) = 0;
      *(undefined2 *)((int)&DAT_0077f754 + iVar8) = 0;
      puVar3 = puVar11 + 0xe;
      sVar9 = sVar9 + 1;
      iVar8 = iVar8 + 300;
      puVar11 = puVar11 + 0x96;
      *(undefined1 *)puVar3 = DAT_0056bd88;
    } while (sVar9 < 1000);
  }
  local_118 = 0;
  local_120 = FUN_004ce470(0x6d95736e);
  sVar9 = 0;
  iVar8 = 0;
  local_14 = &DAT_0077f62c;
  local_11c = &DAT_007356e8;
  do {
    iVar10 = (int)sVar9;
    iVar4 = iVar10 + 0x80;
    DAT_0077efb8 = (int *)0x0;
    piVar7 = (int *)FUN_004ce250(0x6d95736e,(int)(short)iVar4);
    DAT_0077efb8 = piVar7;
    if (piVar7 != (int *)0x0) {
      local_118 = local_118 + 1;
      *(undefined2 *)((int)&DAT_0077f62c + iVar8) = *(undefined2 *)*piVar7;
      *(undefined2 *)((int)&DAT_0077f62e + iVar8) = *(undefined2 *)(*piVar7 + 4);
      *(undefined2 *)((int)&DAT_0077f630 + iVar8) = *(undefined2 *)(*piVar7 + 6);
      *(undefined2 *)((int)&DAT_0077f632 + iVar8) = *(undefined2 *)(*piVar7 + 8);
      *(undefined2 *)((int)&DAT_0077f634 + iVar8) = *(undefined2 *)(*piVar7 + 10);
      *(undefined2 *)((int)&DAT_0077f636 + iVar8) = *(undefined2 *)(*piVar7 + 0x12);
      *(undefined2 *)((int)&DAT_0077f638 + iVar8) = *(undefined2 *)(*piVar7 + 0x10);
      *(undefined2 *)((int)&DAT_0077f63c + iVar8) = *(undefined2 *)(*piVar7 + 0xc);
      *(undefined2 *)((int)&DAT_0077f63e + iVar8) = *(undefined2 *)(*piVar7 + 0xe);
      *(undefined2 *)((int)&DAT_0077f640 + iVar8) = *(undefined2 *)(*piVar7 + 0x40);
      *(undefined2 *)((int)&DAT_0077f644 + iVar8) = *(undefined2 *)(*piVar7 + 0x50);
      *(undefined2 *)((int)&DAT_0077f646 + iVar8) = *(undefined2 *)(*piVar7 + 0x52);
      *(undefined2 *)((int)&DAT_0077f63a + iVar8) = *(undefined2 *)(*piVar7 + 0x5a);
      *(undefined4 *)((int)&DAT_0077f748 + iVar8) = *(undefined4 *)(*piVar7 + 0x656);
      *(undefined4 *)((int)&DAT_0077f74c + iVar8) = *(undefined4 *)(*piVar7 + 0x65a);
      *(undefined4 *)((int)&DAT_0077f750 + iVar8) = *(undefined4 *)(*piVar7 + 0x1c);
      *(undefined2 *)((int)&DAT_0077f754 + iVar8) = *(undefined2 *)(*piVar7 + 0x7a0);
      if (*(short *)((int)&DAT_0077f62c + iVar8) < -1) {
        FUN_00470120("warning: mission ");
        FUN_004701f0(iVar4);
        FUN_00470120(" has invalid AvailStel value\n");
        *(undefined2 *)((int)&DAT_0077f62c + iVar8) = 0xffff;
      }
      sVar5 = *(short *)(*DAT_0077efb8 + 0x24);
      if ((sVar5 < 0x80) || (0x27f < sVar5)) {
        if (0 < *(short *)(*DAT_0077efb8 + 0x20)) {
          FUN_00470120("warning: mission ");
          FUN_004701f0(iVar4);
          FUN_00470120(&DAT_0056bda0);
          FUN_004701f0((int)*(short *)(*DAT_0077efb8 + 0x24));
          FUN_00470120(&DAT_0056bdd0);
        }
      }
      else if (*(char *)(DAT_005912cc + 0x48 + (sVar5 + -0x80) * 0x4a) == '\0') {
        FUN_00470120("warning: mission ");
        FUN_004701f0(iVar4);
        FUN_00470120(&DAT_0056bda0);
        FUN_004701f0((int)*(short *)(*DAT_0077efb8 + 0x24));
        FUN_00470120(&DAT_0056bdd0);
      }
      sVar5 = *(short *)(*DAT_0077efb8 + 0x4a);
      if ((sVar5 < 0x80) || (0x27f < sVar5)) {
        if (0 < *(short *)(*DAT_0077efb8 + 0x48)) {
          FUN_00470120("warning: mission ");
          FUN_004701f0(iVar4);
          FUN_00470120(&DAT_0056bda0);
          FUN_004701f0((int)*(short *)(*DAT_0077efb8 + 0x4a));
          FUN_00470120(&DAT_0056bdd0);
        }
      }
      else if (*(char *)(DAT_005912cc + 0x48 + (sVar5 + -0x80) * 0x4a) == '\0') {
        FUN_00470120("warning: mission ");
        FUN_004701f0(iVar4);
        FUN_00470120(&DAT_0056bda0);
        FUN_004701f0((int)*(short *)(*DAT_0077efb8 + 0x4a));
        FUN_00470120(&DAT_0056bdd0);
      }
      sVar5 = *(short *)(*DAT_0077efb8 + 0xc);
      if (((0x7f < sVar5) && (sVar5 < 0x880)) &&
         (*(char *)(DAT_005912a8 + 0x45 + (sVar5 + -0x80) * 0x498) == '\0')) {
        FUN_00470120("warning: mission ");
        FUN_004701f0(iVar4);
        FUN_00470120(&DAT_0056bdd4);
        FUN_004701f0((int)*(short *)(*DAT_0077efb8 + 0xc));
        FUN_00470120(&DAT_0056bdd0);
      }
      sVar5 = *(short *)(*DAT_0077efb8 + 0xe);
      if (((0x7f < sVar5) && (sVar5 < 0x880)) &&
         (*(char *)(DAT_005912a8 + 0x45 + (sVar5 + -0x80) * 0x498) == '\0')) {
        FUN_00470120("warning: mission ");
        FUN_004701f0(iVar4);
        FUN_00470120(&DAT_0056bdd4);
        FUN_004701f0((int)*(short *)(*DAT_0077efb8 + 0xe));
        FUN_00470120(&DAT_0056bdd0);
      }
      FUN_004d6010(local_14 + 0xe,*DAT_0077efb8 + 0x5c);
      FUN_004cd100(DAT_0077efb8,0x7b2);
      if (*(short *)((int)&DAT_0077f62e + iVar8) < 0) {
        *(undefined2 *)((int)&DAT_0077f62e + iVar8) = 0;
      }
      FUN_004ce480(DAT_0077efb8,local_126,local_124,local_114);
      FUN_004cd230(local_114);
      FUN_004d6030(local_11c,local_114,0xfa);
      FUN_004ce370(DAT_0077efb8);
      if (iVar10 == (iVar10 / 5) * 5) {
        FUN_00497500(10);
      }
    }
    if ((short)local_120 <= (short)local_118) break;
    sVar9 = sVar9 + 1;
    iVar8 = iVar8 + 300;
    local_14 = local_14 + 0x96;
    local_11c = local_11c + 0x100;
  } while (sVar9 < 1000);
  sVar9 = 0;
  do {
    (&DAT_00773eed)[sVar9] = 0;
    (&DAT_00773eed)[(short)(sVar9 + 1)] = 0;
    sVar5 = sVar9 + 5;
    sVar1 = sVar9 + 6;
    sVar2 = sVar9 + 7;
    (&DAT_00773eed)[(short)(sVar9 + 2)] = 0;
    (&DAT_00773eed)[(short)(sVar9 + 3)] = 0;
    (&DAT_00773eed)[(short)(sVar9 + 4)] = 0;
    sVar9 = sVar9 + 8;
    (&DAT_00773eed)[sVar5] = 0;
    (&DAT_00773eed)[sVar1] = 0;
    (&DAT_00773eed)[sVar2] = 0;
  } while (sVar9 < 1000);
  DAT_00774ae2 = 0xffff;
  return;
}

