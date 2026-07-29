/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00462410
 * Entry: 00462410
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_00462410(short param_1)

{
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  
  if ((((-1 < param_1) && (param_1 < 0x800)) &&
      (*(short *)(DAT_005912a0 + 0x74) == *(short *)(param_1 * 0x498 + 0x14 + DAT_005912a8))) &&
     (((sVar1 = *(short *)(param_1 * 0x498 + 0xe + DAT_005912a8), -1 < sVar1 && (sVar1 < 0x100)) &&
      ((iVar2 = (&DAT_00596300)[sVar1], iVar2 != 0 && (*(int *)(iVar2 + 0x50) != 0)))))) {
    uVar3 = FUN_00462390(iVar2);
    return uVar3;
  }
  FUN_00470120("warning: tried to get size of nonexistent sprite for stellar ");
  FUN_004701f0(param_1 + 0x80);
  FUN_00470120(&DAT_0056c7b0);
  return 0x96;
}

