/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0047d600
 * Entry: 0047d600
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_0047d600(void)

{
  bool bVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  uint uVar8;
  char acStack_81c [514];
  char local_61a;
  char local_619;
  int local_618;
  short asStack_614 [512];
  int local_214;
  undefined1 local_210 [256];
  char local_110 [256];
  
  for (uVar8 = DAT_007356d8 ^ DAT_007356dc; uVar8 != 0; uVar8 = uVar8 & uVar8 - 1) {
  }
  FUN_004cd140(&DAT_007d169c,0x1fa4);
  if (DAT_007d169c == '\0') {
    DAT_007d169c = DAT_0056cc10;
    FUN_004cd1a0(&DAT_007d169c,0x7d2,0xbe);
  }
  else {
    FUN_0046d250(&DAT_007d169c);
  }
  sVar7 = 0;
  sVar3 = 0;
  sVar6 = 0;
  DAT_007d0e9c = DAT_0056cc10;
  iVar4 = 0;
  do {
    if (((*(char *)(DAT_0059149c + 0x20e + iVar4) != '\0') &&
        (1 < *(short *)(DAT_0059149c + 0xc + iVar4))) &&
       ((sVar7 = sVar7 + 1, *(short *)(DAT_005912a0 + 0x6c) == *(short *)(DAT_0059149c + 2 + iVar4)
        || (*(short *)(DAT_0059149c + iVar4) == -2)))) {
      sVar3 = sVar3 + 1;
    }
    sVar6 = sVar6 + 1;
    iVar4 = iVar4 + 0x210;
  } while (sVar6 < 0x100);
  if (0 < sVar7) {
    if (sVar3 < 1) {
      do {
        do {
          sVar3 = FUN_004683b0(0x100);
          iVar4 = sVar3 * 0x210;
        } while (*(char *)(DAT_0059149c + 0x20e + iVar4) == '\0');
      } while (*(short *)(DAT_0059149c + 0xc + iVar4) < 2);
    }
    else {
      do {
        do {
          sVar3 = FUN_004683b0(0x100);
          iVar4 = sVar3 * 0x210;
        } while (*(char *)(DAT_0059149c + 0x20e + iVar4) == '\0');
      } while ((*(short *)(DAT_0059149c + 0xc + iVar4) < 2) ||
              ((*(short *)(DAT_005912a0 + 0x6c) != *(short *)(DAT_0059149c + 2 + iVar4) &&
               (*(short *)(DAT_0059149c + iVar4) != -2))));
    }
    FUN_0046eeb0(local_110,&DAT_0056cc14);
    if ((*(short *)(iVar4 + 2 + DAT_0059149c) != -1) &&
       (*(char *)(iVar4 + 0x10d + DAT_0059149c) != '\0')) {
      local_110[0] = DAT_0056cc10;
      FUN_004cd1a0(local_110,0x7d2,0xbe);
      FUN_004d6070(local_110,&DAT_0056cc18);
      FUN_0046eeb0(local_210,DAT_0059149c + iVar4 + 0x10d);
      FUN_0046d250(local_210);
      FUN_004d6070(local_110,local_210);
      FUN_004d6070(local_110,&DAT_0056cc18);
      FUN_004cd1a0(local_110,0x7d2,0xc0);
      FUN_004d6070(local_110,&DAT_0056cc18);
      if (*(short *)(iVar4 + 6 + DAT_0059149c) < 1) {
        FUN_004cd1a0(local_110,0x7d2,0xc2);
      }
      else {
        FUN_004cd1a0(local_110,0x7d2,0xc1);
      }
      FUN_004d6070(local_110,&DAT_0056cc18);
      FUN_004cd1a0(local_110,0x7d2,0xb5);
      FUN_004d6070(local_110,&DAT_0056cc18);
      FUN_0046eeb0(local_210,&DAT_0069d2cc + *(short *)(iVar4 + 4 + DAT_0059149c) * 0x100);
      FUN_0046d250(local_210);
      FUN_004d6070(local_110,local_210);
      FUN_004d6070(local_110,&DAT_0056cc18);
      FUN_004cd1a0(local_110,0x7d2,0x3c);
      FUN_004d6070(local_110,&DAT_0056cc18);
      FUN_0046eeb0(local_210,*(short *)(iVar4 + 2 + DAT_0059149c) * 0x498 + DAT_005912a8 + 0x48);
      FUN_0046d250(local_210);
      FUN_004d6070(local_110,local_210);
      FUN_004d6070(local_110,&DAT_0056cc1c);
      FUN_004d6010(&DAT_007d0e9c,local_110);
    }
  }
  local_619 = '\0';
  local_61a = '\0';
  local_618 = 0;
  local_214 = 0;
  iVar4 = 0;
  do {
    iVar5 = (int)(short)local_618;
    asStack_614[iVar5] = -2;
    acStack_81c[iVar5] = '\0';
    if (((*(char *)(DAT_005914c0 + local_214) != '\0') &&
        (*(char *)(DAT_005914c0 + 1 + local_214) != '\0')) &&
       (*(short *)(DAT_005914c0 + 0x28 + local_214) < 1)) {
      sVar3 = 0;
      do {
        sVar6 = *(short *)(iVar4 * 2 + DAT_005914c0 + 0x2a + sVar3 * 2);
        if (((sVar6 != -1) &&
            (cVar2 = FUN_0046bc90((int)sVar6,
                                  (int)*(short *)(DAT_005912a8 + 10 +
                                                 *(short *)(DAT_005912a0 + 0x6c) * 0x498)),
            cVar2 != '\0')) &&
           (asStack_614[iVar5] = *(short *)(iVar4 * 2 + DAT_005914c0 + 0x32 + sVar3 * 2),
           0 < asStack_614[iVar5])) {
          local_619 = '\x01';
        }
        sVar3 = sVar3 + 1;
      } while (sVar3 < 4);
      if ((asStack_614[iVar5] < -1) && (0 < *(short *)(DAT_005914c0 + 0x3a + local_214))) {
        acStack_81c[iVar5] = '\x01';
        local_61a = '\x01';
      }
    }
    local_214 = local_214 + 0x350;
    iVar4 = iVar4 + 0x1a8;
    local_618 = local_618 + 1;
    iVar5 = local_618;
    bVar1 = (short)local_618 < 0x200;
    local_618 = iVar5;
  } while (bVar1);
  if ((local_619 != '\0') || (local_61a != '\0')) {
    if (local_619 == '\0') {
      do {
        sVar3 = FUN_004683b0(0x200);
      } while (acStack_81c[sVar3] == '\0');
      sVar3 = *(short *)(DAT_005914c0 + 0x3a + sVar3 * 0x350);
    }
    else {
      do {
        sVar3 = FUN_004683b0(0x200);
        sVar3 = (short)*(undefined4 *)(asStack_614 + sVar3);
      } while (sVar3 < 1);
    }
    FUN_004cd140(&DAT_007d0e9c,(int)sVar3);
    FUN_0046d250(&DAT_007d0e9c);
  }
  iVar4 = FUN_004eedb0(&DAT_007d0e9c);
  if (iVar4 == 0) {
    FUN_004cd140(&DAT_007d0e9c,0x1fa5);
    if (DAT_007d0e9c == '\0') {
      FUN_004d6010(&DAT_007d0e9c,&DAT_0056cc10);
      FUN_004cd1a0(&DAT_007d0e9c,0x7d2,0xbf);
    }
    else {
      FUN_0046d250(&DAT_007d0e9c);
    }
  }
  return;
}

