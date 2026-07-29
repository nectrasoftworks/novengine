/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0046e950
 * Entry: 0046e950
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0046e950(int param_1,int param_2)

{
  float fVar1;
  float fVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  iVar5 = (int)*(short *)(param_1 + 2);
  if (0 < iVar5) {
    iVar3 = iVar5;
    if ((*(ushort *)(param_1 + 0x16) & 0x400) != 0) {
      fVar1 = (float)(iVar5 * *(short *)(param_2 + 0x9ee)) * (float)_DAT_00575738;
      fVar2 = fVar1 - (float)(int)ROUND(fVar1);
      if ((int)fVar1 < 0) {
        uVar4 = (uint)(0 < (int)fVar2);
      }
      else {
        uVar4 = -(uint)(0x80000000 < (uint)fVar2);
      }
      iVar3 = (int)ROUND(fVar1) + uVar4;
      if (iVar3 < *(short *)(param_1 + 2)) {
        iVar3 = iVar5;
      }
    }
    return iVar3;
  }
  return iVar5;
}

