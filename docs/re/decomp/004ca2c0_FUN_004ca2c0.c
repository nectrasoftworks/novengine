/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_004ca2c0
 * Entry: 004ca2c0
 * DO NOT paste into novengine — clean-room reference only.
 */


void FUN_004ca2c0(void)

{
  short sVar1;
  char cVar2;
  short sVar3;
  int iVar4;
  undefined **ppuVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  short sVar9;
  undefined8 uVar10;
  short local_120;
  short local_11e;
  short local_11c;
  undefined4 local_11a;
  short sStack_118;
  undefined1 local_110 [256];
  
  if (*(short *)(DAT_005912a4 + 0xab8 + DAT_007356e0 * 0xabc) == 0) {
    return;
  }
  iVar4 = FUN_004f1180("pilotlog.txt",&DAT_0056e495);
  if (iVar4 != 0) {
    FUN_004f1000();
    iVar4 = FUN_004f1180("pilotlog.txt",&DAT_0056e4a9);
    if (iVar4 == 0) {
      return;
    }
    FUN_004f0eb0(iVar4,"EV Nova pilot data dump\n\n");
    FUN_004bbb10();
    FUN_004f0eb0(iVar4,"Output on %i/%i/%i at ",(int)local_11e,(int)local_11c,(int)local_120);
    sVar3 = (short)local_11a;
    if (sVar3 < 0xc) {
      FUN_004f0eb0(iVar4,"%i:%02i AM",(int)sVar3,(int)sStack_118);
    }
    else {
      if (sVar3 == 0xc) {
        uVar10 = CONCAT44((int)sStack_118,0xc);
      }
      else {
        uVar10 = CONCAT44((int)sStack_118,sVar3 + -0xc);
      }
      FUN_004f0eb0(iVar4,"%i:%02i PM",uVar10);
    }
    FUN_004f0eb0(iVar4,&DAT_0056e4ed);
    FUN_004f0eb0(iVar4,"Game version:      %s","1.0.A");
    FUN_004f0eb0(iVar4,&DAT_0056e4ed);
    FUN_004f0eb0(iVar4,"Plugins loaded:\n");
    sVar3 = FUN_0046f690("Nova Plug-Ins",&DAT_0056de01,iVar4);
    if (sVar3 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,&DAT_0056dfbd);
    FUN_0046eeb0(local_110,&DAT_005997cc);
    FUN_0046d250();
    FUN_004f0eb0(iVar4,"Pilot name:        %s\n",local_110);
    FUN_0046eeb0(local_110,&DAT_005999cc);
    FUN_0046d250();
    FUN_004f0eb0(iVar4,"Pilot nickname:    %s\n",local_110);
    if (DAT_00734c1c == 0) {
      pcVar6 = "female";
    }
    else {
      pcVar6 = "male";
    }
    FUN_004f0eb0(iVar4,"Pilot gender:      %s\n",pcVar6);
    if (DAT_00596d2f == '\0') {
      ppuVar5 = (undefined **)&DAT_0056e559;
    }
    else {
      ppuVar5 = &PTR_DAT_0056e555;
    }
    FUN_004f0eb0(iVar4,"Strict play:       %s\n",ppuVar5);
    if (DAT_00596d35 == '\0') {
      ppuVar5 = (undefined **)&DAT_0056e559;
    }
    else {
      ppuVar5 = &PTR_DAT_0056e555;
    }
    FUN_004f0eb0(iVar4,"Seen intro screen: %s\n",ppuVar5);
    FUN_0046eeb0(local_110,&DAT_00599acc);
    FUN_0046d250();
    FUN_004f0eb0(iVar4,"Ship name:         %s\n",local_110);
    FUN_0046eeb0(local_110,*(short *)(DAT_005912a0 + 0x76) * 0xabc + DAT_005912a4 + 0x6c);
    FUN_0046d250();
    FUN_004f0eb0(iVar4,"Ship type:         %s (%i)\n",local_110,
                 *(short *)(DAT_005912a0 + 0x76) + 0x80);
    FUN_0046eeb0(local_110,*(short *)(DAT_005912a0 + 0x74) * 0x1fc + DAT_005912b0 + 0xcc);
    FUN_0046d250();
    FUN_004f0eb0(iVar4,"Current system:    %s (%i)\n",local_110,
                 *(short *)(DAT_005912a0 + 0x74) + 0x80);
    FUN_004f0eb0(iVar4,"Legal status:      %i (in system %i)\n",
                 (int)(short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)],
                 *(short *)(DAT_005912a0 + 0x74) + 0x80);
    FUN_004f0eb0(iVar4,"Game date:         %i/%i/%i\n",(int)DAT_00735458._2_2_,
                 (int)(short)DAT_0073545c,(int)(short)DAT_00735458);
    FUN_004f0eb0(iVar4,"Fuel:              %0.2f\n",(double)*(float *)(DAT_005912a0 + 0x38));
    FUN_004f0eb0(iVar4,"Cash:              %i\n",*(undefined4 *)(DAT_005912a0 + 0xa0));
    FUN_004f0eb0(iVar4,"Kills:             %i\n",DAT_00735444);
    FUN_004f0eb0(iVar4,"\nCurrent cargo:\n");
    sVar9 = 0;
    sVar3 = 0;
    do {
      sVar1 = *(short *)(DAT_005912a0 + 0x7a + sVar3 * 2);
      if (0 < sVar1) {
        FUN_004f0eb0(iVar4,"  commodity %i: %i\n",(int)sVar3,(int)sVar1);
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
    } while (sVar3 < 6);
    sVar3 = 0;
    iVar7 = 0;
    do {
      sVar1 = *(short *)(DAT_005914bc + 0x22 + iVar7);
      if (0 < sVar1) {
        FUN_004f0eb0(iVar4,"  junk type %i: %i\n",sVar3 + 0x80,(int)sVar1);
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0x526;
    } while (sVar3 < 0x80);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nActive missions:\n");
    sVar9 = 0;
    iVar8 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if (*(char *)(DAT_005914b8 + iVar8) != '\0') {
        sVar3 = sVar3 + 1;
        FUN_0046eeb0(local_110,DAT_005914b4 + iVar7 + 0x7e6);
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"  %s (%i):\n",local_110);
        FUN_004f0eb0(iVar4,"    travelObjComplete:        %s\n");
        FUN_004f0eb0(iVar4,"    shipObjComplete:          %s\n");
        FUN_004f0eb0(iVar4,"    missionFailed:            %s\n");
        FUN_004f0eb0(iVar4,"    flags:                    %04X\n");
        FUN_004f0eb0(iVar4,"    flags2:                   %04X\n");
        FUN_004f0eb0(iVar4,"    canAbort:                 %s\n");
        FUN_004f0eb0(iVar4,"    timeLeft:                 %i\n");
        FUN_004f0eb0(iVar4,"    destStellar:              %i\n");
        FUN_004f0eb0(iVar4,"    returnStellar:            %i\n");
        FUN_004f0eb0(iVar4,"    initialShipCount:         %i\n");
        FUN_004f0eb0(iVar4,"    specialShipCount:         %i\n");
        FUN_004f0eb0(iVar4,"    specialShipDude:          %i\n");
        FUN_004f0eb0(iVar4,"    specialShipGoal:          %i\n");
        FUN_004f0eb0(iVar4,"    specialShipBehavior:      %i\n");
        FUN_004f0eb0(iVar4,"    specialShipStart:         %i\n");
        FUN_004f0eb0(iVar4,"    specialShipSyst:          %i\n");
        FUN_004f0eb0(iVar4,"    specialShipsKilled:       %i\n");
        FUN_004f0eb0(iVar4,"    specialShipsBoarded:      %i\n");
        FUN_004f0eb0(iVar4,"    specialShipsDisabled:     %i\n");
        FUN_004f0eb0(iVar4,"    specialShipsJumpedIn:     %i\n");
        FUN_004f0eb0(iVar4,"    specialShipsJumpedOut:    %i\n");
        FUN_004f0eb0(iVar4,"    specialShipNameIndex:     %i\n");
        FUN_004f0eb0(iVar4,"    specialShipSubtitleIndex: %i\n");
        FUN_004f0eb0(iVar4,"    specialShipPreselectType: %i\n");
        FUN_004f0eb0(iVar4,"    auxShipCount:             %i\n");
        FUN_004f0eb0(iVar4,"    auxShipsLeft:             %i\n");
        FUN_004f0eb0(iVar4,"    auxShipDude:              %i\n");
        FUN_004f0eb0(iVar4,"    auxShipSyst:              %i\n");
        FUN_004f0eb0(iVar4,"    cargoType:                %i\n");
        FUN_004f0eb0(iVar4,"    cargoQty:                 %i\n");
        FUN_004f0eb0(iVar4,"    pickupMode:               %i\n");
        FUN_004f0eb0(iVar4,"    dropoffMode:              %i\n");
        FUN_004f0eb0(iVar4,"    cargoLoaded:              %s\n");
        FUN_004f0eb0(iVar4,"    scanMask:                 %04X\n");
        FUN_004f0eb0(iVar4,"    compGovt:                 %i\n");
        FUN_004f0eb0(iVar4,"    compReward:               %i\n");
        FUN_004f0eb0(iVar4,"    datePostIncrement:        %i\n");
        FUN_004f0eb0(iVar4,"    pay:                      %i\n");
        FUN_004f0eb0();
      }
      sVar9 = sVar9 + 1;
      iVar8 = iVar8 + 0x14;
      iVar7 = iVar7 + 0x8e6;
    } while (sVar9 < 0x10);
    if (sVar3 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nMission bits currently set:\n");
    sVar9 = 0;
    sVar3 = 0;
    do {
      if (*(char *)(DAT_005914cc + sVar3) != '\0') {
        FUN_004f0eb0(iVar4,"  b%i\n",(int)sVar3);
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
    } while (sVar3 < 10000);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nEscorts:\n");
    sVar9 = 0;
    sVar3 = 1;
    iVar7 = 0xc948;
    do {
      if ((*(char *)(DAT_005912a0 + 0xb8 + iVar7) != '\0') &&
         (*(short *)(DAT_005912a0 + 0x9a + iVar7) == 0)) {
        sVar9 = sVar9 + 1;
        FUN_0046eeb0(local_110,*(short *)(DAT_005912a0 + 0x76 + iVar7) * 0xabc + DAT_005912a4 + 0x6c
                    );
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"  %s (%i) - ",local_110);
        if (*(short *)(DAT_005912a0 + 0x88 + iVar7) == 5) {
          FUN_004f0eb0(iVar4);
        }
        else if (*(short *)(DAT_005912a0 + 0xc8d2 + iVar7) == -1) {
          if (*(char *)(DAT_005912a0 + 0xbb + iVar7) == '\0') {
            FUN_004f0eb0(iVar4);
          }
          else {
            FUN_004f0eb0(iVar4);
          }
        }
        else {
          FUN_004f0eb0(iVar4);
        }
        if (*(char *)(DAT_005912a0 + 0xbf + iVar7) != '\0') {
          FUN_004f0eb0(iVar4);
        }
        if (*(char *)(DAT_005912a0 + 0xbe + iVar7) != '\0') {
          FUN_004f0eb0(iVar4);
        }
        FUN_004f0eb0();
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0xc948;
    } while (sVar3 < 0x40);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nItems currently owned:\n");
    sVar9 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if (0 < (short)(&DAT_005993b4)[sVar9]) {
        FUN_0046eeb0(local_110,DAT_005912c8 + iVar7 + 0x2a);
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"  %i %s (%i)\n",(int)(short)(&DAT_005993b4)[sVar9]);
        sVar3 = sVar3 + 1;
      }
      sVar9 = sVar9 + 1;
      iVar7 = iVar7 + 0x37c;
    } while (sVar9 < 0x200);
    if (sVar3 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nStellars currently dominated:\n");
    sVar9 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if ((*(char *)(DAT_005912a8 + 0x45 + iVar7) != '\0') &&
         (*(char *)(DAT_005912a8 + 0x46 + iVar7) != '\0')) {
        FUN_0046eeb0(local_110,iVar7 + 0x48 + DAT_005912a8);
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"  %s (%i)\n");
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0x498;
    } while (sVar3 < 0x800);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nStellars currently destroyed:\n");
    sVar9 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if ((*(char *)(DAT_005912a8 + 0x45 + iVar7) != '\0') &&
         (cVar2 = FUN_0046e3c0(), cVar2 != '\0')) {
        FUN_0046eeb0(local_110,DAT_005912a8 + iVar7 + 0x48);
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"  %s (%i)\n",local_110);
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0x498;
    } while (sVar3 < 0x800);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nActive ranks:\n");
    sVar9 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if ((*(char *)(DAT_005914c4 + 1 + iVar7) != '\0') && (*(char *)(DAT_005914c4 + iVar7) != '\0')
         ) {
        FUN_004f0eb0(iVar4,"  %s (%i)\n",DAT_005914c4 + iVar7 + 0x1e,sVar3 + 0x80);
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0x120;
    } while (sVar3 < 0x80);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nActive disasters:\n");
    sVar9 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if ((*(char *)(DAT_0059149c + 0x20e + iVar7) != '\0') &&
         (*(short *)(DAT_0059149c + 2 + iVar7) != -1)) {
        FUN_0046eeb0(local_110,iVar7 + 0x10d + DAT_0059149c);
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"  %s (%i) on ",local_110);
        FUN_0046eeb0(local_110);
        FUN_0046d250();
        FUN_004f0eb0(iVar4,"%s (%i) - %i days left\n",local_110);
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0x210;
    } while (sVar3 < 0x100);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\nActive cron events:\n");
    sVar9 = 0;
    sVar3 = 0;
    iVar7 = 0;
    do {
      if ((*(char *)(DAT_005914c0 + 1 + iVar7) != '\0') && (*(char *)(DAT_005914c0 + iVar7) != '\0')
         ) {
        FUN_004f0eb0(iVar4,"  %i - durationCounter: %i\tholdoffCounter: %i\n",sVar3 + 0x80,
                     (int)*(short *)(DAT_005914c0 + 0x26 + iVar7),
                     (int)*(short *)(DAT_005914c0 + 0x28 + iVar7));
        sVar9 = sVar9 + 1;
      }
      sVar3 = sVar3 + 1;
      iVar7 = iVar7 + 0x350;
    } while (sVar3 < 0x200);
    if (sVar9 == 0) {
      FUN_004f0eb0(iVar4,"  none\n");
    }
    FUN_004f0eb0(iVar4,"\n\n- end of log -\n");
    FUN_004f1080();
    FUN_004f1000();
    return;
  }
  return;
}

