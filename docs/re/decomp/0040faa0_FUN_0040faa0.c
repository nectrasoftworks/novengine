/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_0040faa0
 * Entry: 0040faa0
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


uint FUN_0040faa0(int param_1,int param_2)

{
  ushort uVar1;
  short sVar2;
  uint in_EAX;
  uint3 uVar4;
  uint uVar3;
  int iVar5;
  ushort uVar6;
  
  if ((*(char *)(param_2 + 0xb8) != '\0') && (in_EAX = FUN_004687b0(param_2), (char)in_EAX == '\0'))
  {
    uVar1 = *(ushort *)(param_1 + 0x86);
    in_EAX = (uint)uVar1;
    if (*(ushort *)(param_2 + 0x9a) != uVar1) {
      if (*(ushort *)(param_2 + 0x86) == 0) {
        uVar3 = FUN_0046e860((int)*(short *)(param_1 + 0x98),0);
        if ((char)uVar3 == '\0') {
          uVar3 = FUN_0040f6d0(param_1);
          return uVar3;
        }
        return uVar3 & 0xffffff00;
      }
      uVar4 = (uint3)(byte)(uVar1 >> 8);
      if (((((*(ushort *)(param_2 + 0x70) == uVar1) &&
            (sVar2 = *(short *)(param_2 + 0xc8c8), sVar2 != 7)) && (sVar2 != 9)) &&
          (((sVar2 != 0xf && (sVar2 != 10)) && ((sVar2 != 0xb && ((sVar2 != 5 && (sVar2 != 0xc))))))
          )) && (sVar2 != 0x12)) {
        return CONCAT31(uVar4,1);
      }
      uVar6 = 1;
      iVar5 = 0xc948;
      do {
        if (((((*(char *)(DAT_005912a0 + 0xb8 + iVar5) != '\0') &&
              (uVar1 == *(ushort *)(DAT_005912a0 + 0x9a + iVar5))) &&
             (*(ushort *)(param_2 + 0x70) == uVar6)) &&
            (((uVar6 != *(ushort *)(param_2 + 0x86) &&
              (sVar2 = *(short *)(param_2 + 0xc8c8), sVar2 != 7)) &&
             (((sVar2 != 9 && ((sVar2 != 0xf && (sVar2 != 10)))) && (sVar2 != 0xb)))))) &&
           (((sVar2 != 5 && (sVar2 != 0xc)) && (sVar2 != 0x12)))) {
          return CONCAT31(uVar4,1);
        }
        uVar6 = uVar6 + 1;
        iVar5 = iVar5 + 0xc948;
      } while ((short)uVar6 < 0x40);
    }
  }
  return in_EAX & 0xffffff00;
}

