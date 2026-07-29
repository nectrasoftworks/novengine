/*
 * Auto-exported by FindUiAnchors.java
 * Function: FUN_00440410
 * Entry: 00440410
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00440410(short param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  float fVar4;
  float fVar5;
  char cVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  
  iVar8 = (int)param_1;
  iVar9 = iVar8 * 0x8e6;
  if (*(short *)(iVar9 + 0x3d + DAT_005914b4) != -1) {
    FUN_0046ba10();
    FUN_004d6030(&DAT_00774af4,&DAT_0056bd88,3);
    FUN_004c6d50(&DAT_00774af4,(int)*(short *)(iVar9 + 0x3d + DAT_005914b4));
    FUN_004444f0(0,(int)param_1);
    FUN_004d6030(&DAT_00731b0c,&DAT_00774af4,0x1ffe);
    FUN_004982a0(0,0,1);
  }
  iVar10 = iVar8 * 0x8e6;
  *(undefined1 *)(DAT_005914b8 + iVar8 * 0x14) = 0;
  FUN_00470220("mission success",DAT_005914b4 + iVar10 + 0x7e6,1,
               (int)(short)(*(short *)(iVar10 + 0x4d + DAT_005914b4) + 0x80),
               DAT_005914b4 + iVar10 + 0x3ea);
  FUN_00448050(DAT_005914b4 + iVar10 + 0x3ea,(int)param_1);
  if (0 < *(short *)(iVar10 + 0x20 + DAT_005914b4)) {
    FUN_004701b0(&DAT_00735458);
    FUN_00470120(": incrementing date ");
    iVar8 = iVar8 * 0x8e6;
    FUN_004701f0((int)*(short *)(iVar8 + 0x20 + DAT_005914b4));
    FUN_00470120(" days for mission ");
    FUN_004701f0(*(short *)(iVar8 + 0x4d + DAT_005914b4) + 0x80);
    FUN_00470120(" completion post increment\n");
    sVar7 = 0;
    if (0 < *(short *)(iVar8 + 0x20 + DAT_005914b4)) {
      do {
        FUN_00466cb0();
        sVar7 = sVar7 + 1;
      } while (sVar7 < *(short *)(iVar9 + 0x20 + DAT_005914b4));
    }
  }
  sVar7 = *(short *)(iVar9 + 0x1c + DAT_005914b4);
  if ((-1 < sVar7) && (sVar7 < 0x100)) {
    sVar7 = 0;
    iVar8 = 0;
    do {
      sVar1 = *(short *)(iVar9 + 0x1c + DAT_005914b4);
      sVar2 = *(short *)(DAT_005912b0 + 8 + iVar8);
      if (sVar2 == sVar1) {
        (&DAT_00733bc8)[sVar7] = (&DAT_00733bc8)[sVar7] + *(short *)(iVar9 + 0x1e + DAT_005914b4);
      }
      else if (sVar2 != -1) {
        cVar6 = FUN_0046bdf0((int)sVar2,(int)sVar1);
        if (cVar6 == '\0') {
          cVar6 = FUN_0046bc90((int)*(short *)(DAT_005912b0 + 8 + iVar8),
                               (int)*(short *)(iVar9 + 0x1c + DAT_005914b4));
          if (cVar6 != '\0') {
            fVar4 = (float)(int)(short)(&DAT_00733bc8)[sVar7] +
                    (float)(int)*(short *)(iVar9 + 0x1e + DAT_005914b4) * (float)_DAT_00575500;
            fVar5 = fVar4 - (float)(int)ROUND(fVar4);
            if ((int)fVar4 < 0) {
              uVar3 = (ushort)(0 < (int)fVar5);
            }
            else {
              uVar3 = -(ushort)(0x80000000 < (uint)fVar5);
            }
            (&DAT_00733bc8)[sVar7] = (short)(int)ROUND(fVar4) + uVar3;
          }
        }
        else {
          fVar4 = (float)(int)(short)(&DAT_00733bc8)[sVar7] -
                  (float)(int)*(short *)(iVar9 + 0x1e + DAT_005914b4) * (float)_DAT_00575500;
          fVar5 = fVar4 - (float)(int)ROUND(fVar4);
          if ((int)fVar4 < 0) {
            uVar3 = (ushort)(0 < (int)fVar5);
          }
          else {
            uVar3 = -(ushort)(0x80000000 < (uint)fVar5);
          }
          (&DAT_00733bc8)[sVar7] = (short)(int)ROUND(fVar4) + uVar3;
        }
      }
      sVar7 = sVar7 + 1;
      iVar8 = iVar8 + 0x1fc;
    } while (sVar7 < 0x800);
  }
  FUN_00440750(*(undefined4 *)(iVar9 + 0x22 + DAT_005914b4));
  DAT_00734c1e = 0xffff;
  return;
}

