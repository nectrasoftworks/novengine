/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00499c10
 * Entry: 00499c10
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00499c10(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  bool bVar4;
  char cVar5;
  undefined4 uVar6;
  short *psVar7;
  short sVar8;
  int iVar9;
  short sVar10;
  short sVar11;
  undefined *puVar12;
  undefined1 local_150 [256];
  undefined1 local_50 [8];
  undefined1 auStack_48 [8];
  short sStack_40;
  short local_3e;
  short local_3c;
  short local_3a;
  short local_38 [2];
  short local_34;
  short local_2e;
  undefined4 uStack_2c;
  undefined4 local_28;
  short local_22;
  float local_20;
  float local_1c;
  undefined1 *local_14;
  
  bVar4 = false;
  if (DAT_007354a8 != '\0') {
    return;
  }
  if ((byte)((byte)((ushort)((ushort)NAN(*(float *)(DAT_005912a0 + 0x50)) << 10) >> 8) |
            (byte)((ushort)((ushort)(*(float *)(DAT_005912a0 + 0x50) == 0.0) << 0xe) >> 8)) != 0x40)
  {
    return;
  }
  if (_DAT_00575990 < *(float *)(DAT_005912a0 + 0x3c)) {
    return;
  }
  if ((DAT_00596d32 == '\0') && (DAT_00596d33 == '\0')) {
    FUN_00462ec0();
    DAT_007d4ba4 = 1;
    DAT_007d2b94 = 0;
    DAT_007d2b94 = FUN_004cf760(0x3f9,FUN_0049a540,&LAB_0049a3a0);
    if (DAT_007d2b94 != 0) {
      sVar10 = 0;
      do {
        uVar6 = FUN_004b9050(sVar10 + 0x2146);
        iVar9 = (int)sVar10;
        sVar10 = sVar10 + 1;
        (&DAT_007d4be0)[iVar9] = uVar6;
      } while (sVar10 < 3);
      FUN_004d17a0(DAT_007d2b94);
      FUN_0049c050();
      psVar7 = (short *)FUN_004cfd30(DAT_007d2b94);
      uStack_2c._0_2_ = *psVar7;
      uStack_2c._2_2_ = 0;
      sVar10 = psVar7[1];
      sVar1 = psVar7[2];
      sVar2 = psVar7[3];
      FUN_004cf960(DAT_007d2b94,6,&local_22,&local_28,local_38);
      FUN_004cf960(DAT_007d2b94,1,&local_22,&local_28,local_50);
      local_14 = auStack_48;
      FUN_004cf960(DAT_007d2b94,7,&local_22,&local_28,local_14);
      DAT_007d5254 = (int *)FUN_004bcd90(local_38,local_38);
      *(undefined2 *)(*DAT_007d5254 + 8) = DAT_00735684;
      *(undefined2 *)(*DAT_007d5254 + 10) = DAT_00735686;
      FUN_004b6900((int)*(short *)(*DAT_007d5254 + 8));
      thunk_FUN_00873065((int)*(short *)(*DAT_007d5254 + 10));
      sVar11 = -1;
      sVar8 = 0;
      puVar12 = &DAT_007d5278;
      do {
        uVar6 = FUN_004eedb0(puVar12,DAT_007d5254);
        FUN_004bce40(puVar12,uVar6);
        FUN_004bce10(DAT_007d5254);
        if ((sVar11 < *(short *)(*DAT_007d5254 + 0x1c)) || (sVar11 < 1)) {
          sVar11 = *(short *)(*DAT_007d5254 + 0x1c);
        }
        sVar8 = sVar8 + 1;
        puVar12 = puVar12 + 0x1000;
      } while (sVar8 < 3);
      FUN_004bcf80(DAT_007d5254);
      if ((short)(local_34 - local_38[0]) < sVar11) {
        sStack_40 = (short)uStack_2c;
        sVar11 = (sVar11 - (local_34 - local_38[0])) + 4;
        local_3c = sVar1 + sVar11;
        local_3e = sVar10;
        local_3a = sVar2;
        FUN_004d18b0(DAT_007d2b94,(int)(short)(sVar2 - sVar10),
                     (int)(short)(local_3c - (short)uStack_2c),1);
        local_20 = 0.0 - (float)(int)sVar11 * (float)_DAT_00575940;
        uStack_2c = (int)ROUND(local_20);
        local_1c = local_20 - (float)uStack_2c;
        if ((int)local_20 < 0) {
          uVar3 = (ushort)(0 < (int)local_1c);
        }
        else {
          uVar3 = -(ushort)(0x80000000 < (uint)local_1c);
        }
        FUN_004d1a30(DAT_007d2b94,0,(int)(short)((short)uStack_2c + uVar3),1);
        FUN_004b8d50(&sStack_40,0,(int)sVar11);
        FUN_004cf960(DAT_007d2b94,1,&local_22,&local_28,local_50);
        FUN_004cf9f0(DAT_007d2b94,1,(int)local_22,local_28,&sStack_40);
        FUN_004cf960(DAT_007d2b94,7,&local_22,&local_28,local_14);
        FUN_004b8d50(&sStack_40,0,(int)sVar11);
        FUN_004cf9f0(DAT_007d2b94,7,(int)local_22,local_28,&sStack_40);
        local_3c = local_34 + sVar11;
        FUN_004cf960(DAT_007d2b94,6,&local_22,&local_28,local_38);
        FUN_004cf9f0(DAT_007d2b94,6,(int)local_22,local_28,&sStack_40);
      }
      uVar6 = FUN_004d17b0(DAT_007d2b94,DAT_00596d1c);
      FUN_00461bc0(uVar6);
      uVar6 = FUN_004d17b0(DAT_007d2b94);
      FUN_0046e8b0(uVar6);
      FUN_004d17a0(DAT_007d2b94);
      FUN_004b68d0(0xff7f,0);
      FUN_004cfdb0(DAT_007d2b94);
      FUN_0049a540();
      FUN_004d17b0(DAT_007d2b94);
      FUN_004d17b0(DAT_007d2b94);
      do {
        if (DAT_00596d39 != '\0') {
          bVar4 = true;
        }
        FUN_00492f10(DAT_007d2b94,&LAB_0049a3a0,&local_2e,0);
        if (local_2e == 1) {
          bVar4 = true;
        }
        if ((1 < local_2e) && (local_2e < 6)) {
          DAT_007d4ba4 = local_2e + -1;
          FUN_004cfdb0(DAT_007d2b94);
        }
        if ((local_2e == 7) && (DAT_007d4ba4 == 2)) {
          cVar5 = FUN_0046f140();
          if (cVar5 != '\0') {
            FUN_004b8ca0(local_150,0x7d2,0x123);
            cVar5 = FUN_004977d0(local_150);
            if (cVar5 != '\0') {
              FUN_0041f330(1);
              bVar4 = true;
            }
          }
          FUN_004cfdb0(DAT_007d2b94);
        }
      } while (!bVar4);
      FUN_00477c70(DAT_00596d10);
      cVar5 = FUN_00469d10((int)DAT_00591518);
      while (cVar5 != '\0') {
        FUN_0046e840();
        cVar5 = FUN_00469d10((int)DAT_00591518);
      }
      FUN_0046e8e0(DAT_007d2b94);
      DAT_007d2b94 = 0;
      sVar10 = 0;
      do {
        if ((&DAT_007d4be0)[sVar10] != 0) {
          FUN_004b9130((&DAT_007d4be0)[sVar10]);
          (&DAT_007d4be0)[sVar10] = 0;
        }
        sVar10 = sVar10 + 1;
      } while (sVar10 < 3);
      FUN_00477c70(DAT_00596d10);
      FUN_004b68d0(7,0);
      return;
    }
    return;
  }
  return;
}

