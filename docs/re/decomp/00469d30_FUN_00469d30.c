/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00469d30
 * Entry: 00469d30
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_00469d30(undefined2 param_1,uint param_2)

{
  switch(param_1) {
  case 0:
    if ((param_2 & 0x10000000) != 0) {
      return 1;
    }
    if ((param_2 & 0x20000000) != 0) {
      return 2;
    }
    if ((param_2 & 0x40000000) != 0) {
      return 4;
    }
    break;
  case 1:
    if ((param_2 & 0x1000000) != 0) {
      return 1;
    }
    if ((param_2 & 0x2000000) != 0) {
      return 2;
    }
    if ((param_2 & 0x4000000) != 0) {
      return 4;
    }
    break;
  case 2:
    if ((param_2 & 0x100000) != 0) {
      return 1;
    }
    if ((param_2 & 0x200000) != 0) {
      return 2;
    }
    if ((param_2 & 0x400000) != 0) {
      return 4;
    }
    break;
  case 3:
    if ((param_2 & 0x10000) != 0) {
      return 1;
    }
    if ((param_2 & 0x20000) != 0) {
      return 2;
    }
    if ((param_2 & 0x40000) != 0) {
      return 4;
    }
    break;
  case 4:
    if ((param_2 & 0x1000) != 0) {
      return 1;
    }
    if ((param_2 & 0x2000) != 0) {
      return 2;
    }
    if ((param_2 & 0x4000) != 0) {
      return 4;
    }
    break;
  case 5:
    if ((param_2 & 0x100) != 0) {
      return 1;
    }
    if ((param_2 & 0x200) != 0) {
      return 2;
    }
    if ((param_2 & 0x400) != 0) {
      return 4;
    }
  }
  return 0;
}

