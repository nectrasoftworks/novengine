/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0047cfe0
 * Entry: 0047cfe0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_0047cfe0(void)

{
  undefined4 uVar1;
  undefined1 local_10 [10];
  undefined1 local_6 [2];
  undefined1 local_4 [4];
  
  FUN_0046f8e0(&DAT_00597950);
  FUN_004b6900((int)DAT_00735684);
  thunk_FUN_00873065((int)DAT_00735686);
  FUN_004b6990(PTR_DAT_00575acc);
  uVar1 = FUN_004cfd30(DAT_007d0690);
  FUN_004b6b90(uVar1);
  if (DAT_007d0648 != 0) {
    uVar1 = FUN_004cfd30(DAT_007d0690);
    FUN_004b9070(DAT_007d0648,uVar1);
  }
  if (DAT_007d0644 != 0) {
    FUN_004cf960(DAT_007d0690,8,local_6,local_4,local_10);
    FUN_004b6990(PTR_DAT_00575acc);
    FUN_004b9070(DAT_007d0644,local_10);
  }
  FUN_004cf960(DAT_007d0690,7,local_6,local_4,local_10);
  FUN_004b6990(PTR_DAT_00575acc);
  FUN_004b6900((int)DAT_00735684);
  thunk_FUN_00873065((int)DAT_00735686);
  uVar1 = FUN_004eedb0(&DAT_007d069c,local_10,0);
  FUN_004bcd30(&DAT_007d069c,uVar1);
  FUN_004b6bc0(local_10);
  FUN_004b6990(PTR_DAT_00575acc);
  FUN_004a2810(0xffffffff);
  FUN_00477c70(DAT_00596d10);
  FUN_004d17a0(DAT_007d0690);
  FUN_004b6990(PTR_DAT_00575acc);
  uVar1 = FUN_004cfd30(DAT_007d0690,0,0);
  uVar1 = FUN_004cfd30(DAT_007d0690,uVar1);
  uVar1 = FUN_004d17c0(DAT_007d0690,uVar1);
  uVar1 = FUN_004b8a70(uVar1);
  uVar1 = FUN_0046f940(&DAT_00597950,uVar1);
  FUN_004b8530(uVar1);
  return;
}

