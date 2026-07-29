/* FindDialogIds auto-export 00442510 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00442510(short param_1)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  bool bVar5;
  char cVar6;
  int iVar7;
  short *psVar8;
  int iVar9;
  short sVar10;
  undefined1 *puVar11;
  short sVar12;
  undefined4 uVar13;
  undefined1 local_14c [256];
  short local_4c;
  short sStack_4a;
  short local_48;
  short sStack_46;
  short local_44;
  short sStack_42;
  char local_3d;
  uint local_3c;
  int local_38;
  char local_31;
  int local_30;
  undefined4 local_2c;
  int local_28;
  int local_24;
  undefined1 *local_20;
  float local_1c;
  short local_14;
  short sStack_12;
  
  bVar5 = false;
  local_3d = '\0';
  local_31 = '\0';
  if ((param_1 < 0) || (999 < param_1)) {
    return 0;
  }
  local_44 = param_1;
  sStack_42 = param_1 >> 0xf;
  local_30 = param_1 * 300;
  DAT_00773ee9 = ((&DAT_0077f644)[param_1 * 0x96] & 4) == 0;
  FUN_00470120("offering mission ");
  FUN_00470150(&DAT_007356e8 + CONCAT22(sStack_42,local_44) * 0x100);
  FUN_00470120(&DAT_0056c1d4);
  local_38 = (int)param_1;
  local_28 = local_38 + 0x80;
  FUN_004701f0(local_28);
  FUN_00470120(&DAT_0056c1d8);
  FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
  sVar10 = (short)local_38 + 4000;
  FUN_004c6d50(&DAT_00774af4,(int)sVar10);
  if (((DAT_0071d2cc != '\0') && (DAT_005914d3 == '\0')) && ((DAT_007354b0 & 1) == 0)) {
    FUN_0049db00(&DAT_0071d2cc,DAT_007354b0 & 2,DAT_007354b0 & 4);
  }
  if (DAT_007354a8 != '\0') {
    FUN_00497430();
    FUN_0046a870();
    FUN_0045d0a0(1);
    FUN_00467e20();
    FUN_004c6d50(&DAT_00774af4,(int)sVar10);
  }
  if ((DAT_00773ee9 == '\0') && (iVar7 = FUN_004eedb0(&DAT_00774af4), iVar7 == 0)) {
    cVar6 = FUN_0043f100((int)param_1);
    if (cVar6 != '\0') {
      return 1;
    }
    return 0xffffffff;
  }
  FUN_004d6070(&DAT_00774af4,&DAT_0056c1dc);
  DAT_00774ae4 = 0;
  if (DAT_007353f0 < 0x80) {
    uVar13 = 0x3f8;
  }
  else {
    uVar13 = 0x3fc;
  }
  DAT_00774ae4 = FUN_004cf760(uVar13,FUN_00447680,FUN_00447170);
  if (DAT_00774ae4 == 0) {
    return 0;
  }
  if (DAT_007353f0 < 0x80) {
    sVar10 = 0;
    do {
      uVar13 = FUN_004b9050(sVar10 + 0x2149);
      iVar7 = (int)sVar10;
      sVar10 = sVar10 + 1;
      (&DAT_007742d8)[iVar7] = uVar13;
    } while (sVar10 < 3);
  }
  else {
    DAT_007742d8 = FUN_004b9050(0x2150);
    DAT_007742dc = 0;
    DAT_007742e0 = 0;
  }
  uVar13 = FUN_004d17b0(DAT_00774ae4,DAT_00596d1c);
  FUN_00461bc0(uVar13);
  FUN_004444f0(1,(int)param_1);
  FUN_004d17a0(DAT_00774ae4);
  FUN_004cf960(DAT_00774ae4,3,&sStack_12,&local_2c,&local_4c);
  DAT_00776afc = (int *)FUN_004bcd90(&local_4c,&local_4c);
  if (DAT_00776afc != (int *)0x0) {
    *(undefined2 *)(*DAT_00776afc + 8) = DAT_00735684;
    *(undefined2 *)(*DAT_00776afc + 10) = DAT_00735686;
    FUN_004b6900((int)*(short *)(*DAT_00776afc + 8));
    thunk_FUN_00873065((int)*(short *)(*DAT_00776afc + 10));
    uVar13 = FUN_004eedb0(&DAT_00774af4,DAT_00776afc);
    FUN_004bce40(&DAT_00774af4,uVar13);
    sVar10 = *(short *)(*DAT_00776afc + 0x1c);
    sVar12 = local_48 - local_4c;
    if (sVar10 < sVar12) {
      if (DAT_007353f0 < 0x80) {
        if (sVar10 < 0x30) {
          sVar10 = 0x30;
        }
        psVar8 = (short *)FUN_004cfd30(DAT_00774ae4);
        local_4c = *psVar8;
        sStack_4a = psVar8[1];
        sStack_46 = psVar8[3];
        sVar10 = (sVar12 - sVar10) + -0x10;
        local_48 = psVar8[2] - sVar10;
        FUN_004d18b0(DAT_00774ae4,(int)(short)(sStack_46 - sStack_4a),
                     (int)(short)(local_48 - local_4c),1);
        local_20 = (undefined1 *)((float)(int)sVar10 * (float)_DAT_00575518 + 0.0);
        local_24 = (int)ROUND((float)local_20);
        local_1c = (float)local_20 - (float)local_24;
        if ((int)local_20 < 0) {
          uVar4 = (ushort)(0 < (int)local_1c);
        }
        else {
          uVar4 = -(ushort)(0x80000000 < (uint)local_1c);
        }
        FUN_004d1a30(DAT_00774ae4,0,(int)(short)((short)local_24 + uVar4),1);
        FUN_004cf960(DAT_00774ae4,1,&sStack_12,&local_2c,&local_4c);
        iVar7 = -(int)sVar10;
        FUN_004b8d50(&local_4c,0,iVar7);
        FUN_004cf9f0(DAT_00774ae4,1,(int)sStack_12,local_2c,&local_4c);
        FUN_004cf960(DAT_00774ae4,2,&sStack_12,&local_2c,&local_4c);
        FUN_004b8d50(&local_4c,0,iVar7);
        FUN_004cf9f0(DAT_00774ae4,2,(int)sStack_12,local_2c,&local_4c);
        FUN_004cf960(DAT_00774ae4,6,&sStack_12,&local_2c,&local_4c);
        FUN_004b8d50(&local_4c,0,iVar7);
        FUN_004cf9f0(DAT_00774ae4,6,(int)sStack_12,local_2c,&local_4c);
        FUN_004cf960(DAT_00774ae4,3,&sStack_12,&local_2c,&local_4c);
        local_48 = local_48 - sVar10;
        FUN_004cf9f0(DAT_00774ae4,3,(int)sStack_12,local_2c,&local_4c);
      }
      FUN_004cf960(DAT_00774ae4,3,&sStack_12,&local_2c,*DAT_00776afc + 0xc);
      FUN_004cf960(DAT_00774ae4,3,&sStack_12,&local_2c,*DAT_00776afc + 0x14);
      FUN_004bce10(DAT_00776afc);
    }
  }
  DAT_007dc0aa = DAT_0056bd88;
  local_20 = &DAT_007dc1aa;
  DAT_007dc1aa = DAT_0056bd88;
  DAT_0077efb8 = (int *)0x0;
  DAT_0077efb8 = (int *)FUN_004ce250(0x6d95736e,(int)(short)local_28);
  if (DAT_0077efb8 == (int *)0x0) {
    local_14c[0] = DAT_0056bd88;
    local_3c = 0xffffffff;
  }
  else {
    FUN_004d6010(&DAT_007dc0aa,*DAT_0077efb8 + 0x75f);
    FUN_004d6010(local_20,*DAT_0077efb8 + 0x77f);
    sVar10 = 0;
    iVar7 = 0;
    puVar11 = &DAT_007dc0aa;
    do {
      uVar1 = (&DAT_007dc0aa)[iVar7];
      iVar9 = FUN_004d6230(uVar1);
      if ((iVar9 < 0x61) || (iVar9 = FUN_004d6230(uVar1), 0x7a < iVar9)) {
        *puVar11 = DAT_0056bd88;
      }
      sVar10 = sVar10 + 1;
      iVar7 = iVar7 + 0x100;
      puVar11 = puVar11 + 0x100;
    } while (sVar10 < 2);
    local_3c = (uint)*(ushort *)(*DAT_0077efb8 + 0x58);
    FUN_004d6010(local_14c,*DAT_0077efb8 + 0x25a);
    FUN_004ce370(DAT_0077efb8);
  }
  iVar7 = FUN_004eedb0(&DAT_007dc0aa);
  if (iVar7 == 0) {
    if (DAT_00773ee9 == '\0') {
      uVar13 = 0x1b;
    }
    else {
      uVar13 = 0x32;
    }
    FUN_004b8ca0(&DAT_007dc0aa,0x96,uVar13);
  }
  else {
    FUN_0046d380(&DAT_007dc0aa);
  }
  iVar7 = FUN_004eedb0(local_20);
  if (iVar7 == 0) {
    FUN_004b8ca0(local_20,0x96,0x33);
  }
  else {
    FUN_0046d380(local_20);
  }
  FUN_004d17a0(DAT_00774ae4);
  FUN_004b6900(0);
  thunk_FUN_00873065(0xc);
  sVar12 = FUN_004bcad0(&DAT_007dc0aa);
  sVar10 = FUN_004bcad0(&DAT_007dc1aa);
  if (sVar10 < sVar12) {
    sVar10 = sVar12;
  }
  sVar10 = sVar10 + 0x28;
  if (sVar10 < 100) {
    sVar10 = 100;
  }
  FUN_004cf960(DAT_00774ae4,1,&sStack_12,&local_2c,&local_4c);
  sStack_46 = sStack_4a + sVar10;
  FUN_004cf9f0(DAT_00774ae4,1,(int)sStack_12,local_2c,&local_4c);
  FUN_004cf960(DAT_00774ae4,2,&sStack_12,&local_2c,&local_4c);
  sStack_4a = sStack_46 - sVar10;
  FUN_004cf9f0(DAT_00774ae4,2,(int)sStack_12,local_2c,&local_4c);
  FUN_004cf960(DAT_00774ae4,6,&sStack_12,&local_2c,&local_4c);
  sStack_4a = (short)((int)(((int)sStack_46 + (int)sStack_4a + 1U) -
                           (uint)((uint)((int)sStack_46 + (int)sStack_4a) < 0x80000000)) >> 1);
  sStack_46 = sStack_4a;
  FUN_004b8dc0(&local_4c,(int)((-(int)sVar10 + 1U) - (uint)((uint)-(int)sVar10 < 0x80000000)) >> 1,0
              );
  FUN_004cf9f0(DAT_00774ae4,6,(int)sStack_12,local_2c,&local_4c);
  DAT_007d5258 = FUN_004d5e10();
  DAT_007d4c0b = 0;
  DAT_007d4c0c = '\x01';
  sVar10 = *(short *)(*DAT_00776afc + 0x10);
  FUN_004bce90(0,0xffffffff,DAT_00776afc);
  if (*(short *)(*DAT_00776afc + 0x10) == sVar10) {
    DAT_007d4c0c = '\0';
  }
  FUN_004bce90(0,1,DAT_00776afc);
  cVar6 = DAT_007d4c0c;
  local_20 = (undefined1 *)(uint)DAT_007d4c0b;
  uVar13 = FUN_004d17b0(DAT_00774ae4);
  FUN_0046e8b0(uVar13);
  FUN_004d17a0(DAT_00774ae4);
  FUN_004b68d0(0xff7f,0);
  FUN_004b6990(PTR_DAT_00575acc);
  FUN_004cfdb0(DAT_00774ae4);
  FUN_00447680();
  FUN_004d17b0(DAT_00774ae4);
  FUN_004d17b0(DAT_00774ae4);
  local_28 = local_38 + 4000;
  local_24 = local_38 + 0x80;
  iVar7 = CONCAT22(sStack_42,local_44) * 0x20;
  do {
    if (DAT_00596d39 != '\0') {
      local_31 = '\x01';
    }
    FUN_00492f10(DAT_00774ae4,FUN_00447170,&local_14,0);
    if (DAT_00773ee9 == '\0') {
      if ((ushort)(local_14 - 1U) < 2) {
        FUN_004b68d0(3,0);
        FUN_004b68d0(5,0);
        FUN_004b68d0(1,0);
        FUN_004b68d0(2,0);
        local_3d = FUN_0043f100((int)param_1);
        FUN_004c6d50(&DAT_00774af4,(int)(short)local_28);
        FUN_004444f0(1,(int)param_1);
        FUN_00447680();
        goto LAB_00443140;
      }
    }
    else {
      if (local_14 == 1) {
        FUN_004b68d0(3,0);
        FUN_004b68d0(5,0);
        FUN_004b68d0(1,0);
        FUN_004b68d0(2,0);
        FUN_004d1890(DAT_00774ae4,0);
        local_3d = FUN_0043f100((int)param_1);
        FUN_00447680();
        FUN_004c6d50(&DAT_00774af4,(int)(short)local_28);
        FUN_004444f0(1,(int)param_1);
        FUN_004d17a0(DAT_00774ae4);
        local_31 = '\x01';
      }
      if (local_14 == 2) {
        if ((short)local_3c != -1) {
          FUN_004d1890(DAT_00774ae4,0);
          FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
          FUN_004c6d50(&DAT_00774af4,(int)(short)local_3c);
          FUN_004444f0(0,0xffffffff);
          FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
          FUN_004982a0(0,0,1);
        }
        FUN_00470220("refusing mission",0,0,(int)(short)local_24,local_14c);
        FUN_00448020(local_14c);
        bVar5 = true;
LAB_00443140:
        local_31 = '\x01';
      }
    }
    if (local_14 == 4) {
      FUN_004b68d0(3,0);
      FUN_004b68d0(5,0);
      FUN_004b68d0(1,0);
      FUN_004b68d0(2,0);
      DAT_007dcf88 = 0xffff;
      DAT_007dc745 = 1;
      if ((*(ushort *)((int)&DAT_0077f644 + local_30) & 0x100) != 0) {
        if (*(short *)(&DAT_00776b04 + iVar7) == -1) {
          if (*(short *)(&DAT_00776b0c + iVar7) != -1) {
            DAT_007dcf88 = *(undefined2 *)
                            (DAT_005912a8 + 0x14 + *(short *)(&DAT_00776b0c + iVar7) * 0x498);
          }
        }
        else {
          DAT_007dcf88 = *(undefined2 *)
                          (DAT_005912a8 + 0x14 + *(short *)(&DAT_00776b04 + iVar7) * 0x498);
        }
      }
      uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6c);
      uVar3 = *(undefined2 *)(DAT_005912a0 + 0x6a);
      DAT_007354a6 = 0;
      FUN_004a3aa0();
      *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar2;
      *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar3;
      DAT_007dcf88 = 0xffff;
      if ((DAT_00773eea == '\0') && (DAT_007354a9 != '\0')) {
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00492c40();
      }
      FUN_004d17a0(DAT_00774ae4);
      FUN_004cfdb0(DAT_00774ae4);
    }
    if (local_14 == 5) {
      FUN_004b68d0(3,0);
      FUN_004b68d0(5,0);
      FUN_004b68d0(1,0);
      FUN_004b68d0(2,0);
      FUN_00499c10();
      if ((DAT_00773eea == '\0') && (DAT_007354a9 != '\0')) {
        FUN_004d17a0(DAT_007d2b78);
        FUN_004cfdb0(DAT_007d2b78);
        FUN_00492c40();
      }
      FUN_004d17a0(DAT_00774ae4);
      FUN_004cfdb0(DAT_00774ae4);
    }
    if (local_14 == 7) {
      sVar10 = 0;
      sVar12 = 0;
      iVar9 = 0;
      do {
        if ((*(char *)(DAT_005914b8 + iVar9) != '\0') &&
           ((*(ushort *)(DAT_005914b8 + 4 + iVar9) & 0x400) == 0)) {
          sVar10 = sVar10 + 1;
        }
        sVar12 = sVar12 + 1;
        iVar9 = iVar9 + 0x14;
      } while (sVar12 < 0x10);
      if (0 < sVar10) {
        FUN_004b68d0(3,0);
        FUN_004b68d0(5,0);
        FUN_004b68d0(1,0);
        FUN_004b68d0(2,0);
        FUN_00446150();
        FUN_004c6d50(&DAT_00774af4,(int)(short)local_28);
        FUN_004444f0(1,(int)param_1);
        if ((DAT_00773eea == '\0') && (DAT_007354a9 != '\0')) {
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00492c40();
        }
        FUN_004d17a0(DAT_00774ae4);
        FUN_004cfdb0(DAT_00774ae4);
      }
    }
    if ((local_14 == 9) && (DAT_007d4c0b != 0)) {
      FUN_00499270(DAT_00774ae4,3,DAT_00776afc,10,1);
    }
    if ((local_14 == 10) && (DAT_007d4c0c != '\0')) {
      FUN_00499270(DAT_00774ae4,3,DAT_00776afc,0xfffffff6,1);
    }
    if (DAT_007d4c0b != (byte)local_20) {
      FUN_004cfc60(DAT_00774ae4,9);
      local_20 = (undefined1 *)(uint)DAT_007d4c0b;
    }
    if (DAT_007d4c0c != cVar6) {
      FUN_004cfc60(DAT_00774ae4,10);
      cVar6 = DAT_007d4c0c;
    }
    if (local_31 != '\0') {
      if (((DAT_0071d2cc != '\0') && (DAT_005914d3 == '\0')) && ((DAT_007354b0 & 1) != 0)) {
        FUN_0049db00(&DAT_0071d2cc,DAT_007354b0 & 2,DAT_007354b0 & 4);
      }
      sVar10 = 0;
      do {
        if ((&DAT_007742d8)[sVar10] != 0) {
          FUN_004b9130((&DAT_007742d8)[sVar10]);
          (&DAT_007742d8)[sVar10] = 0;
        }
        sVar10 = sVar10 + 1;
      } while (sVar10 < 3);
      if (DAT_00776afc != (int *)0x0) {
        FUN_004bcf80(DAT_00776afc);
      }
      cVar6 = FUN_00469d10((int)DAT_00591536);
      while (cVar6 != '\0') {
        FUN_0046e840();
        cVar6 = FUN_00469d10((int)DAT_00591536);
      }
      FUN_0046e8e0(DAT_00774ae4);
      DAT_00774ae4 = 0;
      if (DAT_007354a8 != '\0') {
        if (DAT_007354a9 != '\0') {
          FUN_00497430();
        }
        FUN_0045d0a0(1);
        FUN_00467e20();
      }
      FUN_004b68d0(7,0);
      if (!bVar5) {
        if (local_3d != '\0') {
          return 1;
        }
        return 0xffffffff;
      }
      return 0;
    }
  } while( true );
}

