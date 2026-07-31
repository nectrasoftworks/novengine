/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0040f6d0
 * Entry: 0040f6d0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_0040f6d0(int param_1)

{
  float fVar1;
  short sVar2;
  uint in_EAX;
  undefined2 uVar3;
  ushort uVar4;
  
  if (*(char *)(param_1 + 0xb8) != '\0') {
    fVar1 = *(float *)(param_1 + 0x4c);
    uVar4 = (ushort)(fVar1 < _DAT_00575000) << 8 | (ushort)(NAN(fVar1) || NAN(_DAT_00575000)) << 10
            | (ushort)(fVar1 == _DAT_00575000) << 0xe;
    uVar3 = (undefined2)(in_EAX >> 0x10);
    in_EAX = CONCAT22(uVar3,uVar4);
    if (((NAN(fVar1) || NAN(_DAT_00575000)) == 0) &&
       (in_EAX = CONCAT22(uVar3,uVar4), fVar1 < _DAT_00575000 || (fVar1 == _DAT_00575000) != 0)) {
      in_EAX = FUN_004687b0(param_1);
      if ((char)in_EAX == '\0') {
        uVar4 = *(ushort *)(param_1 + 0x70);
        in_EAX = (uint)uVar4;
        if ((((((-1 < (short)uVar4) && (sVar2 = *(short *)(param_1 + 0xc8c8), sVar2 != 7)) &&
              (sVar2 != 9)) && ((sVar2 != 0xf && (sVar2 != 10)))) &&
            ((sVar2 != 0xb && ((sVar2 != 5 && (sVar2 != 0xc)))))) && (sVar2 != 0x12)) {
          if (uVar4 == 0) {
            return 1;
          }
          if (((short)uVar4 < 0x40) &&
             (*(short *)(DAT_005912a0 + 0x9a + (short)uVar4 * 0xc948) == 0)) {
            return CONCAT31((uint3)(byte)(uVar4 >> 8),1);
          }
        }
      }
    }
  }
  return in_EAX & 0xffffff00;
}

