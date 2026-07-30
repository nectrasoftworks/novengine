/* open-pilot flow auto-export 004c9e90 */
/* DO NOT paste into novengine */

undefined4 FUN_004c9e90(void)

{
  short sVar1;
  BOOL BVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined1 *in_stack_00001160;
  
  FUN_004eee90();
  *in_stack_00001160 = 0;
  puVar4 = (undefined4 *)&stack0x000010f4;
  for (iVar3 = 0x13; iVar3 != 0; iVar3 = iVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
  FUN_004d9680();
  FUN_004f9910();
  BVar2 = GetOpenFileNameA((LPOPENFILENAMEA)&stack0x000010f4);
  while (DAT_00578248 == 0) {
    Sleep(0);
    FUN_004d72a0();
  }
  if (BVar2 != 0) {
    FUN_00470390();
    FUN_0041ad50();
    FUN_004b3350();
    FUN_004b4220();
    FUN_0041ad50();
    FUN_00470390();
    FUN_004d9b10();
    sVar1 = FUN_004cb260();
    FUN_004d87d0();
    FUN_004f1a80();
    FUN_0046ba10();
    FUN_00470390();
    if (sVar1 == 0) {
      *(undefined4 *)(DAT_005912a0 + 0x3c) = 0xbf800000;
      *(undefined2 *)(DAT_005912a0 + 0xc908) = 0xffff;
      return 1;
    }
    if (sVar1 == -0x2a) {
      FUN_004b8ca0();
      FUN_004976b0();
    }
    else if (sVar1 == -0x2e) {
      *in_stack_00001160 = 1;
      return 1;
    }
    return 0;
  }
  CommDlgExtendedError();
  FUN_004f1a80();
  FUN_0046ba10();
  return 0;
}

