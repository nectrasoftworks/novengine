/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00464a90
 * Entry: 00464a90
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_00464a90(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = FUN_004159c0(param_1);
  if (cVar1 != '\0') {
    return 0;
  }
  if (*(short *)(param_2 + 0xc8d0) == 0x3ff) {
    return 1;
  }
  cVar1 = FUN_0046c7a0(param_1);
  if (cVar1 == '\0') {
    return 1;
  }
  if ((*(short *)(param_2 + 0x9a) == *(short *)(param_1 + 0x86)) &&
     (cVar1 = FUN_00464b50(param_2), cVar1 != '\0')) {
    return 1;
  }
  if (((*(short *)(param_2 + 0xc91c) == 1) &&
      (ABS(*(float *)(param_2 + 0x18) - *(float *)(param_1 + 0x18)) <= _DAT_005757c0)) &&
     (ABS(*(float *)(param_2 + 0x1c) - *(float *)(param_1 + 0x1c)) <= _DAT_005757c0)) {
    return 1;
  }
  return 0;
}

