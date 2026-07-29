/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_00447d90
 * Entry: 00447d90
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00447d90(short param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = param_1 * 0x8e6;
  FUN_00470220("auto-aborting mission",DAT_005914b4 + iVar2 + 0x7e6,1,
               (int)(short)(*(short *)(iVar2 + 0x4d + DAT_005914b4) + 0x80),
               DAT_005914b4 + iVar2 + 0x5e8);
  FUN_00448050(DAT_005914b4 + iVar2 + 0x5e8,(int)param_1);
  if (0 < *(short *)(iVar2 + 0x20 + DAT_005914b4)) {
    FUN_004701b0(&DAT_00735458);
    FUN_00470120(": incrementing date ");
    iVar3 = param_1 * 0x8e6;
    FUN_004701f0((int)*(short *)(iVar3 + 0x20 + DAT_005914b4));
    FUN_00470120(" days for mission ");
    FUN_004701f0(*(short *)(iVar3 + 0x4d + DAT_005914b4) + 0x80);
    FUN_00470120(" auto-abort post increment\n");
    sVar1 = 0;
    if (0 < *(short *)(iVar3 + 0x20 + DAT_005914b4)) {
      do {
        FUN_00466cb0();
        sVar1 = sVar1 + 1;
      } while (sVar1 < *(short *)(iVar2 + 0x20 + DAT_005914b4));
    }
  }
  if ((*(ushort *)(iVar2 + 0x55 + DAT_005914b4) & 8) != 0) {
    *(float *)(DAT_005912a0 + 0x38) = *(float *)(DAT_005912a0 + 0x38) - _DAT_00575510;
    DAT_00596d24 = 1;
  }
  if ((*(ushort *)(iVar2 + 0x57 + DAT_005914b4) & 2) != 0) {
    FUN_00440750(*(undefined4 *)(iVar2 + 0x22 + DAT_005914b4));
  }
  FUN_00440aa0((int)param_1,0);
  return;
}

