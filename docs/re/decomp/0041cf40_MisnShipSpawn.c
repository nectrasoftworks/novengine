/* mission ship spawn auto-export 0041cf40 */
/* DO NOT paste into novengine */

undefined4 FUN_0041cf40(short param_1,short param_2,short param_3,short param_4)

{
  short sVar1;
  undefined2 uVar2;
  short sVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  float10 fVar9;
  undefined4 local_1c;
  
  uVar4 = FUN_004254b0((int)param_3,8);
  sVar3 = (short)uVar4;
  if (sVar3 == -1) {
    return 0xffffffff;
  }
  FUN_004683b0(100);
  if (((param_2 != -1) &&
      (iVar8 = param_4 * 0x8e6, (*(ushort *)(iVar8 + 0x55 + DAT_005914b4) & 0x800) != 0)) &&
     (*(short *)(iVar8 + 6 + DAT_005914b4) == 1)) {
    sVar1 = 0;
    do {
      if (param_2 == *(short *)(DAT_005912cc + param_1 * 0x4a + 4 + sVar1 * 2)) {
        *(short *)(iVar8 + 0x53 + DAT_005914b4) = sVar1;
        break;
      }
      sVar1 = sVar1 + 1;
    } while (sVar1 < 0x10);
  }
  sVar1 = *(short *)(param_4 * 0x8e6 + 0x53 + DAT_005914b4);
  if (sVar1 == -1) {
    sVar1 = FUN_0046b4b0(DAT_005912cc + param_1 * 0x4a,0);
    if (sVar1 == -1) {
      sVar1 = FUN_0046b4b0(DAT_005912cc + param_1 * 0x4a,1);
    }
  }
  if ((-1 < sVar1) && (sVar1 < 0x11)) {
    iVar8 = (int)sVar3;
    iVar6 = iVar8 * 0xc948;
    *(short *)(iVar6 + 0xc8d2 + DAT_005912a0) = param_4;
    *(short *)(iVar6 + 0x78 + DAT_005912a0) = param_1;
    iVar7 = param_1 * 0x4a;
    *(undefined2 *)(iVar6 + 0x76 + DAT_005912a0) =
         *(undefined2 *)(DAT_005912cc + 4 + (param_1 * 0x25 + (int)sVar1) * 2);
    *(undefined2 *)(iVar6 + 0x98 + DAT_005912a0) = *(undefined2 *)(iVar7 + 2 + DAT_005912cc);
    *(undefined1 *)(iVar6 + 0xb9 + DAT_005912a0) = 0;
    *(undefined2 *)(iVar6 + 0xc8de + DAT_005912a0) = 0xffff;
    *(undefined2 *)(iVar6 + 0xc8d8 + DAT_005912a0) = 0;
    *(undefined4 *)(iVar6 + 100 + DAT_005912a0) = 0;
    *(undefined4 *)(iVar6 + 0x4c + DAT_005912a0) = 0;
    sVar3 = *(short *)(DAT_005912cc + iVar7);
    if (sVar3 < 1) {
      *(undefined2 *)(iVar8 * 0xc948 + 0x88 + DAT_005912a0) =
           *(undefined2 *)
            (DAT_005912a4 + 0x12 + *(short *)(iVar8 * 0xc948 + 0x76 + DAT_005912a0) * 0xabc);
    }
    else {
      *(short *)(iVar6 + 0x88 + DAT_005912a0) = sVar3;
    }
    FUN_00402810(DAT_005912a0 + iVar6);
    sVar3 = 0;
    local_1c = 0;
    do {
      iVar5 = (int)sVar3;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + local_1c) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5e8 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + local_1c) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7e8 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 1) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5ea + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7ea + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 2) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5ec + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7ec + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 3) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5ee + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7ee + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 4) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5f0 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7f0 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 5) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5f2 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7f2 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 6) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5f4 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7f4 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      iVar7 = (short)(sVar3 + 7) * 200;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 200 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x5f6 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      sVar3 = sVar3 + 8;
      *(undefined2 *)(iVar6 + DAT_005912a0 + 0xd0 + iVar7) =
           *(undefined2 *)
            (DAT_005912a4 + 0x7f6 + (*(short *)(iVar6 + 0x76 + DAT_005912a0) * 0x55e + iVar5) * 2);
      local_1c = local_1c + 0x640;
    } while (sVar3 < 0x100);
    iVar8 = iVar8 * 0xc948;
    *(float *)(iVar8 + 0x54 + DAT_005912a0) =
         (float)*(int *)(DAT_005912a4 + 0x5c + *(short *)(iVar8 + 0x76 + DAT_005912a0) * 0xabc);
    *(float *)(iVar8 + 0x58 + DAT_005912a0) =
         (float)*(int *)(DAT_005912a4 + 0x60 + *(short *)(iVar8 + 0x76 + DAT_005912a0) * 0xabc);
    *(undefined2 *)(iVar8 + 0xc908 + DAT_005912a0) =
         *(undefined2 *)(DAT_005912a4 + 0xa20 + *(short *)(iVar8 + 0x76 + DAT_005912a0) * 0xabc);
    *(short *)(iVar8 + 0xc8fc + DAT_005912a0) =
         *(short *)(DAT_005912a4 + 0xa00 + *(short *)(iVar8 + 0x76 + DAT_005912a0) * 0xabc) + -1;
    fVar9 = (float10)FUN_0046b870((int)*(short *)(iVar8 + 0x76 + DAT_005912a0));
    *(float *)(iVar8 + 0x40 + DAT_005912a0) = (float)fVar9;
    sVar3 = *(short *)(DAT_005912a4 + 0xa00 + *(short *)(iVar8 + 0x76 + DAT_005912a0) * 0xabc);
    if (0 < sVar3) {
      uVar2 = FUN_004683b0((int)sVar3);
      *(undefined2 *)(iVar8 + 0xc8f6 + DAT_005912a0) = uVar2;
    }
    sVar3 = *(short *)(DAT_005912a4 + 0x9fe + *(short *)(iVar6 + 0x76 + DAT_005912a0) * 0xabc);
    if (0 < sVar3) {
      sVar3 = FUN_004683b0((int)sVar3);
      *(float *)(iVar8 + 0xc8e0 + DAT_005912a0) = (float)(int)sVar3;
    }
    if (*(short *)(param_4 * 0x8e6 + 0xc + DAT_005914b4) == 0) {
      FUN_00410700(DAT_005912a0 + iVar6);
    }
    return uVar4;
  }
  *(undefined1 *)(DAT_005912a0 + 0xb8 + sVar3 * 0xc948) = 0;
  return 0xffffffff;
}

