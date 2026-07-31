/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0046c7a0
 * Entry: 0046c7a0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short FUN_0046c7a0(int param_1)

{
  float fVar1;
  byte bVar2;
  
  fVar1 = *(float *)(param_1 + 100);
  if ((_DAT_00575840 < fVar1) && (-1 < *(short *)(param_1 + 0xc8d8))) {
    return 1;
  }
  if ((_DAT_00575844 < fVar1) && (*(short *)(param_1 + 0xc8d8) < 0)) {
    return 1;
  }
  bVar2 = fVar1 < _DAT_00575848 |
          (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575848)) << 10) >> 8) |
          (byte)((ushort)((ushort)(fVar1 == _DAT_00575848) << 0xe) >> 8);
  if (bVar2 == 0) {
    return 1;
  }
  return (ushort)bVar2 << 8;
}

