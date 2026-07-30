/* AI helper auto-export 0040d9a0 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0040d9a0(int param_1)

{
  short *psVar1;
  float fVar2;
  float fVar3;
  int in_EAX;
  int iVar4;
  undefined2 uVar5;
  int iVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  ushort uVar10;
  
  if (*(short *)(param_1 + 0x70) == -1) {
    return in_EAX;
  }
  iVar4 = *(short *)(param_1 + 0x70) * 0xc948;
  if ((*(short *)(param_1 + 0x74) != *(short *)(iVar4 + 0x74 + DAT_005912a0)) ||
     (*(char *)(iVar4 + 0xb8 + DAT_005912a0) == '\0')) {
    return iVar4;
  }
  sVar7 = 0;
  iVar9 = 0;
  while ((((*(short *)(param_1 + 200 + iVar9) < 1 || (*(short *)(param_1 + 0xd0 + iVar9) < 1)) ||
          (*(short *)(DAT_005912b4 + 6 + iVar9) != 99)) ||
         (iVar4 = DAT_005912b4, (*(ushort *)(DAT_005912b4 + 0x22 + iVar9) & 0x100) != 0))) {
    sVar7 = sVar7 + 1;
    iVar9 = iVar9 + 200;
    if (0xff < sVar7) {
      return iVar4;
    }
  }
  iVar4 = sVar7 * 200;
  fVar2 = *(float *)(iVar4 + 0xf8 + param_1);
  uVar10 = (ushort)(fVar2 < _DAT_00575000) << 8 | (ushort)(NAN(fVar2) || NAN(_DAT_00575000)) << 10 |
           (ushort)(fVar2 == _DAT_00575000) << 0xe;
  uVar5 = (undefined2)((uint)DAT_005912b4 >> 0x10);
  if ((NAN(fVar2) || NAN(_DAT_00575000)) != 0) {
    return CONCAT22(uVar5,uVar10);
  }
  if (fVar2 >= _DAT_00575000 && (fVar2 == _DAT_00575000) == 0) {
    return CONCAT22(uVar5,uVar10);
  }
  *(short *)(param_1 + 0x72) = sVar7;
  iVar9 = FUN_0041e640(param_1,(int)sVar7);
  if ((char)iVar9 == '\0') {
    return iVar9;
  }
  iVar9 = sVar7 * 200;
  FUN_004692e0(0xffffffff,(&DAT_00591574)[*(short *)(iVar9 + 0xe + DAT_005912b4)],5,param_1 + 0x18,
               DAT_005912a0 + 0x18);
  *(float *)(iVar9 + 0xf8 + param_1) =
       *(float *)(iVar9 + 0x30 + DAT_005912b4) / (float)(int)*(short *)(iVar9 + 200 + param_1);
  psVar1 = (short *)(iVar9 + 0xd0 + param_1);
  *psVar1 = *psVar1 + -1;
  if ((*(ushort *)(iVar9 + 0x24 + DAT_005912b4) & 0x20) == 0) {
    return DAT_005912b4;
  }
  sVar8 = 0;
  iVar6 = 0;
  iVar9 = DAT_005912b4;
  do {
    if (sVar8 != sVar7) {
      fVar3 = *(float *)(param_1 + 0xf8 + iVar4) + _DAT_00575040;
      fVar2 = *(float *)(param_1 + 0xf8 + iVar6);
      uVar10 = (ushort)(fVar2 < fVar3) << 8 | (ushort)(NAN(fVar2) || NAN(fVar3)) << 10;
      iVar9 = CONCAT22((short)((uint)iVar9 >> 0x10),uVar10);
      if ((char)(uVar10 >> 8) == '\x01') {
        *(float *)(param_1 + 0xf8 + iVar6) = fVar3;
      }
    }
    sVar8 = sVar8 + 1;
    iVar6 = iVar6 + 200;
  } while (sVar8 < 0x100);
  return iVar9;
}

