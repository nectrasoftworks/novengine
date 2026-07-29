/* FindDialogIds auto-export 0048c730 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0048c730(void)

{
  short *psVar1;
  char cVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  undefined4 uVar7;
  ushort uVar8;
  uint uVar9;
  int unaff_EBX;
  ushort local_36;
  uint local_34;
  uint local_30;
  char local_2a;
  int local_28;
  short local_22;
  undefined4 local_20;
  undefined4 uStack_1c;
  float local_18;
  float local_14;
  
  local_2a = '\0';
  local_30 = (uint)*(ushort *)(DAT_005912a0 + 0x6c);
  local_34 = (uint)*(ushort *)(DAT_005912a0 + 0x6a);
  local_20 = 0;
  uStack_1c = 0x3ff40000;
  if ((*(short *)(DAT_005912ac + 10) != -1) &&
     ((short)(&DAT_00733bc8)[*(short *)(DAT_005912ac + 0x14)] < 0)) {
    local_20 = 0x9999999a;
    uStack_1c = 0x3ff19999;
  }
  if (*(char *)(DAT_005912ac + 0x46) != '\0') {
    local_20 = 0;
    uStack_1c = 0x3ff80000;
  }
  sVar4 = 0;
  do {
    uVar3 = FUN_00469d30((int)sVar4,*(undefined4 *)(DAT_005912ac + 0x30));
    (&DAT_005979a6)[sVar4] = uVar3;
    (&DAT_005979c6)[sVar4] = 0;
    sVar5 = (&DAT_005979a6)[sVar4];
    if (0 < sVar5) {
      if (sVar5 == 1) {
        local_18 = (float)(int)(short)(&DAT_005979b2)[sVar4] /
                   (float)(double)CONCAT44(uStack_1c,local_20);
        local_14 = local_18 - (float)(int)ROUND(local_18);
        if ((int)local_18 < 0) {
          uVar8 = (ushort)(0 < (int)local_14);
        }
        else {
          uVar8 = -(ushort)(0x80000000 < (uint)local_14);
        }
        (&DAT_005979c6)[sVar4] = (short)(int)ROUND(local_18) + uVar8;
      }
      else if (sVar5 == 2) {
        (&DAT_005979c6)[sVar4] = (&DAT_005979b2)[sVar4];
      }
      else if (sVar5 == 4) {
        local_18 = (float)(int)(short)(&DAT_005979b2)[sVar4] *
                   (float)(double)CONCAT44(uStack_1c,local_20);
        local_14 = local_18 - (float)(int)ROUND(local_18);
        if ((int)local_18 < 0) {
          uVar8 = (ushort)(0 < (int)local_14);
        }
        else {
          uVar8 = -(ushort)(0x80000000 < (uint)local_14);
        }
        (&DAT_005979c6)[sVar4] = (short)(int)ROUND(local_18) + uVar8;
      }
      if ((short)(&DAT_005979c6)[sVar4] < 5) {
        (&DAT_005979c6)[sVar4] = 5;
      }
    }
    sVar4 = sVar4 + 1;
  } while (sVar4 < 6);
  sVar4 = 0;
  iVar6 = 0;
  do {
    if (((*(char *)(DAT_0059149c + 0x20e + iVar6) != '\0') &&
        (0 < *(short *)(DAT_0059149c + 0xc + iVar6))) &&
       (*(short *)(DAT_005912a0 + 0x6c) == *(short *)(DAT_0059149c + 2 + iVar6))) {
      sVar5 = *(short *)(DAT_0059149c + 4 + iVar6);
      (&DAT_005979c6)[sVar5] = (&DAT_005979b2)[sVar5];
      (&DAT_005979c6)[*(short *)(DAT_0059149c + 4 + iVar6)] =
           (&DAT_005979c6)[*(short *)(DAT_0059149c + 4 + iVar6)] +
           *(short *)(DAT_0059149c + 6 + iVar6);
      sVar5 = *(short *)(DAT_0059149c + 4 + iVar6);
      if ((short)(&DAT_005979c6)[sVar5] < 5) {
        (&DAT_005979c6)[sVar5] = 5;
      }
    }
    sVar4 = sVar4 + 1;
    iVar6 = iVar6 + 0x210;
  } while (sVar4 < 0x100);
  DAT_007d4bb2 = -1;
  DAT_007d4bb4 = -1;
  DAT_005979d4 = 0;
  _DAT_005979d2 = 0;
  sVar4 = 0;
  local_28 = 0;
  iVar6 = 0;
  do {
    sVar5 = 0;
    do {
      if ((*(short *)(DAT_005912a0 + 0x6c) ==
           *(short *)(local_28 * 2 + DAT_005914bc + 0x10 + sVar5 * 2)) &&
         (cVar2 = FUN_00447f20(DAT_005914bc + iVar6 + 0x328), cVar2 != '\0')) {
        local_18 = (float)(int)*(short *)(DAT_005914bc + 0x20 + iVar6) *
                   (float)(double)CONCAT44(uStack_1c,local_20);
        local_14 = local_18 - (float)(int)ROUND(local_18);
        if ((int)local_18 < 0) {
          uVar8 = (ushort)(0 < (int)local_14);
        }
        else {
          uVar8 = -(ushort)(0x80000000 < (uint)local_14);
        }
        _DAT_005979d2 = (short)(int)ROUND(local_18) + uVar8;
        DAT_007d4bb2 = sVar4;
        break;
      }
      sVar5 = sVar5 + 1;
    } while (sVar5 < 8);
    sVar4 = sVar4 + 1;
    local_28 = local_28 + 0x293;
    iVar6 = iVar6 + 0x526;
  } while (sVar4 < 0x80);
  sVar4 = 0;
  local_28 = 0;
  iVar6 = 0;
  do {
    sVar5 = 0;
    do {
      if ((*(short *)(DAT_005912a0 + 0x6c) == *(short *)(local_28 * 2 + DAT_005914bc + sVar5 * 2))
         && (cVar2 = FUN_00447f20(DAT_005914bc + iVar6 + 0x427), cVar2 != '\0')) {
        local_18 = (float)(int)*(short *)(DAT_005914bc + 0x20 + iVar6) /
                   (float)(double)CONCAT44(uStack_1c,local_20);
        local_14 = local_18 - (float)(int)ROUND(local_18);
        if ((int)local_18 < 0) {
          uVar8 = (ushort)(0 < (int)local_14);
        }
        else {
          uVar8 = -(ushort)(0x80000000 < (uint)local_14);
        }
        DAT_005979d4 = (short)(int)ROUND(local_18) + uVar8;
        DAT_007d4bb4 = sVar4;
        break;
      }
      sVar5 = sVar5 + 1;
    } while (sVar5 < 8);
    sVar4 = sVar4 + 1;
    local_28 = local_28 + 0x293;
    iVar6 = iVar6 + 0x526;
  } while (sVar4 < 0x80);
  DAT_00774308 = 4;
  DAT_00773eea = 0;
  sVar4 = FUN_004683b0(0x1e);
  iVar6 = FUN_004d5e10();
  DAT_00776af4 = sVar4 + iVar6 + 0x1e;
  DAT_007d2b74 = 0;
  DAT_007d2b74 = FUN_004cf760(0x3e9,FUN_0048d6f0,FUN_0048d190);
  if (DAT_007d2b74 == 0) {
    return;
  }
  DAT_007d4bdc = FUN_004b9050(0x213e);
  uVar7 = FUN_004d17b0(DAT_007d2b78);
  uVar7 = FUN_004d17b0(DAT_007d2b74,uVar7);
  FUN_00461bc0(uVar7);
  DAT_005979a4 = 7;
  FUN_0048d5a0(0);
  uVar7 = FUN_004d17b0(DAT_007d2b74);
  FUN_0046e8b0(uVar7);
  FUN_004d17a0(DAT_007d2b74);
  FUN_0048d6f0();
  FUN_004d17b0(DAT_007d2b74);
  FUN_004d17b0(DAT_007d2b74);
  FUN_00448670(4);
  FUN_004cfdb0(DAT_007d2b74);
  do {
    if (DAT_00596d39 != '\0') {
      local_2a = '\x01';
    }
    FUN_00492f10(DAT_007d2b74,FUN_0048d190,&local_22,&local_36);
    if (local_22 == 1) {
      local_2a = '\x01';
    }
    if (local_22 == 2) {
      DAT_007354a6 = 0;
      FUN_004a3aa0();
      *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_30;
      *(undefined2 *)(DAT_005912a0 + 0x6a) = (undefined2)local_34;
      FUN_00497430();
      FUN_004d17a0(DAT_007d2b74);
      FUN_004cfdb0(DAT_007d2b74);
    }
    if (local_22 == 0x10) {
      FUN_00499c10();
      FUN_00497430();
      FUN_004d17a0(DAT_007d2b74);
      FUN_004cfdb0(DAT_007d2b74);
    }
    if (local_22 == 0x11) {
      unaff_EBX = 0;
      sVar4 = 0;
      iVar6 = 0;
      do {
        if ((*(char *)(DAT_005914b8 + iVar6) != '\0') &&
           ((*(ushort *)(DAT_005914b8 + 4 + iVar6) & 0x400) == 0)) {
          unaff_EBX = unaff_EBX + 1;
        }
        sVar4 = sVar4 + 1;
        iVar6 = iVar6 + 0x14;
      } while (sVar4 < 0x10);
      if (0 < unaff_EBX) {
        FUN_00446150();
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b74);
        FUN_00497430();
        FUN_004d17a0(DAT_007d2b74);
        FUN_004cfdb0(DAT_007d2b74);
      }
    }
    if (local_22 == 0xd) {
      FUN_004cfdb0(DAT_007d2b74);
      sVar4 = FUN_0046a5d0(DAT_005912a0);
      sVar5 = FUN_00469760();
      sVar5 = sVar5 - sVar4;
      if (0 < sVar5) {
        local_18 = (float)*(int *)(DAT_005912a0 + 0xa0) /
                   (float)(int)(short)(&DAT_005979c6)[DAT_005979a4];
        local_14 = local_18 - (float)(int)ROUND(local_18);
        if ((int)local_18 < 0) {
          uVar9 = (uint)(0 < (int)local_14);
        }
        else {
          uVar9 = -(uint)(0x80000000 < (uint)local_14);
        }
        iVar6 = (int)ROUND(local_18) + uVar9;
        if ((local_36 & 0x800) == 0) {
          unaff_EBX = 10;
          if (iVar6 < 10) {
            unaff_EBX = iVar6;
          }
          if (sVar5 < unaff_EBX) {
            unaff_EBX = (int)sVar5;
          }
        }
        else {
          if (sVar5 < iVar6) {
            iVar6 = (int)sVar5;
          }
          if (32000 < iVar6) {
            iVar6 = 32000;
          }
          unaff_EBX = FUN_0049e8e0(iVar6,0);
          FUN_0048d6f0();
        }
        if (0 < unaff_EBX) {
          if (DAT_005979a4 < 6) {
            psVar1 = (short *)(DAT_005912a0 + 0x7a + DAT_005979a4 * 2);
            *psVar1 = *psVar1 + (short)unaff_EBX;
          }
          else if ((&DAT_007d4bb2)[DAT_005979a4 + -6] != -1) {
            psVar1 = (short *)(DAT_005914bc + 0x22 + (&DAT_007d4bb2)[DAT_005979a4 + -6] * 0x526);
            *psVar1 = *psVar1 + (short)unaff_EBX;
          }
          *(int *)(DAT_005912a0 + 0xa0) =
               *(int *)(DAT_005912a0 + 0xa0) - (short)(&DAT_005979c6)[DAT_005979a4] * unaff_EBX;
        }
        FUN_004cfdb0(DAT_007d2b74);
        DAT_00596d22 = 1;
        FUN_0045d320();
        FUN_004d17a0(DAT_007d2b74);
      }
      FUN_004cfdb0(DAT_007d2b74);
    }
    if (local_22 == 0xe) {
      FUN_004cfdb0(DAT_007d2b74);
      if (DAT_005979a4 < 6) {
        sVar4 = *(short *)(DAT_005912a0 + 0x7a + DAT_005979a4 * 2);
LAB_0048cffe:
        unaff_EBX = (int)sVar4;
      }
      else if ((&DAT_007d4bb2)[DAT_005979a4 + -6] != -1) {
        sVar4 = *(short *)(DAT_005914bc + 0x22 + (&DAT_007d4bb2)[DAT_005979a4 + -6] * 0x526);
        goto LAB_0048cffe;
      }
      iVar6 = unaff_EBX;
      if (32000 < unaff_EBX) {
        iVar6 = 32000;
      }
      unaff_EBX = 0;
      if (0 < (short)iVar6) {
        if ((local_36 & 0x800) == 0) {
          unaff_EBX = 10;
          if (DAT_005979a4 < 6) {
            sVar4 = *(short *)(DAT_005912a0 + 0x7a + DAT_005979a4 * 2);
            if (sVar4 < 10) {
              unaff_EBX = (int)sVar4;
            }
          }
          else if (((&DAT_007d4bb2)[DAT_005979a4 + -6] != -1) &&
                  (sVar4 = *(short *)(DAT_005914bc + 0x22 +
                                     (&DAT_007d4bb2)[DAT_005979a4 + -6] * 0x526), sVar4 < 10)) {
            unaff_EBX = (int)sVar4;
          }
        }
        else {
          unaff_EBX = FUN_0049e8e0((int)(short)iVar6,1);
          FUN_0048d6f0();
        }
        if (0 < unaff_EBX) {
          if (DAT_005979a4 < 6) {
            psVar1 = (short *)(DAT_005912a0 + 0x7a + DAT_005979a4 * 2);
            *psVar1 = *psVar1 - (short)unaff_EBX;
          }
          else if ((&DAT_007d4bb2)[DAT_005979a4 + -6] != -1) {
            psVar1 = (short *)(DAT_005914bc + 0x22 + (&DAT_007d4bb2)[DAT_005979a4 + -6] * 0x526);
            *psVar1 = *psVar1 - (short)unaff_EBX;
          }
          *(int *)(DAT_005912a0 + 0xa0) =
               *(int *)(DAT_005912a0 + 0xa0) + (short)(&DAT_005979c6)[DAT_005979a4] * unaff_EBX;
        }
        FUN_004cfdb0(DAT_007d2b74);
        DAT_00596d22 = 1;
        FUN_0045d320();
        FUN_004d17a0(DAT_007d2b74);
      }
      FUN_004cfdb0(DAT_007d2b74);
    }
    if ((local_22 == 0xf) && (cVar2 = FUN_00448670(4), cVar2 != '\0')) {
      FUN_004d17a0(DAT_007d2b78);
      FUN_00497430();
    }
    if (local_2a != '\0') {
      FUN_0046e8e0(DAT_007d2b74);
      DAT_007d2b74 = 0;
      if (DAT_007d4bdc != 0) {
        FUN_004b9130(DAT_007d4bdc);
        DAT_007d4bdc = 0;
      }
      *(undefined2 *)(DAT_005912a0 + 0x6c) = (undefined2)local_30;
      *(undefined2 *)(DAT_005912a0 + 0x6a) = (undefined2)local_34;
      DAT_00596d20 = 1;
      FUN_00448660();
      return;
    }
  } while( true );
}

