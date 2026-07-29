/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_004438d0
 * Entry: 004438d0
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004438d0(short param_1,short param_2)

{
  short sVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = (int)param_1;
  iVar3 = iVar4 * 0x8e6;
  cVar2 = FUN_0046efd0((int)*(short *)(DAT_005914b4 + iVar3),(int)param_2);
  if (cVar2 != '\0') {
    if ((*(short *)(iVar3 + 0x16 + DAT_005914b4) == 1) &&
       (*(char *)(iVar3 + 0x33 + DAT_005914b4) == '\0')) {
      cVar2 = FUN_00440370((int)*(short *)(iVar4 * 0x8e6 + 0x12 + DAT_005914b4),
                           (int)*(short *)(iVar4 * 0x8e6 + 0x14 + DAT_005914b4));
      if (cVar2 != '\0') {
        iVar5 = iVar4 * 0x8e6;
        *(undefined1 *)(iVar5 + 0x33 + DAT_005914b4) = 1;
        *(undefined1 *)(DAT_005914b8 + 1 + iVar4 * 0x14) = 1;
        FUN_00470220("doing mission cargo pickup",DAT_005914b4 + iVar5 + 0x7e6,1,
                     (int)(short)(*(short *)(iVar5 + 0x4d + DAT_005914b4) + 0x80),&DAT_0056bd88);
        if (*(short *)(iVar5 + 0x39 + DAT_005914b4) != -1) {
          FUN_0046ba10();
          FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
          FUN_004c6d50(&DAT_00774af4,(int)*(short *)(iVar3 + 0x39 + DAT_005914b4));
          FUN_004444f0(0,(int)param_1);
          FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
          FUN_004982a0(0,0,1);
        }
      }
    }
    else {
      *(undefined1 *)(DAT_005914b8 + 1 + iVar4 * 0x14) = 1;
    }
    if ((*(short *)(iVar3 + 0x18 + DAT_005914b4) == 0) &&
       (*(char *)(iVar3 + 0x33 + DAT_005914b4) != '\0')) {
      iVar5 = iVar4 * 0x8e6;
      *(undefined1 *)(iVar5 + 0x33 + DAT_005914b4) = 0;
      FUN_00470220("doing mission cargo dropoff",DAT_005914b4 + iVar5 + 0x7e6,1,
                   (int)(short)(*(short *)(iVar5 + 0x4d + DAT_005914b4) + 0x80),&DAT_0056bd88);
      if (*(short *)(iVar5 + 0x3b + DAT_005914b4) != -1) {
        FUN_0046ba10();
        FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
        FUN_004c6d50(&DAT_00774af4,(int)*(short *)(iVar3 + 0x3b + DAT_005914b4));
        FUN_004444f0(0,(int)param_1);
        FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
        FUN_004982a0(0,0,1);
        FUN_0046d4b0();
      }
      DAT_00596d22 = 1;
    }
  }
  cVar2 = FUN_0046efd0((int)*(short *)(iVar3 + 4 + DAT_005914b4),(int)param_2);
  if ((((cVar2 != '\0') && (*(short *)(iVar3 + 0x18 + DAT_005914b4) == 1)) &&
      (*(char *)(iVar3 + 0x33 + DAT_005914b4) != '\0')) &&
     (((*(char *)(DAT_005914b8 + 2 + iVar4 * 0x14) != '\0' ||
       (sVar1 = *(short *)(iVar3 + 10 + DAT_005914b4), sVar1 == -1)) ||
      ((sVar1 == 3 && (*(short *)(iVar3 + 0x26 + DAT_005914b4) < 1)))))) {
    iVar4 = iVar4 * 0x8e6;
    *(undefined1 *)(iVar4 + 0x33 + DAT_005914b4) = 0;
    FUN_00470220("doing mission cargo dropoff",DAT_005914b4 + iVar4 + 0x7e6,1,
                 (int)(short)(*(short *)(iVar4 + 0x4d + DAT_005914b4) + 0x80),&DAT_0056bd88);
    if (*(short *)(iVar4 + 0x3b + DAT_005914b4) != -1) {
      FUN_0046ba10();
      FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
      FUN_004c6d50(&DAT_00774af4,(int)*(short *)(iVar3 + 0x3b + DAT_005914b4));
      FUN_004444f0(0,(int)param_1);
      FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
      FUN_004982a0(0,0,1);
    }
    DAT_00596d22 = 1;
  }
  return;
}

