/* FindDialogIds auto-export 0048b280 */
/* DO NOT paste into novengine */

void FUN_0048b280(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  bool bVar3;
  bool bVar4;
  char cVar5;
  undefined4 uVar6;
  int iVar7;
  short sVar8;
  short local_96;
  undefined1 auStack_94 [2];
  undefined1 auStack_92 [2];
  undefined1 auStack_90 [2];
  undefined1 auStack_8e [2];
  undefined1 auStack_8c [2];
  undefined1 auStack_8a [2];
  undefined1 auStack_88 [2];
  undefined4 auStack_86 [13];
  undefined1 auStack_50 [2];
  undefined1 auStack_4e [2];
  undefined1 auStack_4c [2];
  undefined1 auStack_4a [2];
  undefined1 auStack_48 [2];
  undefined1 auStack_46 [2];
  undefined1 auStack_44 [2];
  undefined4 auStack_42 [13];
  
  DAT_007d1f58 = 0;
  DAT_007d1f58 = FUN_004cf760(0xfa2,FUN_0048b860,FUN_0048b6d0);
  if (DAT_007d1f58 == 0) {
    return;
  }
  FUN_00466850();
  if (DAT_00596d1c != 0) {
    uVar6 = FUN_004d17b0(DAT_007d1f58,DAT_00596d1c);
    FUN_00461bc0(uVar6);
  }
  uVar6 = FUN_004d17b0(DAT_007d1f58);
  FUN_004b8ab0(uVar6);
  FUN_004d17b0(DAT_007d1f58);
  FUN_004d17a0(DAT_007d1f58);
  FUN_004cfdb0(DAT_007d1f58);
  DAT_007d1f10 = FUN_004b9050(0x8b);
  bVar3 = false;
  FUN_0048b860();
  do {
    if (DAT_00596d39 != '\0') {
      bVar3 = true;
    }
    FUN_00492f10(DAT_007d1f58,FUN_0048b6d0,&local_96,0);
    if (local_96 == 1) {
      bVar4 = false;
      sVar8 = 0;
      do {
        cVar5 = FUN_00466c10((int)(short)(&DAT_00734bc8)[sVar8],(int)sVar8);
        if (cVar5 != '\0') {
          DAT_007d1f3c = sVar8;
          FUN_004cfdb0(DAT_007d1f58);
          FUN_004bc300(0);
          bVar4 = true;
          break;
        }
        sVar8 = sVar8 + 1;
      } while (sVar8 < 0x22);
      if (!bVar4) {
        FUN_00466a30();
        bVar3 = true;
        FUN_004c7820();
      }
    }
    if (local_96 == 2) {
      bVar3 = true;
    }
    if (local_96 == 3) {
      FUN_00466850();
      sVar8 = 0;
      do {
        iVar7 = (int)sVar8;
        uVar1 = (&DAT_00734bca)[iVar7];
        *(undefined2 *)(auStack_94 + iVar7 * 2) = (&DAT_00734bc8)[iVar7];
        uVar2 = (&DAT_00734bcc)[iVar7];
        *(undefined2 *)(auStack_94 + iVar7 * 2 + 2) = uVar1;
        uVar1 = (&DAT_00734bce)[iVar7];
        *(undefined2 *)(auStack_90 + iVar7 * 2) = uVar2;
        uVar2 = (&DAT_00734bd0)[iVar7];
        *(undefined2 *)(auStack_90 + iVar7 * 2 + 2) = uVar1;
        uVar1 = (&DAT_00734bd2)[iVar7];
        *(undefined2 *)(auStack_8c + iVar7 * 2) = uVar2;
        *(undefined2 *)(auStack_8c + iVar7 * 2 + 2) = uVar1;
        uVar1 = (&DAT_00734bd6)[iVar7];
        sVar8 = sVar8 + 8;
        *(undefined2 *)(auStack_88 + iVar7 * 2) = (&DAT_00734bd4)[iVar7];
        *(undefined2 *)(auStack_88 + iVar7 * 2 + 2) = uVar1;
      } while (sVar8 < 0x1a);
      iVar7 = (int)sVar8;
      uVar1 = (&DAT_00734bca)[iVar7];
      *(undefined2 *)(auStack_94 + iVar7 * 2) = (&DAT_00734bc8)[iVar7];
      *(undefined2 *)(auStack_94 + iVar7 * 2 + 2) = uVar1;
      FUN_004b4400();
      FUN_00466850();
      sVar8 = 0;
      do {
        iVar7 = (int)sVar8;
        uVar1 = (&DAT_00734bc8)[iVar7];
        (&DAT_00734bc8)[iVar7] = (short)*(undefined4 *)(auStack_94 + iVar7 * 2);
        uVar6 = *(undefined4 *)(auStack_94 + iVar7 * 2 + 2);
        *(undefined2 *)(auStack_50 + iVar7 * 2) = uVar1;
        uVar1 = (&DAT_00734bca)[iVar7];
        (&DAT_00734bca)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_90 + iVar7 * 2);
        *(undefined2 *)(auStack_50 + iVar7 * 2 + 2) = uVar1;
        uVar1 = (&DAT_00734bcc)[iVar7];
        (&DAT_00734bcc)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_90 + iVar7 * 2 + 2);
        *(undefined2 *)(auStack_4c + iVar7 * 2) = uVar1;
        uVar1 = (&DAT_00734bce)[iVar7];
        (&DAT_00734bce)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_8c + iVar7 * 2);
        *(undefined2 *)(auStack_4c + iVar7 * 2 + 2) = uVar1;
        uVar1 = (&DAT_00734bd0)[iVar7];
        (&DAT_00734bd0)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_8c + iVar7 * 2 + 2);
        *(undefined2 *)(auStack_48 + iVar7 * 2) = uVar1;
        uVar1 = (&DAT_00734bd2)[iVar7];
        (&DAT_00734bd2)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_88 + iVar7 * 2);
        *(undefined2 *)(auStack_48 + iVar7 * 2 + 2) = uVar1;
        uVar1 = (&DAT_00734bd4)[iVar7];
        (&DAT_00734bd4)[iVar7] = (short)uVar6;
        *(undefined2 *)(auStack_44 + iVar7 * 2) = uVar1;
        uVar6 = *(undefined4 *)(auStack_88 + iVar7 * 2 + 2);
        sVar8 = sVar8 + 8;
        *(undefined2 *)(auStack_44 + iVar7 * 2 + 2) = (&DAT_00734bd6)[iVar7];
        (&DAT_00734bd6)[iVar7] = (short)uVar6;
      } while (sVar8 < 0x1a);
      iVar7 = (int)sVar8;
      uVar1 = (&DAT_00734bc8)[iVar7];
      (&DAT_00734bc8)[iVar7] = (short)*(undefined4 *)(auStack_94 + iVar7 * 2);
      uVar2 = (&DAT_00734bca)[iVar7];
      uVar6 = *(undefined4 *)(auStack_94 + iVar7 * 2 + 2);
      *(undefined2 *)(auStack_50 + iVar7 * 2) = uVar1;
      *(undefined2 *)(auStack_50 + iVar7 * 2 + 2) = uVar2;
      (&DAT_00734bca)[iVar7] = (short)uVar6;
      FUN_00466a30();
      sVar8 = 0;
      do {
        iVar7 = (int)sVar8;
        uVar6 = *(undefined4 *)(auStack_50 + iVar7 * 2 + 2);
        (&DAT_00734bc8)[iVar7] = (short)*(undefined4 *)(auStack_50 + iVar7 * 2);
        (&DAT_00734bca)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_4c + iVar7 * 2 + 2);
        (&DAT_00734bcc)[iVar7] = (short)*(undefined4 *)(auStack_4c + iVar7 * 2);
        (&DAT_00734bce)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_48 + iVar7 * 2 + 2);
        (&DAT_00734bd0)[iVar7] = (short)*(undefined4 *)(auStack_48 + iVar7 * 2);
        (&DAT_00734bd2)[iVar7] = (short)uVar6;
        uVar6 = *(undefined4 *)(auStack_44 + iVar7 * 2 + 2);
        sVar8 = sVar8 + 8;
        (&DAT_00734bd4)[iVar7] = (short)*(undefined4 *)(auStack_44 + iVar7 * 2);
        (&DAT_00734bd6)[iVar7] = (short)uVar6;
      } while (sVar8 < 0x1a);
      iVar7 = (int)sVar8;
      uVar6 = *(undefined4 *)(auStack_50 + iVar7 * 2 + 2);
      (&DAT_00734bc8)[iVar7] = (short)*(undefined4 *)(auStack_50 + iVar7 * 2);
      (&DAT_00734bca)[iVar7] = (short)uVar6;
      DAT_007d1f3c = 0;
      FUN_004cfdb0(DAT_007d1f58);
    }
    if ((4 < local_96) && (local_96 < 0x28)) {
      DAT_007d1f3c = local_96 + -5;
      FUN_004cfdb0(DAT_007d1f58);
    }
    if (bVar3) {
      if (DAT_00596d1c != 0) {
        FUN_00477c70(DAT_00596d10);
      }
      if (DAT_007d1f10 != 0) {
        FUN_004b9130(DAT_007d1f10);
      }
      FUN_004cf890(DAT_007d1f58);
      DAT_007d1f58 = 0;
      return;
    }
  } while( true );
}

