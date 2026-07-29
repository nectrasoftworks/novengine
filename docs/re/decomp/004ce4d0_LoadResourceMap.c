/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_004ce4d0
 * Entry: 004ce4d0
 * Hint: LoadResourceMap
 * DO NOT paste into novengine — clean-room reference only.
 */


undefined4 FUN_004ce4d0(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  int *piVar6;
  uint *puVar7;
  uint *local_20;
  uint local_1c;
  uint *local_14;
  
  if (DAT_00864f38 == 0) {
    DAT_00864f38 = FUN_004ff850();
  }
  iVar1 = FUN_004d86d0(0x2c);
  iVar2 = FUN_00500d80(iVar1,param_1,0);
  if (iVar2 == 0) {
    puVar3 = (uint *)FUN_00501710(iVar1,"resource.map");
    if (puVar3 != (uint *)0x0) {
      uVar4 = puVar3[1];
      if (uVar4 != 0) {
        uVar5 = *puVar3;
        local_14 = (uint *)((int)puVar3 +
                           (uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 |
                           uVar5 << 0x18));
        local_1c = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 | uVar4 << 0x18;
        *(uint *)(iVar1 + 0x28) = local_1c;
        local_20 = (uint *)FUN_004d86d0(*(int *)(iVar1 + 0x28) * 0xc);
        *(uint **)(iVar1 + 0x24) = local_20;
        do {
          uVar4 = local_14[2];
          if (uVar4 != 0) {
            uVar5 = local_14[1];
            puVar7 = (uint *)((int)puVar3 +
                             (uVar5 >> 0x18 | (uVar5 & 0xff0000) >> 8 | (uVar5 & 0xff00) << 8 |
                             uVar5 << 0x18));
            uVar5 = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 | uVar4 << 0x18;
            uVar4 = *local_14;
            *local_20 = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                        uVar4 << 0x18;
            local_20[2] = uVar5;
            uVar4 = FUN_004d86d0(local_20[2] * 0x110);
            local_20[1] = uVar4;
            piVar6 = (int *)local_20[1];
            do {
              *piVar6 = iVar1;
              uVar4 = *puVar7;
              piVar6[1] = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                          uVar4 << 0x18;
              uVar4 = puVar7[1];
              piVar6[2] = uVar4 >> 0x18 | (uVar4 & 0xff0000) >> 8 | (uVar4 & 0xff00) << 8 |
                          uVar4 << 0x18;
              *(ushort *)(piVar6 + 3) = (ushort)puVar7[2] >> 8 | (ushort)puVar7[2] << 8;
              FUN_004d6010((int)piVar6 + 0xe,(int)puVar7 + 10);
              puVar7 = (uint *)((int)puVar7 + 0x10a);
              piVar6 = piVar6 + 0x44;
              uVar5 = uVar5 - 1;
            } while (uVar5 != 0);
          }
          local_14 = local_14 + 3;
          local_20 = local_20 + 3;
          local_1c = local_1c - 1;
        } while (local_1c != 0);
      }
      FUN_004ff900(DAT_00864f38,iVar1);
      return 0;
    }
    FUN_00500f80(iVar1);
  }
  FUN_004d87d0(iVar1);
  return 0xffffffff;
}

