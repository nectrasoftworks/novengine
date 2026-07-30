/* player key dispatch auto-export 00443c60 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00443c60(short param_1)

{
  float fVar1;
  float fVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  short sVar9;
  int iVar10;
  int iVar11;
  undefined1 local_13c [256];
  undefined2 local_3c;
  undefined2 local_3a;
  undefined2 local_38;
  undefined2 local_36;
  short local_34;
  short local_32;
  short local_30;
  short local_2e;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  uint local_1c;
  float local_18;
  float local_14;
  
  local_28 = (int)param_1;
  iVar11 = local_28 * 0x14;
  if (*(char *)(DAT_005914b8 + iVar11) == '\0') {
    return;
  }
  iVar8 = local_28 * 0x8e6;
  if ((((*(short *)(iVar8 + 10 + DAT_005914b4) == -1) && (0 < *(short *)(iVar8 + 6 + DAT_005914b4)))
      && (*(short *)(iVar8 + 0x2c + DAT_005914b4) < 1)) &&
     ((*(ushort *)(iVar8 + 0x55 + DAT_005914b4) & 1) != 0)) {
    *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 0;
  }
  local_1c = (uint)*(byte *)(iVar11 + 2 + DAT_005914b8);
  sVar4 = *(short *)(iVar8 + 10 + DAT_005914b4);
  if ((sVar4 == -1) && (*(short *)(iVar8 + 0x30 + DAT_005914b4) < 1)) {
    *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
  }
  else {
    sVar9 = *(short *)(iVar8 + 0x30 + DAT_005914b4);
    if (sVar9 < 1) {
      *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
    }
    else if (sVar4 == -1) {
      if ((*(ushort *)(iVar8 + 0x55 + DAT_005914b4) & 1) == 0) {
        *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
      }
      else if ((0 < *(short *)(iVar8 + 0x2c + DAT_005914b4)) ||
              (*(short *)(iVar8 + 0xe + DAT_005914b4) != 1)) {
        *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
      }
    }
    else {
      local_24 = local_28 * 0x8e6;
      if ((*(short *)(local_24 + 0x2c + DAT_005914b4) < sVar9) &&
         (*(short *)(iVar8 + 6 + DAT_005914b4) != 0)) {
        *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 0;
      }
      else {
        if ((sVar4 == 0) && (sVar9 <= *(short *)(local_24 + 0x26 + DAT_005914b4))) {
          *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
        }
        if (*(short *)(iVar8 + 10 + DAT_005914b4) == 1) {
          if (*(short *)(iVar8 + 0x26 + DAT_005914b4) < 1) {
            if (*(short *)(local_24 + 0x30 + DAT_005914b4) <=
                *(short *)(local_24 + 0x2a + DAT_005914b4)) {
              *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
            }
          }
          else {
            *(undefined1 *)(iVar11 + 3 + DAT_005914b8) = 1;
          }
        }
        sVar4 = *(short *)(iVar8 + 10 + DAT_005914b4);
        if (((sVar4 == 2) || (sVar4 == 5)) &&
           (*(short *)(local_24 + 0x30 + DAT_005914b4) <= *(short *)(local_24 + 0x28 + DAT_005914b4)
           )) {
          *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
        }
        if (*(short *)(iVar8 + 10 + DAT_005914b4) == 3) {
          if ((*(short *)(iVar8 + 0x26 + DAT_005914b4) < 1) &&
             (*(short *)(iVar8 + 0x2a + DAT_005914b4) < 1)) {
            sVar4 = 0;
            sVar9 = 1;
            iVar10 = 0xc948;
            do {
              if ((param_1 == *(short *)(DAT_005912a0 + 0xc8d2 + iVar10)) &&
                 (*(char *)(DAT_005912a0 + 0xb8 + iVar10) != '\0')) {
                sVar4 = sVar4 + 1;
              }
              sVar9 = sVar9 + 1;
              iVar10 = iVar10 + 0xc948;
            } while (sVar9 < 0x40);
            if (sVar4 == 0) {
              *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 0;
            }
            else {
              *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
            }
          }
          else {
            *(undefined1 *)(iVar11 + 3 + DAT_005914b8) = 1;
          }
        }
        if (((*(short *)(iVar8 + 10 + DAT_005914b4) == 4) &&
            (*(char *)(iVar11 + 2 + DAT_005914b8) == '\0')) && (DAT_00596d38 == '\0')) {
          sVar4 = *(short *)(iVar8 + 0x10 + DAT_005914b4);
          if ((sVar4 < 0) || (0x7ff < sVar4)) {
            sVar4 = -1;
          }
          else {
            sVar4 = FUN_0046b920((int)sVar4);
          }
          if (((sVar4 == *(short *)(DAT_005912a0 + 0x74)) ||
              (*(short *)(iVar8 + 0x10 + DAT_005914b4) == -6)) &&
             (*(short *)(local_24 + 6 + DAT_005914b4) <= *(short *)(local_24 + 0x2c + DAT_005914b4))
             ) {
            local_2c = 1;
            iVar10 = 0xc948;
            do {
              if ((((*(char *)(DAT_005912a0 + 0xb8 + iVar10) != '\0') &&
                   (param_1 == *(short *)(DAT_005912a0 + 0xc8d2 + iVar10))) &&
                  (*(int *)(DAT_005912a0 + iVar10) != 0)) &&
                 (cVar3 = FUN_00464a90(DAT_005912a0 + iVar10,DAT_005912a0), cVar3 != '\0')) {
                cVar3 = FUN_00467e80(DAT_005912a0 + iVar10);
                if (cVar3 == '\0') {
                  *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
                  break;
                }
                local_3c = *(undefined2 *)(DAT_00596d10 + 0x34);
                local_3a = *(undefined2 *)(DAT_00596d10 + 0x36);
                local_38 = *(undefined2 *)(DAT_00596d10 + 0x38);
                local_36 = *(undefined2 *)(DAT_00596d10 + 0x3a);
                iVar5 = *(int *)(DAT_005912a0 + iVar10);
                local_34 = *(short *)(iVar5 + 0x1a);
                local_32 = *(short *)(iVar5 + 0x1c);
                local_30 = *(short *)(iVar5 + 0x1e);
                local_2e = *(short *)(iVar5 + 0x20);
                fVar1 = (float)((int)local_30 - (int)local_34) * (float)_DAT_00575520;
                fVar2 = fVar1 - (float)(int)ROUND(fVar1);
                if ((int)fVar1 < 0) {
                  uVar7 = (uint)(0 < (int)fVar2);
                }
                else {
                  uVar7 = -(uint)(0x80000000 < (uint)fVar2);
                }
                local_18 = (float)((int)local_2e - (int)local_32) * (float)_DAT_00575520;
                local_20 = (int)ROUND(local_18);
                local_14 = local_18 - (float)local_20;
                if ((int)local_18 < 0) {
                  uVar6 = (uint)(0 < (int)local_14);
                }
                else {
                  uVar6 = -(uint)(0x80000000 < (uint)local_14);
                }
                FUN_004b8dc0(&local_3c,local_20 + uVar6,(int)ROUND(fVar1) + uVar7);
                iVar5 = FUN_004b8df0(&local_3c,&local_34,&local_34);
                if (iVar5 != 0) {
                  *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
                  break;
                }
              }
              iVar10 = iVar10 + 0xc948;
              local_2c = local_2c + 1;
            } while ((short)local_2c < 0x40);
          }
        }
        if (*(short *)(iVar8 + 10 + DAT_005914b4) == 6) {
          if ((int)*(short *)(local_24 + 0x2e + DAT_005914b4) +
              (int)*(short *)(local_24 + 0x26 + DAT_005914b4) <
              (int)*(short *)(local_24 + 0x30 + DAT_005914b4)) {
            *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 0;
          }
          else {
            *(undefined1 *)(iVar11 + 2 + DAT_005914b8) = 1;
          }
        }
      }
    }
  }
  if (((*(char *)(iVar11 + 3 + DAT_005914b8) == '\0') &&
      (sVar4 = *(short *)(iVar8 + 0x45 + DAT_005914b4), sVar4 < 1)) &&
     ((-32000 < sVar4 && (DAT_007d2b78 == 0)))) {
    *(undefined1 *)(local_28 * 0x14 + 3 + DAT_005914b8) = 1;
    if ((*(ushort *)(local_28 * 0x14 + 4 + DAT_005914b8) & 0x400) == 0) {
      FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      FUN_004b8ca0(local_13c,0x7d2,0x11d);
      FUN_0047e2d0(local_13c,0xf0,0,0xc,&DAT_00733b44,0,0);
    }
    FUN_00440bf0((int)param_1);
  }
  if (((*(char *)(iVar11 + 3 + DAT_005914b8) == '\0') &&
      (cVar3 = *(char *)(iVar11 + 2 + DAT_005914b8), cVar3 != '\0')) && ((char)local_1c != cVar3)) {
    if (*(short *)(iVar8 + 0x43 + DAT_005914b4) != -1) {
      FUN_0046ba10();
      FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
      FUN_004c6d50(&DAT_00774af4,(int)*(short *)(iVar8 + 0x43 + DAT_005914b4));
      FUN_004444f0(0,(int)param_1);
      FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
      FUN_004982a0(0,0,1);
    }
    if (*(short *)(iVar8 + 10 + DAT_005914b4) != -1) {
      iVar11 = local_28 * 0x8e6;
      FUN_00470220("mission ship goal complete",DAT_005914b4 + iVar11 + 0x7e6,1,
                   (int)(short)(*(short *)(iVar11 + 0x4d + DAT_005914b4) + 0x80),
                   DAT_005914b4 + iVar11 + 0x6e7);
      FUN_00448050(DAT_005914b4 + iVar11 + 0x6e7,(int)param_1);
    }
    if ((*(ushort *)(iVar8 + 0x55 + DAT_005914b4) & 1) != 0) {
      FUN_00447d90((int)param_1);
    }
  }
  return;
}

