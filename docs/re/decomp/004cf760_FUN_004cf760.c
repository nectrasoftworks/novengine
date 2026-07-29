/* FindDialogIds auto-export 004cf760 */
/* DO NOT paste into novengine */

int FUN_004cf760(short param_1,undefined4 param_2,undefined4 param_3)

{
  short sVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  iVar2 = FUN_004f29c0(0x40);
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  *(undefined4 *)(iVar2 + 0x28) = 0;
  *(undefined4 *)(iVar2 + 0x30) = param_2;
  *(undefined4 *)(iVar2 + 0x34) = param_3;
  *(undefined4 *)(iVar2 + 0x38) = 1;
  *(undefined4 *)(iVar2 + 0x3c) = 1;
  puVar3 = (undefined4 *)FUN_004ce250(0x444c4f47,(int)param_1);
  FUN_004d8b80(puVar3);
  sVar1 = FUN_008730a1(iVar2,*puVar3);
  puVar4 = (undefined4 *)FUN_004ce250(0x4449544c,(int)sVar1);
  FUN_004d8b80(puVar4);
  FUN_004cef50(iVar2,*puVar4);
  FUN_004ce370(puVar4);
  FUN_004ce370(puVar3);
  *(undefined2 *)(iVar2 + 0x14) = *(undefined2 *)(iVar2 + 0xc);
  *(undefined2 *)(iVar2 + 0x16) = *(undefined2 *)(iVar2 + 0xe);
  *(undefined2 *)(iVar2 + 0x18) = *(undefined2 *)(iVar2 + 0x10);
  *(undefined2 *)(iVar2 + 0x1a) = *(undefined2 *)(iVar2 + 0x12);
  FUN_004b8d50(iVar2 + 0x14,-(int)*(short *)(iVar2 + 0xe),-(int)*(short *)(iVar2 + 0xc));
  FUN_0046f740(iVar2,0,0,iVar2 + 0x14);
  FUN_0046f8e0(iVar2);
  FUN_004b6ec0(iVar2 + 0x14);
  FUN_0046f910(iVar2);
  (&DAT_00864f48)[DAT_00864f44] = iVar2;
  DAT_00864f44 = DAT_00864f44 + 1;
  DAT_00864f40 = iVar2;
  DAT_0087017c = 0;
  return iVar2;
}

