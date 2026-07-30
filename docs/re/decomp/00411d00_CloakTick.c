/* cloak upkeep auto-export 00411d00 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00411d00(int param_1)

{
  ushort uVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  short sVar5;
  int iVar6;
  
  cVar4 = FUN_00464b50(param_1);
  if ((cVar4 == '\0') || (cVar4 = FUN_004687b0(param_1), cVar4 != '\0')) {
    if (_DAT_00575000 < *(float *)(param_1 + 100)) {
      FUN_00468190(param_1);
    }
    return;
  }
  sVar5 = GetCloakFuelDrain(param_1);
  if ((0 < sVar5) && (*(float *)(param_1 + 0x38) <= _DAT_00575000)) {
    FUN_00468190(param_1);
    return;
  }
  sVar5 = FUN_00465090(param_1);
  if ((0 < sVar5) && (*(float *)(param_1 + 0x54) <= _DAT_00575000)) {
    FUN_00468190(param_1);
    return;
  }
  bVar3 = false;
  uVar1 = *(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc);
  if ((uVar1 & 0x100) != 0) {
    bVar2 = false;
    sVar5 = 0;
    iVar6 = 0;
    do {
      if ((0 < *(short *)(param_1 + 200 + iVar6)) &&
         (*(float *)(DAT_005912b4 + 0x30 + iVar6) < *(float *)(param_1 + 0xf8 + iVar6))) {
        bVar2 = true;
        break;
      }
      sVar5 = sVar5 + 1;
      iVar6 = iVar6 + 200;
    } while (sVar5 < 0x100);
    if (bVar2) {
      bVar3 = true;
    }
  }
  if ((uVar1 & 0x200) != 0) {
    if (*(short *)(param_1 + 0xc8c8) == 3) {
      bVar3 = true;
    }
    if ((*(short *)(param_1 + 0xc8c8) == 0x10) && (*(short *)(param_1 + 0xc8ca) == 0x13)) {
      bVar3 = true;
    }
  }
  if (((uVar1 & 0x400) != 0) &&
     (((*(short *)(param_1 + 0xc8ca) == 4 || (*(short *)(param_1 + 0xc8c8) == 8)) ||
      (*(short *)(param_1 + 0xc8c8) == 0xb)))) {
    bVar3 = true;
  }
  if (((uVar1 & 0x800) != 0) &&
     (((sVar5 = *(short *)(param_1 + 0xc8c8), sVar5 == 1 || (sVar5 == 6)) ||
      ((sVar5 == 0x14 || ((sVar5 == 7 || (sVar5 == 10)))))))) {
    bVar3 = true;
  }
  if ((uVar1 & 0x1000) != 0) {
    cVar4 = FUN_0046c7a0(param_1);
    if ((((cVar4 != '\0') && (*(short *)(param_1 + 0x70) != -1)) &&
        (*(short *)(param_1 + 0xc8c8) == 4)) &&
       ((iVar6 = *(short *)(param_1 + 0x70) * 0xc948,
        _DAT_005750b0 < ABS(*(float *)(param_1 + 0x18) - *(float *)(iVar6 + 0x18 + DAT_005912a0)) ||
        (_DAT_005750b0 < ABS(*(float *)(param_1 + 0x1c) - *(float *)(iVar6 + 0x1c + DAT_005912a0))))
       )) {
      bVar3 = true;
    }
    cVar4 = FUN_0046c7a0(param_1);
    if (((cVar4 != '\0') && (*(short *)(param_1 + 0xc8c8) == 0x10)) &&
       (*(short *)(param_1 + 0xc8ca) != 0x14)) {
      bVar3 = true;
    }
  }
  if (((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc) & 0x2000) != 0) &&
     (*(short *)(param_1 + 0xc8c8) == 0)) {
    bVar3 = true;
  }
  if ((((4 < *(short *)(param_1 + 0x88)) && (*(short *)(param_1 + 0x9a) != -1)) &&
      (*(short *)(param_1 + 0xc8ca) == 0xc)) &&
     (cVar4 = FUN_0046c7a0(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0), cVar4 != '\0')) {
    bVar3 = true;
  }
  if (bVar3) {
    FUN_004680d0(param_1);
  }
  else {
    FUN_00468190(param_1);
  }
  return;
}

