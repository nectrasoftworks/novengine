/* FindDialogIds auto-export 0048a7e0 */
/* DO NOT paste into novengine */

char FUN_0048a7e0(byte *param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  undefined *puVar7;
  undefined4 uVar8;
  undefined1 local_23e [2];
  undefined1 local_23c [4];
  undefined1 local_238;
  char local_237;
  int local_138;
  int local_134;
  short local_130;
  char local_12e;
  char local_12d;
  undefined1 local_12c [10];
  undefined1 local_122 [2];
  uint local_120;
  undefined4 local_11c;
  char local_118;
  char local_117;
  undefined4 local_18;
  undefined4 local_14;
  
  local_12d = '\0';
  local_120 = (uint)*param_1;
  local_11c = FUN_004ce470(0x63688a72);
  if ((short)local_11c < 2) {
    sVar5 = 0;
  }
  else {
    sVar5 = 0;
    sVar6 = 0;
    sVar1 = 0;
    if (0 < (short)local_11c) {
      do {
        sVar5 = sVar1;
        iVar2 = FUN_004ce2a0(0x63688a72,(int)(short)(sVar6 + 1));
        if (iVar2 != 0) {
          FUN_004ce480(iVar2,local_23e,local_23c,&local_118);
          if (local_117 != '.') {
            sVar5 = sVar5 + 1;
          }
          FUN_004ce370(iVar2);
        }
        sVar6 = sVar6 + 1;
        sVar1 = sVar5;
      } while (sVar6 < (short)local_11c);
    }
  }
  if (sVar5 < 2) {
    uVar8 = 0xc1e;
  }
  else {
    uVar8 = 0xc1d;
  }
  iVar2 = FUN_004cf760(uVar8,0,0);
  if (iVar2 == 0) {
    return '\0';
  }
  FUN_004cfa40(iVar2,1);
  uVar8 = FUN_004d17b0(iVar2,DAT_00596d1c);
  FUN_00461bc0(uVar8);
  uVar8 = FUN_004d17b0(iVar2);
  FUN_004b8ab0(uVar8);
  FUN_004d17b0(iVar2);
  FUN_004d17a0(iVar2);
  FUN_004d0d00(iVar2);
  FUN_0049d630(iVar2,1);
  FUN_004cf960(iVar2,4,local_122,&local_14,local_12c);
  local_18 = local_14;
  FUN_004cfd40(local_14,(byte)local_120 != '\0');
  sVar5 = 0;
  puVar7 = &DAT_007d20b7;
  do {
    FUN_004cf960(iVar2,sVar5 + 8,local_122,&local_14,local_12c);
    FUN_004cfb90(local_14,puVar7);
    sVar5 = sVar5 + 1;
    puVar7 = puVar7 + 0x100;
  } while (sVar5 < 2);
  FUN_004cfca0(iVar2,8,0,0xfe);
  FUN_004b68d0(0xff7f,0);
  FUN_004cd290(&local_118);
  local_138 = 1;
  if (local_118 != '\0') {
    FUN_0046d250(&local_118);
    local_11c = FUN_004ce470(0x63688a72);
    if (1 < (short)local_11c) {
      local_134 = 0;
      sVar5 = 0;
      if (0 < (short)local_11c) {
        do {
          iVar3 = FUN_004ce2a0(0x63688a72,(int)(short)(sVar5 + 1));
          if (iVar3 != 0) {
            FUN_004ce480(iVar3,local_23e,local_23c,&local_238);
            if (local_237 != '.') {
              local_134 = local_134 + 1;
              FUN_0046d250(&local_238);
              iVar4 = FUN_004d60a0(&local_238,&local_118);
              if (iVar4 == 0) {
                local_138 = local_134 + 1;
                break;
              }
            }
            FUN_004ce370(iVar3);
          }
          sVar5 = sVar5 + 1;
        } while (sVar5 < (short)local_11c);
      }
    }
  }
  FUN_004cf960(iVar2,0xd,local_122,&local_14,local_12c);
  local_18 = local_14;
  FUN_004cfd40(local_14,(int)(short)local_138);
  do {
    FUN_004cfdd0(0,&local_130);
    if (local_130 == 1) {
      local_12e = '\x01';
      local_12d = '\x01';
      sVar5 = 0;
      do {
        FUN_004cf960(iVar2,sVar5 + 8,local_122,&local_14,local_12c);
        FUN_004cfc10(local_14,&local_118);
        FUN_0046d250(&local_118);
        sVar1 = FUN_004eedb0(&local_118);
        if (0x18 < sVar1) {
          FUN_004bc300(0);
          local_12e = '\0';
          local_12d = '\0';
          FUN_004cfca0(iVar2,sVar5 + 8,0,0x17);
          break;
        }
        sVar5 = sVar5 + 1;
      } while (sVar5 < 2);
    }
    if (local_130 == 4) {
      if ((byte)local_120 == '\0') {
        local_120 = CONCAT31(local_120._1_3_,1);
      }
      else {
        local_120 = (uint)local_120._1_3_ << 8;
      }
      FUN_004cf960(iVar2,4,local_122,&local_14,local_12c);
      local_18 = local_14;
      FUN_004cfd40(local_14,(byte)local_120 != '\0');
    }
    if (local_130 == 2) {
      local_12e = '\0';
      local_12d = '\x01';
    }
    local_130 = -1;
    if (local_12d != '\0') {
      if (local_12e != '\0') {
        sVar5 = 0;
        puVar7 = &DAT_007d20b7;
        do {
          FUN_004cf960(iVar2,sVar5 + 8,local_122,&local_14,local_12c);
          FUN_004cfc10(local_14,puVar7);
          sVar5 = sVar5 + 1;
          puVar7 = puVar7 + 0x100;
        } while (sVar5 < 2);
        *param_1 = (byte)local_120;
        FUN_004cf960(iVar2,0xd,0,&local_18,0);
        uVar8 = FUN_004cfd80(local_18,&DAT_007d22b7);
        FUN_004cfac0(local_18,uVar8);
        FUN_004cf960(iVar2,0xb,0,&local_18,0);
        uVar8 = FUN_004cfd80(local_18,&DAT_007d23b7);
        FUN_004cfac0(local_18,uVar8);
      }
      FUN_00477c70(DAT_00596d10);
      FUN_004cf890(iVar2);
      FUN_00477c70(DAT_00596d10);
      return local_12e;
    }
  } while( true );
}

