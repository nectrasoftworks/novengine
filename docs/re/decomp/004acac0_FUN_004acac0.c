/* FindDialogIds auto-export 004acac0 */
/* DO NOT paste into novengine */

void FUN_004acac0(void)

{
  short sVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  short sVar5;
  undefined4 *local_24;
  undefined4 *local_20;
  undefined4 *local_1c;
  undefined4 *local_18;
  undefined4 *local_14;
  
  FUN_00470390("doing cleanup");
  FUN_004ab3a0();
  FUN_004b68d0(0xff7f,0);
  FUN_00470390("disposing sounds");
  FUN_004d67d0(0);
  if (DAT_00591550 != 0) {
    FUN_004d64d0(DAT_00591550);
  }
  if (DAT_00591554 != 0) {
    FUN_004d64d0(DAT_00591554);
  }
  if (DAT_00591558 != 0) {
    FUN_004d64d0(DAT_00591558);
  }
  sVar1 = 0;
  do {
    if ((&DAT_00591560)[sVar1] != 0) {
      FUN_004d64d0((&DAT_00591560)[sVar1]);
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 5);
  sVar1 = 0;
  do {
    if ((&DAT_00591574)[sVar1] != 0) {
      FUN_004d64d0((&DAT_00591574)[sVar1]);
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 0x100);
  sVar1 = 0;
  do {
    if ((&DAT_00591974)[sVar1] != 0) {
      FUN_004d64d0((&DAT_00591974)[sVar1]);
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 0x40);
  if (DAT_0059155c != 0) {
    FUN_004d64d0(DAT_0059155c);
  }
  if (DAT_00591a7c != 0) {
    FUN_004d64d0(DAT_00591a7c);
  }
  if (DAT_00591a80 != 0) {
    FUN_004d64d0(DAT_00591a80);
  }
  if (DAT_00591a84 != 0) {
    FUN_004d64d0(DAT_00591a84);
  }
  if (DAT_00591a88 != 0) {
    FUN_004d64d0(DAT_00591a88);
  }
  if (DAT_00591a74 != 0) {
    FUN_004d64d0(DAT_00591a74);
  }
  if (DAT_00591a90 != 0) {
    FUN_004d64d0(DAT_00591a90);
  }
  if (DAT_00591a94 != 0) {
    FUN_004d64d0(DAT_00591a94);
  }
  if (DAT_00591a8c != 0) {
    FUN_004d64d0(DAT_00591a8c);
  }
  FUN_00470390("disposing buttons");
  FUN_004bbab0(DAT_00596d1c);
  FUN_004a3300();
  FUN_0049d7b0();
  FUN_00470390("disposing sprites");
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005912a0 + iVar2) != 0) {
      FUN_004b6810(DAT_005912a0 + iVar2);
    }
    if (*(int *)(DAT_005912a0 + 0x10 + iVar2) != 0) {
      FUN_004b6810(DAT_005912a0 + iVar2 + 0x10);
    }
    if (*(int *)(DAT_005912a0 + 4 + iVar2) != 0) {
      FUN_004b6810(DAT_005912a0 + iVar2 + 4);
    }
    if (*(int *)(DAT_005912a0 + 8 + iVar2) != 0) {
      FUN_004b6810(DAT_005912a0 + iVar2 + 8);
    }
    if (*(int *)(DAT_005912a0 + 0xc + iVar2) != 0) {
      FUN_004b6810(DAT_005912a0 + iVar2 + 0xc);
    }
    if (*(int *)(DAT_005912a0 + 0x14 + iVar2) != 0) {
      FUN_004b6810(DAT_005912a0 + iVar2 + 0x14);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0xc948;
  } while (sVar1 < 0x40);
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005914ac + iVar2) != 0) {
      FUN_004b6810(DAT_005914ac + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x18;
  } while (sVar1 < 0x20);
  sVar1 = 0;
  local_24 = &DAT_00591afc;
  local_20 = &DAT_005926fc;
  local_14 = &DAT_00593f00;
  local_18 = &DAT_00594b00;
  local_1c = &DAT_00595700;
  puVar3 = &DAT_005932fc;
  iVar2 = 0;
  do {
    if ((&DAT_00591afc)[sVar1] != 0) {
      FUN_00475470(local_24);
    }
    if ((&DAT_005926fc)[sVar1] != 0) {
      FUN_00475470(local_20);
    }
    if ((&DAT_00593f00)[sVar1] != 0) {
      FUN_00475470(local_14);
    }
    if ((&DAT_00594b00)[sVar1] != 0) {
      FUN_00475470(local_18);
    }
    if ((&DAT_00595700)[sVar1] != 0) {
      FUN_00475470(local_1c);
    }
    if ((&DAT_005932fc)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    iVar4 = *(int *)(DAT_005912a4 + 0xab4 + iVar2);
    if (iVar4 != 0) {
      FUN_004d87d0(iVar4);
    }
    sVar1 = sVar1 + 1;
    local_24 = local_24 + 1;
    local_20 = local_20 + 1;
    local_14 = local_14 + 1;
    local_18 = local_18 + 1;
    local_1c = local_1c + 1;
    puVar3 = puVar3 + 1;
    iVar2 = iVar2 + 0xabc;
  } while (sVar1 < 0x300);
  sVar1 = 0;
  do {
    if ((&DAT_00596c64)[sVar1] != 0) {
      FUN_004d87d0((&DAT_00596c64)[sVar1]);
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 0x10);
  sVar1 = 0;
  local_24 = &DAT_00596300;
  do {
    iVar2 = (&DAT_00596300)[sVar1];
    if (iVar2 != 0) {
      if (*(int *)(iVar2 + 0x4c) != 0) {
        sVar5 = 0;
        if (0 < *(int *)(iVar2 + 0x54)) {
          do {
            iVar4 = (int)sVar5;
            FUN_004d87d0(*(undefined4 *)(*(int *)(iVar2 + 0x4c) + iVar4 * 4));
            sVar5 = sVar5 + 1;
            *(undefined4 *)(*(int *)((&DAT_00596300)[sVar1] + 0x4c) + iVar4 * 4) = 0;
            iVar2 = (&DAT_00596300)[sVar1];
          } while ((int)sVar5 < *(int *)(iVar2 + 0x54));
        }
        *(undefined4 *)((&DAT_00596300)[sVar1] + 0x54) = 0;
        FUN_004d87d0(*(undefined4 *)((&DAT_00596300)[sVar1] + 0x4c));
        *(undefined4 *)((&DAT_00596300)[sVar1] + 0x4c) = 0;
      }
      FUN_00475470(local_24);
    }
    sVar1 = sVar1 + 1;
    local_24 = local_24 + 1;
  } while (sVar1 < 0x100);
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005912b8 + iVar2) != 0) {
      FUN_004b6810(DAT_005912b8 + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x18;
  } while (sVar1 < 0x20);
  sVar1 = 0;
  puVar3 = &DAT_00596700;
  do {
    if ((&DAT_00596700)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 0x40);
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005914b0 + iVar2) != 0) {
      FUN_004b6810(DAT_005914b0 + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x48;
  } while (sVar1 < 0x80);
  sVar1 = 0;
  puVar3 = &DAT_00596800;
  do {
    if ((&DAT_00596800)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 0x100);
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005912bc + iVar2) != 0) {
      FUN_004b6810(DAT_005912bc + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x18;
  } while (sVar1 < 0x40);
  sVar1 = 0;
  puVar3 = &DAT_00596c40;
  do {
    if ((&DAT_00596c40)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 8);
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005912d8 + iVar2) != 0) {
      FUN_004b6810(DAT_005912d8 + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x24;
  } while (sVar1 < 0x10);
  sVar1 = 0;
  puVar3 = &DAT_00596c00;
  do {
    if ((&DAT_00596c00)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 0x10);
  sVar1 = 0;
  puVar3 = &DAT_00596cb8;
  do {
    if ((&DAT_00596cb8)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 6);
  if (DAT_00596c60 != 0) {
    FUN_00475470(&DAT_00596c60);
  }
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005914a8 + iVar2) != 0) {
      FUN_004b6810(DAT_005914a8 + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x28;
  } while (sVar1 < 0x40);
  sVar1 = 0;
  puVar3 = &DAT_00596ca4;
  do {
    if ((&DAT_00596ca4)[sVar1] != 0) {
      FUN_00475470(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 5);
  sVar1 = 0;
  iVar2 = 0;
  do {
    if (*(int *)(DAT_005914c8 + iVar2) != 0) {
      FUN_004b6810(DAT_005914c8 + iVar2);
    }
    sVar1 = sVar1 + 1;
    iVar2 = iVar2 + 0x14;
  } while (sVar1 < 0x14);
  if (DAT_00593efc != 0) {
    FUN_00475470(&DAT_00593efc);
  }
  if (DAT_00591af4 != 0) {
    FUN_00475470(&DAT_00591af4);
  }
  if (DAT_00591af0 != 0) {
    FUN_00475470(&DAT_00591af0);
  }
  if (DAT_00591af8 != 0) {
    FUN_00475470(&DAT_00591af8);
  }
  sVar1 = 0;
  puVar3 = &DAT_00591ad0;
  do {
    if ((&DAT_00591ad0)[sVar1] != 0) {
      FUN_004b6810(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 4);
  sVar1 = 0;
  puVar3 = &DAT_00591ae0;
  do {
    if ((&DAT_00591ae0)[sVar1] != 0) {
      FUN_004b6810(puVar3);
    }
    sVar1 = sVar1 + 1;
    puVar3 = puVar3 + 1;
  } while (sVar1 < 4);
  if (DAT_00596cd4 != 0) {
    FUN_00475470(&DAT_00596cd4);
  }
  if (DAT_00596cd0 != 0) {
    FUN_00475470(&DAT_00596cd0);
  }
  if (DAT_007dc3b0 != 0) {
    FUN_004bbcb0(DAT_007dc3b0);
  }
  if (DAT_007dc3b4 != 0) {
    FUN_004bbcb0(DAT_007dc3b4);
  }
  FUN_00470390("disposing particles");
  FUN_0047b870();
  FUN_00476bd0(&DAT_00596d14);
  FUN_00476bd0(&DAT_00596d18);
  FUN_00470390("disposing patterns & picts");
  if (*(short *)(DAT_00596d10 + 0xc4) == 8) {
    FUN_00474300();
  }
  sVar1 = 0;
  do {
    if ((&DAT_00733b7c)[sVar1] != 0) {
      FUN_004bbd40((&DAT_00733b7c)[sVar1]);
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 10);
  sVar1 = 0;
  do {
    if ((&DAT_00596d44)[sVar1] != 0) {
      FUN_004b9130((&DAT_00596d44)[sVar1]);
      (&DAT_00596d44)[sVar1] = 0;
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 0x300);
  FUN_00470390("disposing sprite layers");
  if (DAT_00596cd8 != 0) {
    FUN_00477120(&DAT_00596cd8);
  }
  if (DAT_00596cdc != 0) {
    FUN_00477120(&DAT_00596cdc);
  }
  if (DAT_00596ce0 != 0) {
    FUN_00477120(&DAT_00596ce0);
  }
  if (DAT_00596ce4 != 0) {
    FUN_00477120(&DAT_00596ce4);
  }
  if (DAT_00596ce8 != 0) {
    FUN_00477120(&DAT_00596ce8);
  }
  if (DAT_00596cec != 0) {
    FUN_00477120(&DAT_00596cec);
  }
  if (DAT_00596cf0 != 0) {
    FUN_00477120(&DAT_00596cf0);
  }
  if (DAT_00596cf4 != 0) {
    FUN_00477120(&DAT_00596cf4);
  }
  if (DAT_00596cf8 != 0) {
    FUN_00477120(&DAT_00596cf8);
  }
  if (DAT_00596cfc != 0) {
    FUN_00477120(&DAT_00596cfc);
  }
  if (DAT_00596d0c != 0) {
    FUN_00477120(&DAT_00596d0c);
  }
  if (DAT_00596d00 != 0) {
    FUN_00477120(&DAT_00596d00);
  }
  if (DAT_00596d04 != 0) {
    FUN_00477120(&DAT_00596d04);
  }
  if (DAT_00596d08 != 0) {
    FUN_00477120(&DAT_00596d08);
  }
  if (DAT_00596d10 != 0) {
    if (*(int *)(DAT_00596d10 + 8) != 0) {
      FUN_00477120(DAT_00596d10 + 8);
    }
    FUN_00476bd0(DAT_00596d10 + 0x14);
    FUN_00476bd0(DAT_00596d10 + 0x18);
    FUN_00476bd0(DAT_00596d10 + 0x10);
    FUN_00476c70(DAT_00596d10 + 0x1c);
  }
  FUN_00470390("disposing sprite world");
  if (DAT_00596d10 != 0) {
    FUN_004d87d0(DAT_00596d10);
  }
  FUN_00477af0();
  FUN_00470390("disposing offscreen buffers");
  FUN_0046f920(&DAT_00597950);
  FUN_0046f920(&DAT_00597944);
  FUN_00470390("disposing array pointers");
  FUN_004d87d0(DAT_005912a0);
  FUN_004d87d0(DAT_005914b0);
  FUN_004d87d0(DAT_005912d0);
  FUN_004d87d0(DAT_005912cc);
  FUN_004d87d0(DAT_005912c4);
  FUN_004d87d0(DAT_005912a8);
  FUN_004d87d0(DAT_005912b0);
  FUN_004d87d0(DAT_005912a4);
  FUN_004d87d0(DAT_005912b4);
  FUN_004d87d0(DAT_005912b8);
  FUN_004d87d0(DAT_005912c0);
  FUN_004d87d0(DAT_005912bc);
  FUN_004d87d0(DAT_005912c8);
  FUN_004d87d0(DAT_005912d4);
  FUN_004d87d0(DAT_005912d8);
  FUN_004d87d0(DAT_0059149c);
  FUN_004d87d0(DAT_005914a0);
  FUN_004d87d0(DAT_005914a4);
  FUN_004d87d0(DAT_005914a8);
  FUN_004d87d0(DAT_005914ac);
  FUN_004d87d0(DAT_005914bc);
  FUN_004d87d0(DAT_005914c0);
  FUN_004d87d0(DAT_005914c4);
  FUN_004d87d0(DAT_005914c8);
  FUN_004d87d0(DAT_005914cc);
  FUN_004d87d0(DAT_005914b4);
  FUN_004d87d0(DAT_005914b8);
  FUN_00470390("disposing dialog buffer");
  FUN_0049eec0();
  FUN_00470390("disposing window");
  FUN_004b8ac0(DAT_00596d1c);
  FUN_004b8ad0(DAT_00596d1c);
  DAT_00596d1c = 0;
  FUN_00470390("closing QuickTime");
  FUN_004d9e50();
  FUN_00470390("carbon cleanup");
  FUN_0046ba10();
  FUN_00470390("closing MT");
  FUN_00470390("closing other tools");
  FUN_004d6440();
  FUN_004d45c0();
  FUN_004eadb7();
  FUN_004db4df();
  FUN_004da2ad();
  FUN_004d332d();
  FUN_00470390("showing control strip");
  FUN_0047b7d0();
  FUN_00470390("clean exit");
  FUN_00470390("\n\n- end of log -");
  FUN_00470100();
  FUN_004bbd30();
  return;
}

