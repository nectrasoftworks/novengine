/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_00440aa0
 * Entry: 00440aa0
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_00440aa0(short param_1,char param_2)

{
  int iVar1;
  short sVar2;
  
  sVar2 = 1;
  iVar1 = 0xc948;
  do {
    if ((*(char *)(DAT_005912a0 + 0xb8 + iVar1) != '\0') &&
       (param_1 == *(short *)(DAT_005912a0 + 0xc8d2 + iVar1))) {
      *(undefined2 *)(DAT_005912a0 + 0xc8d2 + iVar1) = 0xffff;
      if (*(short *)(DAT_005912a0 + 0x9a + iVar1) != -1) {
        *(undefined2 *)(DAT_005912a0 + 0x88 + iVar1) =
             *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(DAT_005912a0 + 0x76 + iVar1) * 0xabc);
        *(undefined2 *)(DAT_005912a0 + 0x9a + iVar1) = 0xffff;
        FUN_00410670(DAT_005912a0 + iVar1);
      }
      if (DAT_007d2b78 != 0) {
        *(undefined1 *)(DAT_005912a0 + 0xb8 + iVar1) = 0;
      }
    }
    sVar2 = sVar2 + 1;
    iVar1 = iVar1 + 0xc948;
  } while (sVar2 < 0x40);
  if (param_2 != '\0') {
    iVar1 = param_1 * 0x8e6;
    FUN_00470220("aborting mission",DAT_005914b4 + iVar1 + 0x7e6,1,
                 (int)(short)(*(short *)(iVar1 + 0x4d + DAT_005914b4) + 0x80),
                 DAT_005914b4 + iVar1 + 0x5e8);
    FUN_00448050(DAT_005914b4 + iVar1 + 0x5e8,(int)param_1);
  }
  *(undefined1 *)(DAT_005914b4 + 0x33 + param_1 * 0x8e6) = 0;
  *(undefined1 *)(DAT_005914b8 + param_1 * 0x14) = 0;
  DAT_00734c1e = 0xffff;
  return;
}

