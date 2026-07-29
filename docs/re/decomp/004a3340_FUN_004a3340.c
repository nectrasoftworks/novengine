/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004a3340
 * Entry: 004a3340
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004a3340(undefined4 param_1,short *param_2,int param_3,short param_4,short param_5,
                 undefined4 param_6)

{
  char cVar1;
  short sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  short sVar6;
  short local_2c;
  short sStack_2a;
  short local_28;
  short sStack_26;
  short local_24;
  short local_22;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  short local_18;
  short local_16;
  undefined4 local_14;
  
  if (param_4 == 0) {
    if (param_5 == 0) {
      sVar2 = 0;
    }
    else {
      sVar2 = 1;
    }
  }
  else {
    sVar2 = 2;
  }
  FUN_004b8aa0(&local_14);
  if (param_4 == -3) {
    FUN_0046f8e0(&DAT_00597950);
    FUN_004b6990(PTR_DAT_00575acc);
    FUN_004b9070(param_6,param_2);
    FUN_004b8a90(local_14);
    FUN_004b6990(PTR_DAT_00575acc);
    uVar3 = FUN_004b9160(param_1);
    uVar3 = FUN_004b8a70(local_14,param_2,param_2,0,uVar3);
    uVar3 = FUN_0046f940(&DAT_00597950,uVar3);
    FUN_004b8530(uVar3);
  }
  else {
    FUN_0046f8e0(&DAT_007d8298);
    FUN_004b6990(PTR_DAT_00575acc);
    local_2c = *param_2;
    sStack_2a = param_2[1];
    local_28 = param_2[2];
    sStack_26 = param_2[3];
    local_1a = sStack_2a;
    local_18 = local_28;
    local_16 = sStack_26;
    local_1c = local_2c;
    FUN_004b8d50(&local_2c,-(int)sStack_2a,-(int)local_2c);
    FUN_004b8d50(&local_1c,-(int)local_1a,-(int)local_1c);
    uVar3 = FUN_0046f940(&DAT_007d8298,param_2,&local_2c,0,0);
    uVar3 = FUN_0046f940(&DAT_00597950,uVar3);
    FUN_004b8530(uVar3);
    if ((ushort)(param_4 + 1U) < 2) {
      iVar5 = (int)sVar2;
      local_24 = (&DAT_007d8362)[iVar5 * 0xc];
      local_1e = (&DAT_007d8368)[iVar5 * 0xc];
      _local_22 = CONCAT22((&DAT_007d8366)[iVar5 * 0xc],(&DAT_007d8364)[iVar5 * 0xc]);
      FUN_004b8d50(&local_24,-(int)(short)(&DAT_007d8364)[iVar5 * 0xc],-(int)local_24);
      FUN_004b8d50(&local_24,(int)sStack_2a,(int)local_2c);
      _local_22 = CONCAT22(local_28,local_22);
      uVar3 = FUN_0046f940(&DAT_007d8298,&DAT_007d8362 + iVar5 * 0xc,&DAT_007d8362 + iVar5 * 0xc,
                           &local_24);
      uVar3 = FUN_0046f940(&DAT_007d82b0,uVar3);
      uVar3 = FUN_0046f940(&DAT_007d82a4,uVar3);
      FUN_00873279(uVar3);
      iVar4 = iVar5 * 3 + 2;
      local_24 = (&DAT_007d8362)[iVar4 * 4];
      local_1a = local_1e;
      local_1e = (&DAT_007d8368)[iVar4 * 4];
      _local_22 = CONCAT22((&DAT_007d8366)[iVar4 * 4],(&DAT_007d8364)[iVar4 * 4]);
      FUN_004b8d50(&local_24,-(int)(short)(&DAT_007d8364)[iVar4 * 4],-(int)local_24);
      FUN_004b8d50(&local_24,(int)sStack_26 - (int)local_1e,(int)local_2c);
      _local_22 = CONCAT22(local_28,local_22);
      uVar3 = FUN_0046f940(&DAT_007d8298,&DAT_007d8362 + iVar4 * 4,&DAT_007d8362 + iVar4 * 4,
                           &local_24);
      uVar3 = FUN_0046f940(&DAT_007d82b0,uVar3);
      uVar3 = FUN_0046f940(&DAT_007d82a4,uVar3);
      FUN_00873310(uVar3);
      local_16 = (short)_local_22;
      uVar3 = FUN_0046f940(&DAT_007d8298,&DAT_007d8362 + (iVar5 * 3 + 1) * 4,&local_1c,0,0);
      uVar3 = FUN_0046f940(&DAT_007d82a4,uVar3);
      FUN_004b8530(uVar3);
      FUN_004b6990(&DAT_007d8350 + sVar2 * 6);
      cVar1 = *(char *)(param_3 + 1);
      if (cVar1 == '^') {
        sVar6 = (short)(((int)local_28 - (int)local_2c) / 10);
        FUN_004ba320(2,2);
        thunk_FUN_008734e5((int)(short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                             (uint)((uint)((int)sStack_26 + (int)sStack_2a) <
                                                   0x80000000)) >> 1),
                           (int)(short)((short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                                     (uint)((uint)((int)local_2c + (int)local_28) <
                                                           0x80000000)) >> 1) - sVar6));
        sVar2 = sVar6 * 2;
        FUN_004b9790((int)(short)(sVar6 * -2),(int)sVar2);
        thunk_FUN_008734e5((int)(short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                             (uint)((uint)((int)sStack_26 + (int)sStack_2a) <
                                                   0x80000000)) >> 1),
                           (int)(short)((short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                                     (uint)((uint)((int)local_2c + (int)local_28) <
                                                           0x80000000)) >> 1) - sVar6));
        FUN_004b9790((int)sVar2,(int)sVar2);
        FUN_004ba320(1,1);
      }
      else if (cVar1 == '&') {
        sVar2 = (short)(((int)local_28 - (int)local_2c) / 10);
        FUN_004ba320(2,2);
        thunk_FUN_008734e5((int)(short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                             (uint)((uint)((int)sStack_26 + (int)sStack_2a) <
                                                   0x80000000)) >> 1),
                           (int)(short)((short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                                     (uint)((uint)((int)local_2c + (int)local_28) <
                                                           0x80000000)) >> 1) + sVar2));
        sVar6 = sVar2 * -2;
        FUN_004b9790((int)sVar6,(int)sVar6);
        thunk_FUN_008734e5((int)(short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                             (uint)((uint)((int)sStack_26 + (int)sStack_2a) <
                                                   0x80000000)) >> 1),
                           (int)(short)((short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                                     (uint)((uint)((int)local_2c + (int)local_28) <
                                                           0x80000000)) >> 1) + sVar2));
        FUN_004b9790((int)(short)(sVar2 * 2),(int)sVar6);
        FUN_004ba320(1,1);
      }
      else if (cVar1 == '+') {
        iVar5 = (int)local_2c;
        iVar4 = (int)local_28;
        FUN_004ba320(2,2);
        sVar2 = (short)((int)((iVar4 - iVar5) + (iVar4 - iVar5 >> 0x1f & 7U)) >> 3);
        thunk_FUN_008734e5((int)(short)((short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                                     (uint)((uint)((int)sStack_26 + (int)sStack_2a)
                                                           < 0x80000000)) >> 1) - sVar2),
                           (int)(short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                             (uint)((uint)((int)local_2c + (int)local_28) <
                                                   0x80000000)) >> 1));
        FUN_004b9790((int)(short)(sVar2 * 2),0);
        thunk_FUN_008734e5((int)(short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                             (uint)((uint)((int)sStack_26 + (int)sStack_2a) <
                                                   0x80000000)) >> 1),
                           (int)(short)((short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                                     (uint)((uint)((int)local_2c + (int)local_28) <
                                                           0x80000000)) >> 1) - sVar2));
        FUN_004b9790(0,(int)(short)(sVar2 * 2));
        FUN_004ba320(1,1);
      }
      else if (cVar1 == '-') {
        sVar2 = (short)(((int)local_28 - (int)local_2c) / 9);
        FUN_004ba320(2,2);
        thunk_FUN_008734e5((int)(short)((short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                                     (uint)((uint)((int)sStack_26 + (int)sStack_2a)
                                                           < 0x80000000)) >> 1) - sVar2),
                           (int)(short)((int)(((int)local_2c + (int)local_28 + 1U) -
                                             (uint)((uint)((int)local_2c + (int)local_28) <
                                                   0x80000000)) >> 1));
        FUN_004b9790((int)(short)(sVar2 * 2),0);
        FUN_004ba320(1,1);
      }
      else {
        FUN_004b6900((int)DAT_0073567c);
        thunk_FUN_00873065((int)DAT_0073567e);
        sVar2 = FUN_004bcad0(param_3,(int)(short)((short)((int)(((int)local_28 + (int)local_2c + 1U)
                                                               - (uint)((uint)((int)local_28 +
                                                                              (int)local_2c) <
                                                                       0x80000000)) >> 1) + 5));
        FUN_008733a7((int)(short)((short)((int)(((int)sStack_26 + (int)sStack_2a + 1U) -
                                               (uint)((uint)((int)sStack_26 + (int)sStack_2a) <
                                                     0x80000000)) >> 1) -
                                 (short)((int)(((int)sVar2 + 1U) -
                                              (uint)((uint)(int)sVar2 < 0x80000000)) >> 1)));
        FUN_004bca90(param_3);
      }
    }
    FUN_004b8a90(local_14);
    FUN_004b6990(PTR_DAT_00575acc);
    uVar3 = FUN_004b9160(param_1);
    uVar3 = FUN_004b8a70(local_14,&local_2c,param_2,0,uVar3);
    uVar3 = FUN_0046f940(&DAT_007d8298,uVar3);
    FUN_004b8530(uVar3);
  }
  return;
}

