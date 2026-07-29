/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004b9070
 * Entry: 004b9070
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004b9070(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 local_38 [8];
  uint local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  
  if ((param_1 != (undefined4 *)0x0) && (param_2 != 0)) {
    if (DAT_00870064 != 0) {
      FUN_004b8d80(local_38,0,0,param_1[3],param_1[4]);
      local_30 = param_1[6] + 7 & 0xfffffff8;
      local_2c = *param_1;
      local_28 = param_1[1];
      local_24 = param_1[2];
      local_20 = param_1[3];
      local_1c = param_1[4];
      local_18 = param_1[5];
      local_14 = param_1[6];
      uVar1 = FUN_004b8a70(DAT_00870064,local_38,param_2,0,0);
      FUN_004b8530(local_38,uVar1);
      return;
    }
    return;
  }
  return;
}

