/* FindDialogIds auto-export 0049e8e0 */
/* DO NOT paste into novengine */

int FUN_0049e8e0(int param_1,short param_2)

{
  byte bVar1;
  bool bVar2;
  undefined4 uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  byte abStackY_8218 [261];
  byte abStackY_8113 [32463];
  short local_22e;
  int local_22c;
  char local_225;
  undefined1 local_224 [10];
  undefined1 local_21a [2];
  byte local_218 [256];
  int local_118;
  byte local_114;
  byte local_113 [255];
  undefined4 local_14;
  
  DAT_007d2b7c = 0;
  DAT_007d2b7c = FUN_004cf760(0x3eb,0,0);
  if (DAT_007d2b7c == 0) {
    return 0;
  }
  uVar3 = FUN_004d17b0(DAT_007d2b7c,DAT_00596d1c);
  FUN_00461bc0(uVar3);
  uVar3 = FUN_004d17b0(DAT_007d2b7c);
  FUN_004b8ab0(uVar3);
  FUN_004d17b0(DAT_007d2b7c);
  FUN_004d17a0(DAT_007d2b7c);
  FUN_0049d630(DAT_007d2b7c,1);
  FUN_004cfca0(DAT_007d2b7c,3,0,0x7fff);
  FUN_004cf960(DAT_007d2b7c,1,local_21a,&local_14,local_224);
  if (param_2 == 1) {
    FUN_004cfc70(local_14,&DAT_007d85aa);
  }
  else if (param_2 == 2) {
    FUN_004cfc70(local_14,&DAT_007dbdaa);
  }
  else {
    FUN_004cfc70(local_14,&DAT_007d84aa);
  }
  if (param_2 == 2) {
    uVar3 = 0x174;
  }
  else {
    uVar3 = 0x173;
  }
  FUN_004b8ca0(&local_114,0x7d2,uVar3);
  FUN_004cf960(DAT_007d2b7c,2,local_21a,&local_14,local_224);
  FUN_004cfb90(local_14,&local_114);
  FUN_004cf960(DAT_007d2b7c,3,local_21a,&local_14,local_224);
  FUN_004bbce0(param_1,&local_114);
  FUN_004cfb90(local_14,&local_114);
  local_225 = '\0';
  local_22c = 0;
  do {
    FUN_004cfdd0(0,&local_22e);
    if (local_22e == 4) {
      local_225 = '\x01';
    }
    else if (local_22e == 1) {
      FUN_004cf960(DAT_007d2b7c,3,local_21a,&local_14,local_224);
      FUN_004cfc10(local_14,&local_114);
      if (local_114 == 0) {
        FUN_004bc300(0);
        FUN_004cfb90(local_14,&DAT_0056d1c8);
        FUN_004cfca0(DAT_007d2b7c,3,0,0x7fff);
      }
      else {
        uVar4 = (ushort)local_114;
        sVar6 = 0;
        bVar2 = true;
        local_218[0] = 0;
        sVar5 = 1;
        if (uVar4 != 0) {
          do {
            bVar1 = local_113[sVar6];
            if ((bVar1 < 0x30) || (0x39 < bVar1)) {
              bVar2 = false;
            }
            else {
              local_218[0] = local_218[0] + 1;
              local_218[sVar5] = bVar1;
              sVar5 = sVar5 + 1;
            }
            sVar6 = sVar6 + 1;
          } while (sVar6 < (short)uVar4);
        }
        if (bVar2) {
          FUN_004fc3d0(&local_114,&local_118);
          if ((local_118 < 0) || (param_1 < local_118)) {
            FUN_004bc300(0);
            if (local_118 < 0) {
              FUN_004bbce0(0,&local_114);
            }
            else {
              FUN_004bbce0(param_1,&local_114);
            }
            FUN_004cfb90(local_14,&local_114);
            FUN_004cfca0(DAT_007d2b7c,3,0,0x7fff);
          }
          else {
            local_22c = local_118;
            local_225 = '\x01';
          }
        }
        else {
          FUN_004bc300(0);
          FUN_004cfb90(local_14,local_218);
          FUN_004cfca0(DAT_007d2b7c,3,0,0x7fff);
        }
      }
    }
  } while (local_225 == '\0');
  FUN_0046e8e0(DAT_007d2b7c);
  DAT_007d2b7c = 0;
  return local_22c;
}

