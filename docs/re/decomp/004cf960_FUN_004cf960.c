/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004cf960
 * Entry: 004cf960
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004cf960(undefined4 param_1,undefined4 param_2,undefined2 *param_3,undefined4 *param_4,
                 undefined2 *param_5)

{
  undefined4 *puVar1;
  undefined2 uVar2;
  
  puVar1 = (undefined4 *)FUN_004cea90(param_1,param_2);
  if (param_3 != (undefined2 *)0x0) {
    if (puVar1 == (undefined4 *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = (undefined2)*puVar1;
    }
    *param_3 = uVar2;
  }
  if (param_4 != (undefined4 *)0x0) {
    *param_4 = puVar1;
  }
  if (param_5 != (undefined2 *)0x0) {
    if (puVar1 == (undefined4 *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined2 *)(puVar1 + 5);
    }
    *param_5 = uVar2;
    if (puVar1 == (undefined4 *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined2 *)((int)puVar1 + 0x16);
    }
    param_5[1] = uVar2;
    if (puVar1 == (undefined4 *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined2 *)(puVar1 + 6);
    }
    param_5[2] = uVar2;
    if (puVar1 == (undefined4 *)0x0) {
      uVar2 = 0;
    }
    else {
      uVar2 = *(undefined2 *)((int)puVar1 + 0x1a);
    }
    param_5[3] = uVar2;
  }
  return;
}

