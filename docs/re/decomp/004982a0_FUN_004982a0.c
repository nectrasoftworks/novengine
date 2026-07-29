/* FindDialogIds auto-export 004982a0 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004982a0(char param_1,char param_2,char param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  short sVar4;
  int iVar5;
  undefined4 uVar6;
  short *psVar7;
  char cVar8;
  short sVar9;
  undefined4 local_30;
  short local_2c;
  short sStack_2a;
  char local_26;
  float local_24;
  float local_20;
  short local_1a;
  uint local_18;
  undefined4 local_14;
  short local_e;
  
  local_26 = '\0';
  if ((((param_3 != '\0') && (DAT_005914d3 == '\0')) && (DAT_0071d2cc != '\0')) &&
     ((DAT_007354b0 & 1) == 0)) {
    FUN_0049db00(&DAT_0071d2cc,DAT_007354b0 & 2,DAT_007354b0 & 4);
  }
  iVar5 = FUN_004eedb0(&DAT_00731b0c);
  if (iVar5 == 0) {
    uVar6 = 0;
    if (DAT_007354a8 != '\0') {
      if (DAT_00596d38 == '\0') {
        FUN_00497430();
        uVar6 = FUN_0045d0a0(1);
      }
      else if (DAT_007d1fa6 == '\0') {
        DAT_007d255c = 1;
        uVar6 = FUN_004873b0(1);
      }
      else {
        FUN_0046f8e0(&DAT_00597950);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_004b6b90(&DAT_00597954);
        FUN_00477c70(DAT_00596d10);
        FUN_004b6990(PTR_DAT_00575acc);
        uVar6 = FUN_004bba90(DAT_00596d1c);
        uVar6 = FUN_004b6b90(uVar6);
      }
      if (DAT_007d1fa6 == '\0') {
        uVar6 = FUN_00467e20();
      }
    }
    return uVar6;
  }
  FUN_004d6070(&DAT_00731b0c,&DAT_0056d0d8);
  DAT_007d2b80 = 0;
  if ((DAT_007353f0 < 0x80) || (param_3 == '\0')) {
    DAT_007d2b80 = FUN_004cf760(0xbbb,FUN_00499870,&LAB_00499440);
    DAT_007353f0 = -1;
  }
  else {
    DAT_007d2b80 = FUN_004cf760(0xbbc,FUN_00499870,&LAB_00499440);
  }
  if (DAT_007d2b80 != 0) {
    if ((DAT_007353f0 < 0x80) || (param_3 == '\0')) {
      sVar4 = 0;
      do {
        uVar6 = FUN_004b9050(sVar4 + 0x214c);
        iVar5 = (int)sVar4;
        sVar4 = sVar4 + 1;
        (&DAT_007d4bec)[iVar5] = uVar6;
      } while (sVar4 < 3);
    }
    else {
      DAT_007d4bec = FUN_004b9050(0x214f);
      DAT_007d4bf0 = 0;
      DAT_007d4bf4 = 0;
    }
    FUN_004d17a0(DAT_007d2b80);
    FUN_004cf960(DAT_007d2b80,3,&local_e,&local_14,&local_30);
    DAT_007d5254 = (int *)FUN_004bcd90(&local_30,&local_30);
    *(undefined2 *)(*DAT_007d5254 + 8) = DAT_00735684;
    *(undefined2 *)(*DAT_007d5254 + 10) = DAT_00735686;
    FUN_004b6900((int)*(short *)(*DAT_007d5254 + 8));
    thunk_FUN_00873065((int)*(short *)(*DAT_007d5254 + 10));
    uVar6 = FUN_004eedb0(&DAT_00731b0c,DAT_007d5254);
    FUN_004bce40(&DAT_00731b0c,uVar6);
    sVar4 = FUN_004bcc70(*(undefined4 *)*DAT_007d5254,((undefined4 *)*DAT_007d5254)[1],
                         (int)sStack_2a - (int)local_30._2_2_);
    FUN_004cf960(DAT_007d2b80,3,&local_e,&local_14,&local_30);
    sVar9 = (short)_local_2c - (short)local_30;
    if ((sVar4 < sVar9) && (DAT_007353f0 < 0x80)) {
      if (sVar4 < 0x30) {
        sVar4 = 0x30;
      }
      psVar7 = (short *)FUN_004cfd30(DAT_007d2b80);
      local_30 = *(undefined4 *)psVar7;
      sStack_2a = psVar7[3];
      sVar4 = (sVar9 - sVar4) + -0x10;
      local_2c = psVar7[2] - sVar4;
      FUN_004d18b0(DAT_007d2b80,(int)(short)(sStack_2a - psVar7[1]),(int)(short)(local_2c - *psVar7)
                   ,1);
      local_24 = (float)(int)sVar4 * (float)_DAT_005759a8 + 0.0;
      local_18 = (uint)ROUND(local_24);
      local_20 = local_24 - (float)(int)local_18;
      if ((int)local_24 < 0) {
        uVar3 = (ushort)(0 < (int)local_20);
      }
      else {
        uVar3 = -(ushort)(0x80000000 < (uint)local_20);
      }
      FUN_004d1a30(DAT_007d2b80,0,(int)(short)((short)local_18 + uVar3),1);
      FUN_004cf960(DAT_007d2b80,1,&local_e,&local_14,&local_30);
      iVar5 = -(int)sVar4;
      FUN_004b8d50(&local_30,0,iVar5);
      FUN_004cf9f0(DAT_007d2b80,1,(int)local_e,local_14,&local_30);
      FUN_004cf960(DAT_007d2b80,5,&local_e,&local_14,&local_30);
      FUN_004b8d50(&local_30,0,iVar5);
      FUN_004cf9f0(DAT_007d2b80,5,(int)local_e,local_14,&local_30);
      FUN_004cf960(DAT_007d2b80,6,&local_e,&local_14,&local_30);
      FUN_004b8d50(&local_30,0,iVar5);
      FUN_004cf9f0(DAT_007d2b80,6,(int)local_e,local_14,&local_30);
      FUN_004cf960(DAT_007d2b80,3,&local_e,&local_14,&local_30);
      _local_2c = CONCAT22(sStack_2a,local_2c - sVar4);
      FUN_004cf9f0(DAT_007d2b80,3,(int)local_e,local_14,&local_30);
      FUN_004cf960(DAT_007d2b80,3,&local_e,&local_14,*DAT_007d5254 + 0xc);
      FUN_004cf960(DAT_007d2b80,3,&local_e,&local_14,*DAT_007d5254 + 0x14);
      FUN_004bce10(DAT_007d5254);
    }
    FUN_00497430();
    uVar6 = FUN_004d17b0(DAT_007d2b80,DAT_00596d1c);
    FUN_00461bc0(uVar6);
    uVar6 = FUN_004d17b0(DAT_007d2b80);
    FUN_0046e8b0(uVar6);
    FUN_004d17a0(DAT_007d2b80);
    DAT_007d5258 = FUN_004d5e10();
    FUN_004b68d0(0xff7f,0);
    DAT_007d4c0b = 0;
    DAT_007d4c0c = '\x01';
    sVar4 = *(short *)(*DAT_007d5254 + 0x10);
    FUN_004bce90(0,0xffffffff,DAT_007d5254);
    if (*(short *)(*DAT_007d5254 + 0x10) == sVar4) {
      DAT_007d4c0c = '\0';
    }
    FUN_004bce90(0,1,DAT_007d5254);
    cVar8 = DAT_007d4c0c;
    local_18 = (uint)DAT_007d4c0b;
    FUN_00499870();
    FUN_004d17b0(DAT_007d2b80);
    FUN_004d17b0(DAT_007d2b80);
    FUN_0046ba10();
    if (DAT_00596d38 != '\0') {
      if (DAT_007d1fa6 == '\0') {
        DAT_007d255c = 1;
        FUN_004873b0(1);
      }
      else {
        FUN_0046f8e0(&DAT_00597950);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_004b6b90(&DAT_00597954);
        FUN_00477c70(DAT_00596d10);
        FUN_004b6990(PTR_DAT_00575acc);
        uVar6 = FUN_004bba90(DAT_00596d1c);
        FUN_004b6b90(uVar6);
      }
    }
    if (DAT_007354a8 != '\0') {
      if (DAT_00596d38 == '\0') {
        FUN_0045d0a0(1);
      }
      else if (DAT_007d1fa6 == '\0') {
        DAT_007d255c = 1;
        FUN_004873b0(1);
      }
      else {
        FUN_0046f8e0(&DAT_00597950);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_004b6b90(&DAT_00597954);
        FUN_00477c70(DAT_00596d10);
        FUN_004b6990(PTR_DAT_00575acc);
        uVar6 = FUN_004bba90(DAT_00596d1c);
        FUN_004b6b90(uVar6);
      }
      FUN_00467e20();
    }
    do {
      DAT_007d4c0b = *(short *)(*DAT_007d5254 + 0xc) < *(short *)(*DAT_007d5254 + 0x14);
      if (DAT_00596d39 != '\0') {
        local_26 = '\x01';
      }
      FUN_00492f10(DAT_007d2b80,&LAB_00499440,&local_1a,0);
      if (local_1a == 1) {
        local_26 = '\x01';
      }
      if ((local_1a == 5) && (DAT_007d4c0b != 0)) {
        FUN_00499270(DAT_007d2b80,3,DAT_007d5254,10,1);
      }
      if ((local_1a == 6) && (DAT_007d4c0c != '\0')) {
        FUN_00499270(DAT_007d2b80,3,DAT_007d5254,0xfffffff6,1);
      }
      if ((local_1a == 4) && (param_1 != '\0')) {
        uVar1 = *(undefined2 *)(DAT_005912a0 + 0x6c);
        uVar2 = *(undefined2 *)(DAT_005912a0 + 0x6a);
        DAT_007354a6 = 0;
        FUN_004a3aa0();
        *(undefined2 *)(DAT_005912a0 + 0x6c) = uVar1;
        *(undefined2 *)(DAT_005912a0 + 0x6a) = uVar2;
        if (DAT_007d2b78 != 0) {
          FUN_004d17a0(DAT_007d2b78);
          FUN_004cfdb0(DAT_007d2b78);
          FUN_00492c40();
        }
        if (param_2 != '\0') {
          FUN_004d17a0(DAT_00774ae4);
          FUN_004cfdb0(DAT_00774ae4);
        }
        FUN_004d17a0(DAT_007d2b80);
        FUN_004cfdb0(DAT_007d2b80);
        FUN_00499870();
      }
      FUN_004d17a0(DAT_007d2b80);
      if (DAT_007d4c0b != (byte)local_18) {
        FUN_004cfc60(DAT_007d2b80,5);
        local_18 = (uint)DAT_007d4c0b;
      }
      if (DAT_007d4c0c != cVar8) {
        FUN_004cfc60(DAT_007d2b80,6);
        cVar8 = DAT_007d4c0c;
      }
    } while (local_26 == '\0');
    sVar4 = 0;
    do {
      if ((&DAT_007d4bec)[sVar4] != 0) {
        FUN_004b9130((&DAT_007d4bec)[sVar4]);
        (&DAT_007d4bec)[sVar4] = 0;
      }
      sVar4 = sVar4 + 1;
    } while (sVar4 < 3);
    FUN_004bcf80(DAT_007d5254);
    FUN_00477c70(DAT_00596d10);
    FUN_0046e8e0(DAT_007d2b80);
    DAT_007d2b80 = 0;
    if (DAT_00596d38 == '\0') {
      uVar6 = FUN_00497430();
    }
    else if (DAT_007d1fa6 == '\0') {
      DAT_007d255c = 1;
      uVar6 = FUN_004873b0(1);
    }
    else {
      FUN_0046f8e0(&DAT_00597950);
      FUN_004b6990(PTR_DAT_00575acc);
      FUN_004b6b90(&DAT_00597954);
      FUN_00477c70(DAT_00596d10);
      FUN_004b6990(PTR_DAT_00575acc);
      uVar6 = FUN_004bba90(DAT_00596d1c);
      uVar6 = FUN_004b6b90(uVar6);
    }
    if ((((DAT_0071d2cc != '\0') && (DAT_005914d3 == '\0')) && ((DAT_007354b0 & 1) != 0)) &&
       (uVar6 = FUN_0049db00(&DAT_0071d2cc,DAT_007354b0 & 2,DAT_007354b0 & 4), DAT_007354a8 != '\0')
       ) {
      if (DAT_00596d38 == '\0') {
        FUN_00497430();
        FUN_0045d0a0(1);
      }
      else if (DAT_007d1fa6 == '\0') {
        DAT_007d255c = 1;
        FUN_004873b0(1);
      }
      else {
        FUN_0046f8e0(&DAT_00597950);
        FUN_004b6990(PTR_DAT_00575acc);
        FUN_004b6b90(&DAT_00597954);
        FUN_00477c70(DAT_00596d10);
        FUN_004b6990(PTR_DAT_00575acc);
        uVar6 = FUN_004bba90(DAT_00596d1c);
        FUN_004b6b90(uVar6);
      }
      uVar6 = FUN_00467e20();
    }
    return uVar6;
  }
  return 0;
}

