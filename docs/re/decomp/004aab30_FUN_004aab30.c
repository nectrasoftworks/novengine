/* FindDialogIds auto-export 004aab30 */
/* DO NOT paste into novengine */

void FUN_004aab30(void)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  ushort uVar6;
  int iVar7;
  short sVar8;
  undefined1 auStackY_8317 [264];
  byte abStackY_820f [256];
  byte abStackY_810f [32191];
  undefined1 local_33a [2];
  undefined1 local_338 [10];
  short local_32e;
  int local_32c;
  uint local_328;
  uint local_324;
  undefined4 local_320;
  int local_31c;
  byte local_318;
  undefined1 local_317 [255];
  int local_218;
  int local_214;
  byte local_210 [256];
  byte local_110 [256];
  
  iVar3 = FUN_004cf760(0xbbd,0,0);
  if (iVar3 == 0) {
    return;
  }
  FUN_004cfa40(iVar3,1);
  uVar4 = FUN_004d17b0(DAT_007dcf94);
  uVar4 = FUN_004d17b0(iVar3,uVar4);
  FUN_00461bc0(uVar4);
  uVar4 = FUN_004d17b0(iVar3);
  FUN_004b8ab0(uVar4);
  FUN_004d17b0(iVar3);
  FUN_004d17a0(iVar3);
  FUN_0049d630(iVar3,1);
  FUN_004cf960(iVar3,5,local_33a,&local_320,local_338);
  FUN_004cfb90(local_320,&DAT_0056d1e0);
  FUN_004cfca0(iVar3,5,0,1);
  FUN_004b68d0(0xff7f,0);
  FUN_0046ba10();
  local_318 = 0;
  bVar1 = false;
  do {
    FUN_004cfdd0(0,&local_32e);
    if (local_32e == 1) {
      FUN_004cf960(iVar3,5,local_33a,&local_320,local_338);
      FUN_004cfc10(local_320,&local_318);
      bVar1 = true;
    }
    if (local_32e == 3) {
      bVar1 = true;
    }
  } while (!bVar1);
  FUN_004cf890(iVar3);
  FUN_004cfdb0(DAT_007dcf94);
  if (local_318 == 0) {
    return;
  }
  uVar6 = (ushort)local_318;
  sVar8 = 0;
  local_218 = -1;
  local_214 = -1;
  local_328 = 0;
  local_32c = 0;
  local_210[0] = 0;
  if (uVar6 != 0) {
    do {
      bVar2 = FUN_004d6230(local_317[sVar8]);
      if ((('`' < (char)bVar2) && ((char)bVar2 < '{')) ||
         (('/' < (char)bVar2 && ((char)bVar2 < ':')))) {
        local_210[0] = local_210[0] + 1;
        local_210[local_210[0]] = bVar2;
      }
      sVar8 = sVar8 + 1;
    } while (sVar8 < (short)uVar6);
  }
  iVar3 = 0;
  local_31c = 0;
  local_324 = (uint)local_210[0];
  do {
    if (((*(char *)(DAT_005912b0 + 0x1eb + iVar3) != '\0') &&
        (0 < *(short *)(DAT_005912b0 + 0x90 + iVar3))) &&
       (*(char *)(DAT_005912b0 + 0x1ec + iVar3) != '\0')) {
      local_110[0] = 0;
      iVar7 = (int)*(char *)(DAT_005912b0 + 0xcc + iVar3);
      sVar8 = 0;
      if (0 < iVar7) {
        do {
          bVar2 = FUN_004d6230((int)*(char *)(DAT_005912b0 + iVar3 + sVar8 + 0xcd));
          if ((('`' < (char)bVar2) && ((char)bVar2 < '{')) ||
             (('/' < (char)bVar2 && ((char)bVar2 < ':')))) {
            local_110[0] = local_110[0] + 1;
            local_110[local_110[0]] = bVar2;
          }
          sVar8 = sVar8 + 1;
        } while (sVar8 < iVar7);
      }
      iVar7 = 0;
      sVar8 = 0;
      if (0 < (int)local_324) {
        do {
          iVar5 = (int)sVar8;
          if (((int)(uint)local_110[0] < iVar5) || (local_210[iVar5 + 1] != local_110[iVar5 + 1]))
          break;
          sVar8 = sVar8 + 1;
          iVar7 = iVar7 + 1;
        } while ((int)sVar8 < (int)local_324);
      }
      sVar8 = (short)iVar7;
      if (0 < sVar8) {
        local_32c = local_32c + 1;
        if (((short)local_218 < sVar8) ||
           (((sVar8 == (short)local_218 && ((short)(ushort)local_110[0] < (short)local_328)) ||
            ((short)local_214 == -1)))) {
          local_214 = local_31c;
          local_218 = iVar7;
          local_328 = (uint)local_110[0];
        }
      }
    }
    iVar3 = iVar3 + 0x1fc;
    local_31c = local_31c + 1;
    iVar7 = local_31c;
    bVar1 = 0x7ff < (short)local_31c;
    local_31c = iVar7;
    if (bVar1) {
      if (((short)local_214 == -1) || (((short)local_218 < 2 && ((short)local_32c != 1)))) {
        FUN_0046aad0(DAT_0059156c,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      else {
        DAT_007dcf8a = (short)local_214;
        DAT_005997b4 = *(undefined2 *)(DAT_005912b0 + (short)local_214 * 0x1fc);
        DAT_005997b6 = *(undefined2 *)((short)local_214 * 0x1fc + 2 + DAT_005912b0);
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      return;
    }
  } while( true );
}

