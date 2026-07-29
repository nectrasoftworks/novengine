/* FindDialogIds auto-export 00491f30 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00491f30(int param_1,short param_2)

{
  float fVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  float fVar4;
  ushort uVar5;
  bool bVar6;
  char cVar7;
  short sVar8;
  undefined4 uVar9;
  uint uVar10;
  short sVar11;
  int iVar12;
  short local_12;
  
  bVar6 = false;
  if (DAT_007354a8 != '\0') {
    return;
  }
  DAT_007d4c0a = 1;
  DAT_005912ac = param_1;
  DAT_007d4c05 = '\0';
  DAT_007d4c04 = '\0';
  FUN_004d6030(&DAT_0072f30c,&DAT_0056d0cc,5);
  FUN_004c6d50(&DAT_0072f30c,(int)(short)(param_2 + 0x80));
  DAT_007d4bbc = 1.0;
  DAT_007d4bc0 = 1.0;
  if (*(short *)(param_1 + 10) != -1) {
    sVar8 = 0;
    iVar12 = 0;
    do {
      if (((*(char *)(DAT_005914c4 + iVar12) != '\0') &&
          (*(char *)(DAT_005914c4 + 1 + iVar12) != '\0')) &&
         (cVar7 = FUN_0046bc90((int)*(short *)(param_1 + 10),
                               (int)*(short *)(DAT_005914c4 + 6 + iVar12)), cVar7 != '\0')) {
        DAT_007d4bbc = (float)(int)*(short *)(DAT_005914c4 + 8 + iVar12) * (float)_DAT_00575948 *
                       DAT_007d4bbc;
        DAT_007d4bc0 = (float)(int)*(short *)(DAT_005914c4 + 8 + iVar12) * (float)_DAT_00575948 *
                       DAT_007d4bc0;
      }
      sVar8 = sVar8 + 1;
      iVar12 = iVar12 + 0x120;
    } while (sVar8 < 0x80);
  }
  DAT_007d2b78 = 0;
  DAT_007d2b78 = FUN_004cf760(1000,FUN_00492c40,&LAB_004928a0);
  if (DAT_007d2b78 != 0) {
    if ((*(short *)(param_1 + 0x28) < 0x80) || (DAT_005914de == '\0')) {
      DAT_007d4bfc = 0;
    }
    else {
      _DAT_00591ab4 = FUN_004bc2a0((int)*(short *)(param_1 + 0x28));
      _DAT_00591aca = DAT_007353f2;
      _DAT_00591acc = DAT_007353f2;
      DAT_007d525c = 0;
      DAT_007d4bfc = _DAT_00591ab4;
    }
    uVar9 = FUN_004d17b0(DAT_007d2b78,DAT_00596d1c);
    FUN_00461bc0(uVar9);
    DAT_007d4c02 = (*(uint *)(DAT_005912ac + 0x30) & 0x20) == 0;
    FUN_004d17a0(DAT_007d2b78);
    FUN_004b69d0(PTR_DAT_00575acc);
    uVar9 = FUN_004d17b0(DAT_007d2b78);
    FUN_0046e8b0(uVar9);
    FUN_004b69d0(PTR_DAT_00575ad8);
    FUN_004d17a0(DAT_007d2b78);
    FUN_004b68d0(0xff7f,0);
    FUN_004b6990(PTR_DAT_00575acc);
    FUN_004cfdb0(DAT_007d2b78);
    FUN_00492c40();
    FUN_004d17b0(DAT_007d2b78);
    FUN_004d17b0(DAT_007d2b78);
    FUN_00477c40(DAT_00596d10);
    FUN_004b6990(PTR_DAT_00575acc);
    FUN_004b6b90(*(int *)(DAT_00596d10 + 0x18) + 0x22);
    FUN_00477c70(DAT_00596d10);
    FUN_0045d600(1);
    FUN_004612c0();
    FUN_004d17a0(DAT_007d2b78);
    FUN_00497430();
    FUN_00443780();
    FUN_00432470();
    FUN_004612c0();
    FUN_00497430();
    DAT_00774308 = 3;
    DAT_00773eea = 0;
    sVar8 = FUN_004683b0(0x1e);
    iVar12 = FUN_004d5e10();
    DAT_00776af4 = sVar8 + iVar12 + 0x1e;
    FUN_00448670(3);
    do {
      if (DAT_00596d39 != '\0') {
        bVar6 = true;
      }
      FUN_00492f10(DAT_007d2b78,&LAB_004928a0,&local_12,0);
      if (DAT_00596d39 != '\0') {
        bVar6 = true;
      }
      if (local_12 == 0xc) {
        bVar6 = true;
      }
      else if (local_12 == 2) {
        FUN_00499c10();
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
      }
      else if (local_12 == 3) {
        uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6c);
        uVar3 = *(undefined2 *)(DAT_005912a0 + 0x6a);
        DAT_007354a6 = 0;
        FUN_004a3aa0();
        *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar2;
        *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar3;
        FUN_00497430();
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
      }
      else if (local_12 == 4) {
        if ((*(uint *)(DAT_005912ac + 0x30) & 0x20) == 0) {
          sVar8 = FUN_00463a20(DAT_005912a0);
          fVar1 = *(float *)(DAT_005912a0 + 0x38);
          fVar4 = fVar1 - (float)(int)ROUND(fVar1);
          if ((int)fVar1 < 0) {
            uVar5 = (ushort)(0 < (int)fVar4);
          }
          else {
            uVar5 = -(ushort)(0x80000000 < (uint)fVar4);
          }
          *(float *)(DAT_005912a0 + 0x38) = (float)(int)(short)((short)(int)ROUND(fVar1) + uVar5);
          fVar1 = (float)(int)sVar8 - *(float *)(DAT_005912a0 + 0x38);
          fVar4 = fVar1 - (float)(int)ROUND(fVar1);
          if ((int)fVar1 < 0) {
            uVar10 = (uint)(0 < (int)fVar4);
          }
          else {
            uVar10 = -(uint)(0x80000000 < (uint)fVar4);
          }
          iVar12 = (int)ROUND(fVar1) + uVar10;
          sVar8 = (short)iVar12;
          if (*(char *)(DAT_005912ac + 0x46) == '\0') {
            if (*(int *)(DAT_005912a0 + 0xa0) < (int)sVar8) {
              iVar12 = *(int *)(DAT_005912a0 + 0xa0);
            }
            sVar8 = (short)iVar12;
            *(int *)(DAT_005912a0 + 0xa0) = *(int *)(DAT_005912a0 + 0xa0) - (int)sVar8;
          }
          *(float *)(DAT_005912a0 + 0x38) = (float)(int)sVar8 + *(float *)(DAT_005912a0 + 0x38);
          DAT_00596d24 = 1;
          DAT_00596d22 = 1;
          *(undefined1 *)(DAT_00596d10 + 0xec) = 1;
          FUN_0045d320();
          *(undefined1 *)(DAT_00596d10 + 0xec) = 0;
          FUN_004d17a0(DAT_007d2b78);
        }
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
      }
      else if (local_12 == 5) {
        if ((DAT_007d4bfc != 0) && ((*(ushort *)(DAT_005912ac + 0x34) & 0x10) == 0)) {
          FUN_004d6550(&DAT_00591ab4);
        }
      }
      else if (local_12 == 7) {
        if ((*(uint *)(DAT_005912ac + 0x30) & 2) != 0) {
          FUN_004d17a0(DAT_007d2b78);
          FUN_004a0220(0xfffffff8);
          FUN_0048c730();
          DAT_00596d22 = 1;
          FUN_0045d320();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
        }
      }
      else if (local_12 == 8) {
        if ((*(uint *)(DAT_005912ac + 0x30) & 4) != 0) {
          FUN_004cfc60(DAT_007d2b78,8);
          FUN_00497430();
          FUN_0048ea70();
          DAT_00596d22 = 1;
          FUN_0045d320();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
        }
      }
      else if (local_12 == 9) {
        if ((*(uint *)(DAT_005912ac + 0x30) & 8) != 0) {
          FUN_004cfc60(DAT_007d2b78,9);
          FUN_00497430();
          DAT_007d4bae = 0;
          FUN_00492f30();
          DAT_00596d22 = 1;
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
        }
      }
      else if (local_12 == 10) {
        if (DAT_007d4c02 != '\0') {
          uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6a);
          uVar3 = *(undefined2 *)(DAT_005912a0 + 0x6c);
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00497430();
          DAT_00773eec = '\0';
          do {
            FUN_0043c470();
            DAT_00596d22 = 1;
            DAT_00596d20 = 1;
            FUN_0045d320();
          } while (DAT_00773eec != '\0');
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar3;
          *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar2;
          DAT_00596d22 = 1;
          DAT_00596d20 = 1;
          FUN_0045d320();
        }
      }
      else if (local_12 == 0xb) {
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00497430();
        if ((*(uint *)(DAT_005912ac + 0x30) & 0x40) != 0) {
          FUN_0047c8e0();
          FUN_004612c0();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
        }
      }
      else if (local_12 == 0xe) {
        sVar8 = 0;
        sVar11 = 0;
        iVar12 = 0;
        do {
          if ((*(char *)(DAT_005914b8 + iVar12) != '\0') &&
             ((*(ushort *)(DAT_005914b8 + 4 + iVar12) & 0x400) == 0)) {
            sVar8 = sVar8 + 1;
          }
          sVar11 = sVar11 + 1;
          iVar12 = iVar12 + 0x14;
        } while (sVar11 < 0x10);
        if (0 < sVar8) {
          FUN_00446150();
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
        }
      }
      else if ((local_12 == 0xf) && (cVar7 = FUN_00448670(3), cVar7 != '\0')) {
        FUN_004d17a0(DAT_007d2b78);
        FUN_00497430();
      }
    } while (!bVar6);
    FUN_004229d0();
    if (DAT_007d526c != 0) {
      FUN_0046f920(&DAT_007d526c);
    }
    if (DAT_007d4bc4 != 0) {
      FUN_004b9130(DAT_007d4bc4);
      DAT_007d4bc4 = 0;
    }
    if (DAT_007d4bfc != 0) {
      FUN_004d67d0(DAT_007d4bfc);
      FUN_004d64d0(DAT_007d4bfc);
    }
    if (DAT_007d4c04 != '\0') {
      FUN_00466cb0();
    }
    if (DAT_007d4c05 != '\0') {
      sVar8 = 0;
      do {
        FUN_00466cb0();
        sVar8 = sVar8 + 1;
      } while (sVar8 < 4);
    }
    if ((DAT_007d4c04 != '\0') || (DAT_007d4c05 != '\0')) {
      *(undefined2 *)(DAT_005912a0 + 0x70) = 0xffff;
      DAT_00596d23 = 1;
    }
    FUN_0046e8e0(DAT_007d2b78);
    DAT_007d2b78 = 0;
    DAT_007d4c0a = 0;
    return;
  }
  return;
}

