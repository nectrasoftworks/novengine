/* Captain Hector spawn/behavior auto-export 0046ac50 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0046ac50(void)

{
  short *psVar1;
  float fVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined1 local_128 [256];
  undefined4 local_28;
  undefined4 local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  
  if (*(short *)(DAT_005912d4 + 0x1e4876) < 0) {
    return;
  }
  if (DAT_0059799e < 0xf) {
    sVar4 = 25000;
  }
  else if (DAT_0059799e < 0x1e) {
    sVar4 = 10000;
  }
  else if (DAT_0059799e < 0x3c) {
    sVar4 = 4000;
  }
  else {
    sVar4 = 500;
  }
  sVar4 = sVar4 * (ushort)(*(short *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) == 0);
  if ((sVar4 == 0) && (*(short *)(DAT_005912a4 + 0xaba + DAT_007356e2 * 0xabc) == 0)) {
    return;
  }
  sVar5 = 1;
  iVar7 = 0xc948;
  while ((*(char *)(DAT_005912a0 + 0xb8 + iVar7) == '\0' ||
         (*(short *)(DAT_005912a0 + 0xc8d0 + iVar7) != 0x3ff))) {
    sVar5 = sVar5 + 1;
    iVar7 = iVar7 + 0xc948;
    if (0x3f < sVar5) {
      if ((((sVar4 != 0) && (sVar4 = FUN_004683b0(sVar4), sVar4 == 0)) ||
          (*(short *)(DAT_005912a4 + 0xaba + DAT_007356e2 * 0xabc) != 0)) &&
         (sVar4 = FUN_004254b0((int)*(short *)(DAT_005912a0 + 0x74),2), sVar4 != -1)) {
        if (0x1e < DAT_0059799e) {
          FUN_004d64f0(DAT_00591570,1,DAT_007353f2);
          sVar5 = FUN_004683b0(3);
          FUN_004b8ca0(local_128,30000,sVar5 + 5);
          FUN_0047e2d0(local_128,0x168,0,0xc,&DAT_00733b44,0,0);
        }
        iVar9 = sVar4 * 0xc948;
        *(undefined2 *)(iVar9 + 0xc8d0 + DAT_005912a0) = 0x3ff;
        *(undefined2 *)(iVar9 + 0x76 + DAT_005912a0) = *(undefined2 *)(DAT_005912d4 + 0x1e4876);
        *(undefined2 *)(iVar9 + 0x88 + DAT_005912a0) = 4;
        iVar7 = DAT_005912a0;
        local_18 = 0.0;
        fVar2 = _DAT_00575770;
        if (0x3b < DAT_0059799e) {
          fVar2 = _DAT_00575820;
        }
        while (_DAT_00575744 < fVar2) {
          local_18 = local_18 + fVar2;
          local_14 = fVar2 - (float)_DAT_00575828;
          fVar2 = local_14;
        }
        iVar10 = sVar4 * 0xc948;
        *(undefined4 *)(iVar10 + 0x18 + DAT_005912a0) = *(undefined4 *)(DAT_005912a0 + 0x18);
        *(undefined4 *)(iVar10 + 0x1c + iVar7) = *(undefined4 *)(iVar7 + 0x1c);
        if (DAT_0059799e < 0x3c) {
          local_24 = 0;
          local_28 = 0;
          sVar4 = FUN_0043b670(DAT_005912a0 + 0x18,&local_28);
        }
        else {
          local_20 = *(float *)(iVar7 + 0x44);
          local_1c = local_20 - (float)(int)ROUND(local_20);
          if ((int)local_20 < 0) {
            uVar6 = (ushort)(0 < (int)local_1c);
          }
          else {
            uVar6 = -(ushort)(0x80000000 < (uint)local_1c);
          }
          sVar4 = (short)(int)ROUND(local_20) + uVar6;
        }
        local_14 = -(local_18 + (float)_DAT_00575830);
        FUN_0043b4a0((int)sVar4,local_14,DAT_005912a0 + iVar10 + 0x18);
        local_14 = (float)(int)sVar4;
        *(float *)(iVar10 + 0x44 + DAT_005912a0) = (float)(int)local_14;
        iVar7 = DAT_005912a0;
        *(undefined2 *)(iVar10 + 0x78 + DAT_005912a0) = 0xffff;
        *(undefined2 *)(iVar10 + 0xc8cc + iVar7) = 4;
        iVar8 = 0;
        *(undefined2 *)(iVar10 + 0x98 + iVar7) = 0xffff;
        iVar7 = 0;
        do {
          *(undefined2 *)(iVar9 + DAT_005912a0 + 200 + iVar7) =
               *(undefined2 *)
                (DAT_005912a4 + 0x5e8 +
                (*(short *)(iVar9 + 0x76 + DAT_005912a0) * 0x55e + iVar8) * 2);
          *(undefined2 *)(iVar9 + DAT_005912a0 + 0xd0 + iVar7) =
               *(undefined2 *)
                (DAT_005912a4 + 0x7e8 +
                (*(short *)(iVar9 + 0x76 + DAT_005912a0) * 0x55e + iVar8) * 2);
          psVar1 = (short *)(iVar9 + DAT_005912a0 + 200 + iVar7);
          *psVar1 = *psVar1 + *(short *)(DAT_005912d4 + 0x1e4884 + iVar8 * 2);
          psVar1 = (short *)(iVar9 + DAT_005912a0 + 0xd0 + iVar7);
          *psVar1 = *psVar1 + *(short *)(DAT_005912d4 + 0x1e4c84 + iVar8 * 2);
          iVar3 = DAT_005912a0;
          iVar8 = iVar8 + 1;
          iVar7 = iVar7 + 200;
        } while (iVar8 < 0x100);
        *(float *)(iVar10 + 0x54 + DAT_005912a0) =
             (float)*(int *)(DAT_005912a4 + 0x5c + *(short *)(iVar10 + 0x76 + DAT_005912a0) * 0xabc)
        ;
        iVar7 = DAT_005912a0;
        *(float *)(iVar10 + 0x58 + DAT_005912a0) =
             (float)*(int *)(DAT_005912a4 + 0x60 + *(short *)(iVar10 + 0x76 + iVar3) * 0xabc);
        if (_DAT_00575744 < *(float *)(DAT_005912d4 + 0x1e4e88)) {
          *(float *)(iVar10 + 0x54 + iVar7) =
               *(float *)(iVar10 + 0x54 + iVar7) * *(float *)(DAT_005912d4 + 0x1e4e88);
          *(float *)(iVar10 + 0x58 + iVar7) =
               *(float *)(iVar10 + 0x58 + iVar7) * *(float *)(DAT_005912d4 + 0x1e4e88);
        }
        FUN_00402810(DAT_005912a0 + iVar10);
        FUN_00410e20(DAT_005912a0 + iVar10);
        iVar7 = DAT_005912a0;
        *(undefined2 *)(iVar10 + 0x90 + DAT_005912a0) = 0xffff;
        *(undefined4 *)(iVar10 + 0x4c + iVar7) = 0xbf800000;
      }
      return;
    }
  }
  return;
}

