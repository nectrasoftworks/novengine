/* FindDialogIds auto-export 00488650 */
/* DO NOT paste into novengine */

void FUN_00488650(void)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  short sVar6;
  undefined4 uVar7;
  undefined *puVar8;
  undefined1 auStack_118 [256];
  undefined1 local_18 [8];
  undefined1 local_10 [2];
  short sStack_e;
  int local_c;
  
  DAT_007d1f54 = 0;
  DAT_007d1f54 = FUN_004cf760(0xfa3,&LAB_004884f0,0);
  if (DAT_007d1f54 != 0) {
    if (DAT_00596d1c != 0) {
      uVar7 = FUN_004d17b0(DAT_007d1f54,DAT_00596d1c);
      FUN_00461bc0(uVar7);
    }
    uVar7 = FUN_004d17b0(DAT_007d1f54);
    FUN_004b8ab0(uVar7);
    FUN_004d17b0(DAT_007d1f54);
    FUN_004d17a0(DAT_007d1f54);
    FUN_004cfdb0(DAT_007d1f54);
    FUN_0049d630(DAT_007d1f54,1);
    sVar6 = DAT_005914e4;
    cVar5 = DAT_005914dd;
    cVar4 = DAT_005914dc;
    cVar3 = DAT_005914db;
    cVar2 = DAT_005914da;
    bVar1 = false;
    FUN_004cf960(DAT_007d1f54,2,0,&local_c,local_18);
    FUN_004cfd90(local_c);
    FUN_004cf960(DAT_007d1f54,0x15,0,&local_c,local_18);
    do {
      FUN_004d17a0(DAT_007d1f54);
      FUN_004b6900((int)DAT_00735684);
      thunk_FUN_00873065((int)DAT_00735686);
      FUN_004b6990(PTR_DAT_00575acc);
      FUN_004cf960(DAT_007d1f54,2,local_10,&local_c,local_18);
      if (DAT_007355d0 < 0x1000) {
        if (DAT_005914d6 == '\0') {
          FUN_004cfd40(local_c,0);
        }
        else {
          FUN_004cfd40(local_c,1);
        }
      }
      else {
        FUN_004cfd40(local_c,1);
      }
      if ((DAT_005914d8 != '\0') && (DAT_00596d27 != '\0')) {
        FUN_004cf960(DAT_007d1f54,0x15,local_10,&local_c,local_18);
        FUN_004cfd40(local_c,0);
      }
      FUN_004cf960(DAT_007d1f54,8,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914d0 != '\0');
      FUN_004cf960(DAT_007d1f54,0xb,local_10,&local_c,local_18);
      FUN_008758a0(local_c,DAT_005914d9 != '\0');
      FUN_004cf960(DAT_007d1f54,9,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914d3 == '\0');
      FUN_004cf960(DAT_007d1f54,10,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914d5 == '\0');
      FUN_004cf960(DAT_007d1f54,0xc,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914da != '\0');
      FUN_004cf960(DAT_007d1f54,0xd,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914db != '\0');
      FUN_004cf960(DAT_007d1f54,0xe,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914dd != '\0');
      FUN_004cf960(DAT_007d1f54,0xf,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914dc != '\0');
      FUN_004cf960(DAT_007d1f54,0x12,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914d7 != '\0');
      FUN_004cf960(DAT_007d1f54,0x14,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914de != '\0');
      FUN_004cf960(DAT_007d1f54,0x15,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914e0 == '\0');
      FUN_004cf960(DAT_007d1f54,0x16,local_10,&local_c,local_18);
      FUN_004cfd40(local_c,DAT_005914e1 == '\0');
      FUN_004cf960(DAT_007d1f54,5,local_10,&local_c,local_18);
      if ((DAT_005914e2 < 0) || (8 < DAT_005914e2)) {
        FUN_004cfb90(local_c,&DAT_0056cf0c);
      }
      else {
        FUN_004b8ca0(auStack_118,0x88,DAT_005914e2 + 1);
        FUN_004cfb90(local_c,auStack_118);
      }
      FUN_004cf960(DAT_007d1f54,0x18,0,&local_c,local_18);
      if (local_c != 0) {
        if (DAT_005914e4 < 7) {
          FUN_004b8ca0(auStack_118,0x8b,DAT_005914e4 + 1);
          puVar8 = auStack_118;
        }
        else {
          puVar8 = &DAT_0056cf0c;
        }
        FUN_004cfb90(local_c,puVar8);
      }
      DAT_007d1fa2 = DAT_005914d9 != DAT_005914d8;
      if ((DAT_00596d27 != '\0') &&
         ((((DAT_005914da != cVar2 || (DAT_005914db != cVar3)) || (DAT_005914dd != cVar5)) ||
          ((DAT_005914dc != cVar4 || (DAT_005914e4 != sVar6)))))) {
        DAT_007d1fa2 = true;
      }
      FUN_004cfdd0(0,&sStack_e);
      if (sStack_e == 1) {
        FUN_004c7820();
        bVar1 = true;
      }
      if (sStack_e == 8) {
        DAT_005914d0 = DAT_005914d0 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if ((sStack_e == 2) && (DAT_007355d0 < 0x1000)) {
        DAT_005914d6 = DAT_005914d6 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0xb) {
        DAT_00bec178 = DAT_00bec178 == '\0';
        FUN_008758ce(DAT_007d1f54);
      }
      if (sStack_e == 9) {
        DAT_005914d3 = DAT_005914d3 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 10) {
        DAT_005914d5 = DAT_005914d5 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0xc) {
        DAT_005914da = DAT_005914da == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0xd) {
        DAT_005914db = DAT_005914db == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0xe) {
        DAT_005914dd = DAT_005914dd == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0xf) {
        DAT_005914dc = DAT_005914dc == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0x12) {
        DAT_005914d7 = DAT_005914d7 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0x14) {
        DAT_005914de = DAT_005914de == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0x15) {
        DAT_005914e0 = DAT_005914e0 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0x16) {
        DAT_005914e1 = DAT_005914e1 == '\0';
        FUN_004cfdb0(DAT_007d1f54);
      }
      if (sStack_e == 0x10) {
        FUN_0048b280();
        FUN_004cfdb0(DAT_007d1f54);
        if ((DAT_00596d27 != '\0') && (DAT_00596d38 != '\0')) {
          FUN_0048c3c0();
          FUN_004873b0(1);
        }
        FUN_0049d630(DAT_007d1f54,1);
      }
      if (sStack_e == 7) {
        if (DAT_005914e2 < 8) {
          DAT_005914e2 = DAT_005914e2 + 1;
          FUN_004cfdb0(DAT_007d1f54);
        }
        else {
          DAT_005914e2 = 8;
        }
        FUN_004ab8d0(1);
        FUN_0046ab60();
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      if (sStack_e == 6) {
        if (DAT_005914e2 < 1) {
          DAT_005914e2 = 0;
        }
        else {
          DAT_005914e2 = DAT_005914e2 + -1;
          FUN_004cfdb0(DAT_007d1f54);
        }
        FUN_004ab8d0(1);
        FUN_0046ab60();
        FUN_0046aad0(DAT_00591570,1,(int)DAT_007353f2,(int)DAT_007353f2);
      }
      if (sStack_e == 0x1a) {
        if (DAT_005914e4 < 6) {
          DAT_005914e4 = DAT_005914e4 + 1;
          FUN_004cfdb0(DAT_007d1f54);
        }
        else {
          DAT_005914e4 = 6;
        }
      }
      if (sStack_e == 0x19) {
        if (DAT_005914e4 < 1) {
          DAT_005914e4 = 0;
        }
        else {
          DAT_005914e4 = DAT_005914e4 + -1;
          FUN_004cfdb0(DAT_007d1f54);
        }
      }
    } while (!bVar1);
    if (DAT_00596d1c != 0) {
      FUN_00477c70(DAT_00596d10);
    }
    FUN_004cf890(DAT_007d1f54);
    DAT_007d1f54 = 0;
    if (DAT_005914d0 == '\0') {
      FUN_004ab820(0);
    }
    return;
  }
  return;
}

