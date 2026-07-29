/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0046f740
 * Entry: 0046f740
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_0046f740(undefined4 *param_1,undefined4 param_2,short param_3,undefined2 *param_4)

{
  short sVar1;
  undefined4 local_1c;
  undefined2 local_18;
  undefined4 local_14;
  undefined2 local_10;
  
  if (param_1 != (undefined4 *)0x0) {
    local_14 = 0;
    local_10 = 0;
    local_1c = DAT_0056c8d0;
    local_18 = DAT_0056c8d4;
    FUN_004b8aa0(&DAT_007ccde0);
    if (param_3 < 8) {
      param_3 = 0x10;
    }
    else if (param_3 == 0) {
      param_3 = 0x10;
    }
    else if (param_3 < 1) {
      param_3 = 8;
    }
    sVar1 = FUN_008725e0(param_1,(int)param_3,param_4,0);
    if (sVar1 != 0) {
      *param_1 = 0;
      return;
    }
    *(undefined2 *)(param_1 + 1) = *param_4;
    *(undefined2 *)((int)param_1 + 6) = param_4[1];
    *(undefined2 *)(param_1 + 2) = param_4[2];
    *(undefined2 *)((int)param_1 + 10) = param_4[3];
    FUN_004b8a90(*param_1);
    FUN_004b6990(&local_14);
    FUN_004b69d0(&local_1c);
    FUN_004b6900((int)DAT_00735684);
    FUN_004b6940(0);
    thunk_FUN_00873065((int)DAT_00735686);
    FUN_004b8a90(DAT_007ccde0);
  }
  return;
}

