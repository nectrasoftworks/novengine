/* AI helper auto-export 00413610 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00413610(int param_1,char param_2)

{
  float fVar1;
  short sVar2;
  ushort uVar3;
  byte bVar5;
  undefined4 in_EAX;
  uint3 uVar6;
  uint uVar4;
  char cVar7;
  int iVar8;
  int iVar9;
  
  uVar6 = (uint3)((uint)in_EAX >> 8);
  if (*(short *)(param_1 + 0x98) == -1) {
    return (uint)uVar6 << 8;
  }
  iVar8 = *(short *)(param_1 + 0x74) * 0x1fc;
  sVar2 = *(short *)(iVar8 + 0xbe + DAT_005912b0);
  if (sVar2 == -1) {
    return (uint)uVar6 << 8;
  }
  fVar1 = *(float *)(iVar8 + 200 + DAT_005912b0);
  bVar5 = fVar1 < _DAT_00575000 |
          (byte)((ushort)((ushort)(NAN(fVar1) || NAN(_DAT_00575000)) << 10) >> 8) |
          (byte)((ushort)((ushort)(fVar1 == _DAT_00575000) << 0xe) >> 8);
  if (bVar5 == 0) {
    return 0;
  }
  if (0 < *(short *)(iVar8 + 0xc4 + DAT_005912b0)) {
    return (uint)bVar5 << 8;
  }
  fVar1 = *(float *)(param_1 + 0xc914);
  if (((NAN(fVar1) || NAN(_DAT_00575000)) == 0) &&
     (fVar1 < _DAT_00575000 || (fVar1 == _DAT_00575000) != 0)) {
    return (uint)(ushort)((ushort)(fVar1 < _DAT_00575000) << 8 |
                          (ushort)(NAN(fVar1) || NAN(_DAT_00575000)) << 10 |
                         (ushort)(fVar1 == _DAT_00575000) << 0xe);
  }
  uVar4 = FUN_0046bc90((int)*(short *)(param_1 + 0x98),
                       (int)*(short *)(DAT_005914a4 + 2 + sVar2 * 0x124));
  if ((char)uVar4 == '\0') {
    return uVar4 & 0xffffff00;
  }
  iVar8 = *(short *)(param_1 + 0x74) * 0x1fc;
  sVar2 = *(short *)(DAT_005914a4 + 2 + *(short *)(iVar8 + 0xbe + DAT_005912b0) * 0x124);
  iVar9 = sVar2 * 0x88;
  fVar1 = *(float *)(iVar9 + 0x60 + DAT_005912d0) * (float)_DAT_00575038;
  uVar3 = (ushort)(fVar1 < *(float *)(param_1 + 0xc914)) << 8 |
          (ushort)(NAN(fVar1) || NAN(*(float *)(param_1 + 0xc914))) << 10;
  if (((char)(uVar3 >> 8) != '\x01') && (param_2 == '\0')) {
    return (uint)uVar3;
  }
  uVar4 = (uint)uVar3;
  cVar7 = DAT_007356ce;
  if (DAT_007356ce == '\0') {
    uVar3 = *(ushort *)(param_1 + 0x98);
    uVar4 = (uint)uVar3;
    if ((uVar3 != 0xffff) &&
       (uVar4 = DAT_005912d0, *(char *)(DAT_005912d0 + 0x82 + (short)uVar3 * 0x88) != '\0')) {
      cVar7 = '\x01';
    }
  }
  if (((cVar7 == '\0') && (sVar2 != -1)) &&
     (uVar4 = DAT_005912d0, *(char *)(iVar9 + 0x82 + DAT_005912d0) != '\0')) {
    cVar7 = '\x01';
  }
  if (cVar7 != '\0') {
    *(undefined2 *)(iVar8 + 0xc4 + DAT_005912b0) = 1;
    return uVar4 & 0xffffff00;
  }
  sVar2 = *(short *)(iVar8 + 0xc0 + DAT_005912b0);
  *(float *)(iVar8 + 200 + DAT_005912b0) = (float)(int)sVar2;
  return CONCAT31((int3)(char)((ushort)sVar2 >> 8),1);
}

