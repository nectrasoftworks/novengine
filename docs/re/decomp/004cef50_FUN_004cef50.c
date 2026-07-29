/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004cef50
 * Entry: 004cef50
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004cef50(int param_1,ushort *param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  byte bVar5;
  byte *pbVar6;
  int *unaff_EDI;
  undefined4 uVar7;
  undefined1 *puVar8;
  int iVar9;
  int local_128;
  int local_124;
  int local_120;
  undefined1 local_118 [256];
  ushort local_18;
  ushort local_16;
  ushort local_14;
  ushort local_12;
  
  iVar2 = (int)(short)(*param_2 >> 8 | *param_2 << 8);
  param_2 = param_2 + 1;
  if (iVar2 < 0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
  }
  else {
    uVar3 = FUN_004d86d0((iVar2 + 1) * 0x28);
    *(undefined4 *)(param_1 + 0x2c) = uVar3;
  }
  local_128 = 1;
  if (0 < iVar2 + 1) {
    do {
      local_18 = param_2[2] >> 8 | param_2[2] << 8;
      local_16 = param_2[3] >> 8 | param_2[3] << 8;
      local_14 = param_2[4] >> 8 | param_2[4] << 8;
      local_12 = param_2[5] >> 8 | param_2[5] << 8;
      pbVar6 = (byte *)((int)param_2 + 0xd);
      bVar5 = (byte)param_2[6] & 0x7f;
      if ((((bVar5 == 4) || (bVar5 == 5)) || (bVar5 == 6)) || ((bVar5 == 8 || (bVar5 == 0x10)))) {
        bVar1 = *pbVar6;
        FUN_004fc1c0(local_118,pbVar6);
        iVar4 = FUN_004eedb0(local_118);
        local_120 = iVar4 + 1;
        param_2 = (ushort *)(pbVar6 + bVar1 + 1);
      }
      else if (((bVar5 == 7) || (bVar5 == 0x20)) || (bVar5 == 0x40)) {
        local_124 = (int)(short)(param_2[7] >> 8 | param_2[7] << 8);
        param_2 = param_2 + 8;
      }
      else {
        param_2 = param_2 + 7;
      }
      iVar4 = local_124;
      iVar9 = local_120;
      switch(bVar5) {
      case 0:
        iVar9 = 0;
        puVar8 = (undefined1 *)0x0;
        uVar7 = 1;
        iVar4 = 0;
        uVar3 = 0;
        break;
      default:
        goto switchD_004cf07e_caseD_1;
      case 4:
        puVar8 = local_118;
        uVar7 = 1;
        iVar4 = 0;
        uVar3 = 4;
        break;
      case 5:
      case 6:
        puVar8 = local_118;
        uVar7 = 1;
        iVar4 = 0;
        uVar3 = 5;
        break;
      case 7:
        puVar8 = (undefined1 *)0x0;
        uVar7 = 1;
        uVar3 = 7;
        iVar9 = 0;
        break;
      case 8:
        puVar8 = local_118;
        uVar7 = 1;
        uVar3 = 8;
        iVar4 = 0;
        break;
      case 0x10:
        puVar8 = local_118;
        uVar7 = 0;
        uVar3 = 0x10;
        iVar4 = 0;
        break;
      case 0x20:
        puVar8 = (undefined1 *)0x0;
        uVar7 = 1;
        uVar3 = 0x20;
        iVar9 = 0;
        break;
      case 0x40:
        puVar8 = (undefined1 *)0x0;
        uVar7 = 1;
        uVar3 = 0x40;
        iVar9 = 0;
      }
      unaff_EDI = (int *)FUN_00873187(uVar3,iVar4,0,uVar7,&local_18,puVar8,iVar9,param_1);
switchD_004cf07e_caseD_1:
      if (((((*(int *)(param_1 + 0x20) == 0) && (iVar4 = *unaff_EDI, iVar4 != 0x40)) &&
           (iVar4 != 0x20)) && ((iVar4 != 0 && (iVar4 != 8)))) && (iVar4 != 1)) {
        *(int *)(param_1 + 0x20) = unaff_EDI[1];
      }
      if (((uint)param_2 & 1) != 0) {
        param_2 = (ushort *)((int)param_2 + 1);
      }
      local_128 = local_128 + 1;
    } while (local_128 <= iVar2 + 1);
  }
  return;
}

