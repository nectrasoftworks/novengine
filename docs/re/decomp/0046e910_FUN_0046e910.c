/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0046e910
 * Entry: 0046e910
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


int FUN_0046e910(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x24);
  if (0 < iVar1) {
    iVar2 = iVar1;
    if (((*(ushort *)(param_1 + 0x16) & 0x200) != 0) &&
       (iVar2 = iVar1 * *(short *)(param_2 + 0x9ee), iVar2 < iVar1)) {
      iVar2 = iVar1;
    }
    return iVar2;
  }
  return 0;
}

