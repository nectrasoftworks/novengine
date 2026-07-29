/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004c6d50
 * Entry: 004c6d50
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004c6d50(undefined1 *param_1,short param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  int iVar9;
  
  DAT_008637ec = (int *)FUN_004ce250(0x64917363,(int)param_2);
  if (DAT_008637ec == (int *)0x0) {
    *param_1 = DAT_0056df7d;
    FUN_0046eeb0(&DAT_0071d2cc,&DAT_0056df7d);
    DAT_007353f0 = 0;
  }
  else {
    FUN_004d6010(&DAT_007c8a10,*DAT_008637ec);
    sVar3 = FUN_004eedb0(*DAT_008637ec);
    uVar5 = (uint)sVar3;
    uVar6 = FUN_004d8ae0(DAT_008637ec);
    piVar2 = DAT_008637ec;
    if (uVar5 < uVar6) {
      DAT_007353f0 = (ushort)*(byte *)(*DAT_008637ec + uVar5 + 1) * 0x100 +
                     (ushort)*(byte *)(*DAT_008637ec + uVar5 + 2);
      sVar8 = 0;
      iVar7 = uVar5 + 3;
      DAT_0071d2cc = '\0';
      do {
        if (*(char *)(*piVar2 + iVar7) == '\0') break;
        DAT_0071d2cc = DAT_0071d2cc + '\x01';
        iVar9 = (int)sVar8;
        puVar1 = (undefined1 *)(*piVar2 + iVar7);
        sVar8 = sVar8 + 1;
        iVar7 = iVar7 + 1;
        (&DAT_0071d2cd)[iVar9] = *puVar1;
      } while (sVar8 < 0x20);
      DAT_007354b0 = (ushort)*(byte *)(*DAT_008637ec + uVar5 + 0x23) * 0x100 +
                     (ushort)*(byte *)(*DAT_008637ec + uVar5 + 0x24);
    }
    else {
      FUN_0046eeb0(&DAT_0071d2cc,&DAT_0056df7d);
      DAT_007353f0 = 0;
      DAT_007354b0 = 0;
    }
    FUN_004ce370(DAT_008637ec);
    DAT_007354b8 = 0xffff;
    DAT_007354ba = 0xffff;
    FUN_0044a4d0();
    FUN_004d6010(param_1,&DAT_007c8a10);
    if (DAT_007354a4 != '\0') {
      sVar8 = 0;
      if (0 < sVar3) {
        do {
          if ((param_1[sVar8] == 'a') || (param_1[sVar8] == 'A')) {
            sVar4 = FUN_004683b0(3);
            if (sVar4 < 2) {
              param_1[sVar8] = 0x34;
            }
          }
          if ((param_1[sVar8] == 'e') || (param_1[sVar8] == 'E')) {
            sVar4 = FUN_004683b0(3);
            if (sVar4 < 2) {
              param_1[sVar8] = 0x33;
            }
          }
          if ((param_1[sVar8] == 'i') || (param_1[sVar8] == 'I')) {
            sVar4 = FUN_004683b0(3);
            if (sVar4 < 2) {
              param_1[sVar8] = 0x31;
            }
          }
          if ((param_1[sVar8] == 'o') || (param_1[sVar8] == 'O')) {
            sVar4 = FUN_004683b0(3);
            if (sVar4 < 2) {
              param_1[sVar8] = 0x30;
            }
          }
          iVar7 = (int)sVar8;
          if (((iVar7 < (int)(uVar5 - 4)) &&
              (((param_1[sVar8] == 'y' || (param_1[sVar8] == 'Y')) && (param_1[iVar7 + 1] == 'o'))))
             && (param_1[iVar7 + 2] == 'u')) {
            param_1[sVar8] = 0x6a;
            param_1[iVar7 + 1] = 0x30;
            param_1[iVar7 + 2] = 0x30;
          }
          sVar8 = sVar8 + 1;
        } while (sVar8 < sVar3);
      }
    }
  }
  return;
}

