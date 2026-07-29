/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00462390
 * Entry: 00462390
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


short FUN_00462390(int param_1)

{
  if (param_1 == 0) {
    return 0x20;
  }
  if (((*(int *)(param_1 + 0x50) != 0) && (-1 < *(int *)(param_1 + 0x68))) &&
     (*(int *)(param_1 + 0x68) < *(int *)(param_1 + 0x54))) {
    return *(short *)(param_1 + 0x20) - *(short *)(param_1 + 0x1c);
  }
  return 0x20;
}

