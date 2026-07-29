/* Auto-exported reference decomp of FUN_004133f0 @ 004133f0
 * Do NOT paste into novengine.
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

float FUN_004133f0(int param_1)

{
  short sVar1;
  ushort uVar2;
  float fVar3;
  char cVar4;
  float fVar5;
  int iVar6;
  uint uVar7;
  short sVar8;
  bool bVar9;
  
  uVar7 = 0;
  sVar1 = *(short *)((int)DAT_005912a4 + 0xc + *(short *)(param_1 + 0x76) * 0xabc);
  fVar5 = (float)FUN_0040faa0(param_1,DAT_005912a0);
  if (SUB41(fVar5,0) != '\0') {
    fVar5 = (float)(DAT_00735444 / (*(short *)((int)DAT_005912a4 + 0xc) * 0x1900));
    if ((byte)(fVar5 < (float)_DAT_005750d8 |
              (byte)((ushort)((ushort)(NAN(fVar5) || NAN((float)_DAT_005750d8)) << 10) >> 8)) == 1)
    {
      fVar5 = 1.0;
    }
    if ((float)_DAT_005751a0 < fVar5) {
      fVar5 = _DAT_00575040;
    }
    fVar3 = (float)(int)*(short *)((int)DAT_005912a4 + 0xc +
                                  *(short *)((int)DAT_005912a0 + 0x76) * 0xabc) * fVar5 + 0.0;
    iVar6 = (int)ROUND(fVar3);
    fVar5 = fVar3 - (float)iVar6;
    if ((int)fVar3 < 0) {
      uVar7 = iVar6 + (uint)(0 < (int)fVar5);
    }
    else {
      bVar9 = 0x80000000 < (uint)fVar5;
      fVar5 = (float)((int)fVar5 + 0x7fffffff);
      uVar7 = iVar6 - (uint)bVar9;
    }
  }
  sVar8 = 1;
  iVar6 = 0xc948;
  do {
    if ((sVar8 != *(short *)(param_1 + 0x86)) &&
       (*(char *)((int)DAT_005912a0 + 0xb8 + iVar6) != '\0')) {
      fVar5 = (float)FUN_004687b0(iVar6 + (int)DAT_005912a0);
      if (SUB41(fVar5,0) == '\0') {
        cVar4 = FUN_0046bc90((int)*(short *)((int)DAT_005912a0 + 0x98 + iVar6),
                             (int)*(short *)(param_1 + 0x98));
        if (cVar4 == '\0') {
          cVar4 = FUN_0046bdf0((int)*(short *)((int)DAT_005912a0 + 0x98 + iVar6),
                               (int)*(short *)(param_1 + 0x98));
          if ((cVar4 != '\0') ||
             ((fVar5 = DAT_005912a0,
              *(short *)(param_1 + 0x86) == *(short *)((int)DAT_005912a0 + 0x70 + iVar6) &&
              (*(short *)((int)DAT_005912a0 + 0xc8c8 + iVar6) == 4)))) {
            uVar7 = (uint)(ushort)((short)uVar7 +
                                  *(short *)((int)DAT_005912a4 + 0xc +
                                            *(short *)((int)DAT_005912a0 + 0x76 + iVar6) * 0xabc));
            fVar5 = DAT_005912a4;
          }
        }
        else {
          uVar2 = *(ushort *)
                   ((int)DAT_005912a4 + 0xc + *(short *)((int)DAT_005912a0 + 0x76 + iVar6) * 0xabc);
          sVar1 = sVar1 + uVar2;
          fVar5 = (float)(uint)uVar2;
        }
      }
    }
    sVar8 = sVar8 + 1;
    iVar6 = iVar6 + 0xc948;
  } while (sVar8 < 0x40);
  if (sVar1 == 0) {
    sVar1 = 1;
  }
  *(float *)(param_1 + 0xc914) = (float)(int)(short)uVar7 / (float)(int)sVar1;
  return fVar5;
}

