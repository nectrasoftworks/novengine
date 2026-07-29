/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_004826a0
 * Entry: 004826a0
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004826a0(void)

{
  undefined4 uVar1;
  undefined *puVar2;
  short local_10;
  short local_e;
  undefined1 local_6 [2];
  undefined1 local_4 [4];
  
  FUN_0046f8e0(&DAT_00597950);
  FUN_004b6900((int)DAT_00735684);
  thunk_FUN_00873065((int)DAT_00735686);
  FUN_004b6990(PTR_DAT_00575acc);
  uVar1 = FUN_004cfd30(DAT_007d17bc);
  FUN_004b6b90(uVar1);
  if (DAT_007d1800 != 0) {
    uVar1 = FUN_004cfd30(DAT_007d17bc);
    FUN_004b9070(DAT_007d1800,uVar1);
  }
  FUN_004cf960(DAT_007d17bc,3,local_6,local_4,&local_10);
  FUN_004b6990(PTR_DAT_00575ad8);
  thunk_FUN_008734e5((int)(short)(local_e + 4),(int)(short)(local_10 + 0xc));
  if (DAT_007d17c6 == 0) {
    FUN_004bca90("-The pay for having completed this mission is ");
  }
  else if (DAT_007d17c6 == 1) {
    FUN_004cd1f0(0x7d2,0xbd);
    FUN_004bca90(&DAT_0056cc80);
  }
  else if (DAT_007d17c6 == 2) {
    if (*(short *)(DAT_005912a0 + 0x70) == -1) {
      uVar1 = 0xbc;
    }
    else {
      uVar1 = 0xbb;
    }
    FUN_004cd1f0(0x7d2,uVar1);
    FUN_004bca90(&DAT_0056cc80);
  }
  FUN_00465af0(DAT_007d17e8);
  FUN_004bca90(&DAT_0056cc80);
  if (DAT_007d17e8 < 2) {
    puVar2 = &DAT_0072f0cc;
  }
  else {
    puVar2 = &DAT_0072f1cc;
  }
  FUN_004bca90(puVar2);
  FUN_004bca90(&DAT_0056cc84);
  FUN_004b6990(PTR_DAT_00575acc);
  FUN_004a21e0(0xffffffff);
  FUN_00477c70(DAT_00596d10);
  FUN_004d17a0(DAT_007d17bc);
  FUN_004b6990(PTR_DAT_00575acc);
  uVar1 = FUN_004d17b0(DAT_007d17bc);
  uVar1 = FUN_004b9170(uVar1);
  uVar1 = FUN_004cfd30(DAT_007d17bc,0,uVar1);
  uVar1 = FUN_004cfd30(DAT_007d17bc,uVar1);
  uVar1 = FUN_004d17c0(DAT_007d17bc,uVar1);
  uVar1 = FUN_004b8a70(uVar1);
  uVar1 = FUN_0046f940(&DAT_00597950,uVar1);
  FUN_004b8530(uVar1);
  return;
}

