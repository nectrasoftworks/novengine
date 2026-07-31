/*
 * Auto-exported by tools/ghidra/ExportAnchors.java
 * Program: EV Nova.exe
 * Function: FUN_00402e50
 * Entry: 00402e50
 * Hint: 
 * DO NOT paste into novengine — clean-room reference only.
 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00402e50(int param_1)

{
  ushort uVar1;
  float fVar2;
  char cVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  int iVar7;
  bool bVar8;
  float10 fVar9;
  
  cVar3 = FUN_004687b0(param_1);
  if (cVar3 != '\0') {
    return;
  }
  sVar4 = *(short *)(param_1 + 0xc8c8);
  if ((sVar4 != 9) && (sVar4 != 0xf)) {
    if (sVar4 != 0x16) {
      if (((*(short *)(param_1 + 0x98) != -1) && (_DAT_00575004 < *(float *)(param_1 + 0x50))) &&
         (*(float *)(param_1 + 0x50) <= _DAT_00575000)) {
        uVar1 = *(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88);
        if ((uVar1 & 4) == 0) {
          if (((uVar1 & 0x40) != 0) && (cVar3 = FUN_0040f6d0(param_1), cVar3 != '\0')) {
            *(undefined2 *)(param_1 + 0x70) = 0xffff;
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
          }
        }
        else {
          cVar3 = FUN_0040f6d0(param_1);
          if ((cVar3 == '\0') && (cVar3 = FUN_00464a90(DAT_005912a0,param_1), cVar3 != '\0')) {
            FUN_00410700(param_1);
            *(undefined2 *)(param_1 + 0x70) = 0;
            *(undefined2 *)(param_1 + 0x96) = 1;
          }
        }
      }
      if (((*(short *)(param_1 + 0xc8ca) == 4) && (*(short *)(param_1 + 0xc8c8) != 2)) &&
         (*(short *)(param_1 + 0xc8c8) != 0xb)) {
        *(undefined2 *)(param_1 + 0xc8c8) = 2;
      }
      if (*(short *)(param_1 + 0xc8c8) == 0) {
        if (*(short *)(param_1 + 0x70) == -1) {
          if (*(float *)(param_1 + 0x50) <= _DAT_00575000) {
            FUN_0040e020(param_1);
            if (*(short *)(param_1 + 0x70) == -1) {
              cVar3 = FUN_0040cd80(param_1,(int)*(short *)(param_1 + 0x74));
              if (cVar3 == '\0') {
                *(undefined2 *)(param_1 + 0x6c) = 0xffff;
                uVar5 = FUN_0040c790(param_1,0,0);
                *(undefined2 *)(param_1 + 0x6c) = uVar5;
                if (*(short *)(param_1 + 0x6c) == -1) {
                  cVar3 = FUN_00415b80(param_1);
                  if (cVar3 == '\0') {
                    *(undefined2 *)(param_1 + 0xc8c8) = 6;
                  }
                  else {
                    FUN_00410670(param_1);
                  }
                }
                else {
                  *(undefined2 *)(param_1 + 0x6a) = 2;
                  *(undefined2 *)(param_1 + 0xc8c8) = 1;
                }
              }
              else {
                cVar3 = FUN_00415b80(param_1);
                if (cVar3 == '\0') {
                  *(undefined2 *)(param_1 + 0xc8c8) = 6;
                }
                else {
                  FUN_00410670(param_1);
                }
              }
            }
            else {
              *(undefined2 *)(param_1 + 0xc8c8) = 4;
            }
            if (*(short *)(param_1 + 0x70) == -1) {
              cVar3 = FUN_0040cd80(param_1,(int)*(short *)(param_1 + 0x74));
              if (cVar3 == '\0') {
                *(undefined2 *)(param_1 + 0x6c) = 0xffff;
                uVar5 = FUN_0040c790(param_1,0,0);
                *(undefined2 *)(param_1 + 0x6c) = uVar5;
                if (*(short *)(param_1 + 0x6c) == -1) {
                  cVar3 = FUN_00415b80(param_1);
                  if (cVar3 == '\0') {
                    *(undefined2 *)(param_1 + 0xc8c8) = 6;
                  }
                  else {
                    FUN_00410670(param_1);
                  }
                }
                else {
                  *(undefined2 *)(param_1 + 0x6a) = 2;
                  *(undefined2 *)(param_1 + 0xc8c8) = 1;
                }
              }
              else {
                cVar3 = FUN_00415b80(param_1);
                if (cVar3 == '\0') {
                  *(undefined2 *)(param_1 + 0xc8c8) = 6;
                }
                else {
                  FUN_00410670(param_1);
                }
              }
            }
          }
        }
        else if (*(float *)(param_1 + 0x50) <= _DAT_00575000) {
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
        }
      }
      if (((0 < *(short *)(param_1 + 0x96)) && (*(short *)(param_1 + 0x70) != -1)) &&
         ((*(float *)(param_1 + 0x50) <= _DAT_00575000 &&
          ((*(short *)(param_1 + 0xc8c8) != 7 && (*(short *)(param_1 + 0xc8c8) != 3)))))) {
        *(undefined2 *)(param_1 + 0xc8c8) = 4;
      }
      sVar4 = *(short *)(param_1 + 0xc8c8);
      if (((sVar4 == 1) || (sVar4 == 0x14)) || (sVar4 == 2)) {
        if (*(short *)(param_1 + 0x70) == -1) {
          if (((sVar4 != 3) && (*(float *)(param_1 + 0x50) <= _DAT_00575000)) &&
             (FUN_0040e020(param_1), *(short *)(param_1 + 0x70) != -1)) {
            *(undefined2 *)(param_1 + 0xc8c8) = 4;
          }
        }
        else if ((*(float *)(param_1 + 0x50) <= _DAT_00575000) && (sVar4 != 7)) {
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
        }
      }
      if (*(short *)(param_1 + 0xc8c8) == 6) {
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        FUN_0040e020(param_1);
        if (*(short *)(param_1 + 0x70) == -1) {
          sVar6 = 0;
          sVar4 = 1;
          iVar7 = 0xc948;
          do {
            if ((((*(short *)(param_1 + 0x86) == *(short *)(DAT_005912a0 + 0x9a + iVar7)) &&
                 (*(char *)(DAT_005912a0 + 0xb8 + iVar7) != '\0')) &&
                (*(short *)(DAT_005912a0 + 0x88 + iVar7) == 5)) &&
               ((*(short *)(DAT_005912a0 + 0x8c + iVar7) == -1 &&
                (cVar3 = FUN_004687b0(DAT_005912a0 + iVar7), cVar3 == '\0')))) {
              sVar6 = sVar6 + 1;
            }
            sVar4 = sVar4 + 1;
            iVar7 = iVar7 + 0xc948;
          } while (sVar4 < 0x40);
          if (sVar6 == 0) {
            *(undefined2 *)(param_1 + 0xc8c8) = 0;
          }
        }
      }
      if (((*(short *)(param_1 + 0x70) != -1) && (*(short *)(param_1 + 0xc8c8) == 4)) &&
         (((iVar7 = *(short *)(param_1 + 0x70) * 0xc948,
           *(char *)(iVar7 + 0xb8 + DAT_005912a0) == '\0' ||
           (cVar3 = FUN_004688e0(DAT_005912a0 + iVar7), cVar3 != '\0')) ||
          ((cVar3 = FUN_004687b0(*(short *)(param_1 + 0x70) * 0xc948 + DAT_005912a0), cVar3 != '\0'
           && (cVar3 = FUN_00415c10(param_1), cVar3 == '\0')))))) {
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
      }
      if ((((*(short *)(param_1 + 0x70) != -1) && (*(short *)(param_1 + 0x98) != -1)) &&
          (*(short *)(param_1 + 0xc8c8) == 4)) &&
         ((((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88) & 0x10) != 0 &&
           (fVar9 = (float10)FUN_00463550(param_1),
           (byte)((float10)*(float *)(param_1 + 0x54) < fVar9 * (float10)_DAT_00575038 |
                 (byte)((ushort)((ushort)(NAN((float10)*(float *)(param_1 + 0x54)) ||
                                         NAN(fVar9 * (float10)_DAT_00575038)) << 10) >> 8)) == 1))
          && (_DAT_00575000 <= *(float *)(param_1 + 0xc914))))) {
        sVar4 = *(short *)(DAT_005912b0 + 0xbe + *(short *)(param_1 + 0x74) * 0x1fc);
        if (sVar4 == -1) {
          if (*(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) <
              *(float *)(param_1 + 0xc914)) {
            *(undefined2 *)(param_1 + 0xc8c8) = 3;
          }
        }
        else {
          cVar3 = FUN_0046bc90((int)*(short *)(param_1 + 0x98),
                               (int)*(short *)(DAT_005914a4 + 2 + sVar4 * 0x124));
          if (cVar3 == '\0') {
            bVar8 = *(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) <
                    *(float *)(param_1 + 0xc914);
          }
          else if (*(float *)(DAT_005912b0 + 200 + *(short *)(param_1 + 0x74) * 0x1fc) <=
                   _DAT_00575000) {
            bVar8 = *(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) <
                    *(float *)(param_1 + 0xc914);
          }
          else {
            fVar2 = *(float *)(DAT_005912d0 + 0x60 + *(short *)(param_1 + 0x98) * 0x88) *
                    _DAT_00575040;
            bVar8 = (byte)(fVar2 < *(float *)(param_1 + 0xc914) |
                          (byte)((ushort)((ushort)(NAN(fVar2) || NAN(*(float *)(param_1 + 0xc914)))
                                         << 10) >> 8)) == 1;
          }
          if (bVar8) {
            *(undefined2 *)(param_1 + 0xc8c8) = 3;
          }
        }
      }
      if (((*(short *)(param_1 + 0x70) != -1) && (*(short *)(param_1 + 0xc8c8) != 7)) &&
         (*(short *)(param_1 + 0xc8c8) != 3)) {
        if (*(float *)(param_1 + 0x50) <= _DAT_00575000) {
          *(undefined2 *)(param_1 + 0xc8c8) = 4;
        }
        if (*(short *)(param_1 + 0xc8d0) == -1) {
          iVar7 = -0x7fff;
          if (*(short *)(param_1 + 0xc8cc) == 1) {
            fVar9 = (float10)FUN_00463550(param_1);
            fVar9 = fVar9 * (float10)_DAT_00575048;
            iVar7 = (int)ROUND(fVar9);
            if ((int)(float)fVar9 < 0) {
              iVar7 = iVar7 + (uint)(0 < (int)(float)(fVar9 - (float10)iVar7));
            }
            else {
              iVar7 = iVar7 - (uint)(0x80000000 < (uint)(float)(fVar9 - (float10)iVar7));
            }
          }
          if (*(short *)(param_1 + 0xc8cc) == 2) {
            fVar9 = (float10)FUN_00463550(param_1);
            fVar9 = fVar9 * (float10)_DAT_00575050;
            iVar7 = (int)ROUND(fVar9);
            if ((int)(float)fVar9 < 0) {
              iVar7 = iVar7 + (uint)(0 < (int)(float)(fVar9 - (float10)iVar7));
            }
            else {
              iVar7 = iVar7 - (uint)(0x80000000 < (uint)(float)(fVar9 - (float10)iVar7));
            }
          }
          if (*(short *)(param_1 + 0xc8cc) == 4) {
            iVar7 = -0x7fff;
          }
        }
        else {
          fVar9 = (float10)FUN_00463550(param_1);
          fVar9 = (float10)(int)*(short *)(DAT_005912d4 + 8 + *(short *)(param_1 + 0xc8d0) * 0x794)
                  * (float10)_DAT_00575020 * fVar9;
          iVar7 = (int)ROUND(fVar9);
          if ((int)(float)fVar9 < 0) {
            iVar7 = iVar7 + (uint)(0 < (int)(float)(fVar9 - (float10)iVar7));
          }
          else {
            iVar7 = iVar7 - (uint)(0x80000000 < (uint)(float)(fVar9 - (float10)iVar7));
          }
        }
        if (((((*(float *)(param_1 + 0x54) < (float)iVar7) && (*(short *)(param_1 + 0x9a) == -1)) &&
             (*(short *)(param_1 + 0x98) != -1)) &&
            (((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88) & 0x10) != 0 &&
             (sVar4 = *(short *)(param_1 + 0xc8c8), sVar4 != 2)))) &&
           ((sVar4 != 3 && (sVar4 != 0xb)))) {
          *(undefined2 *)(param_1 + 0xc8c8) = 3;
        }
        if ((((*(ushort *)(DAT_005912a4 + 0x9ea + *(short *)(param_1 + 0x76) * 0xabc) & 0x80) != 0)
            && (sVar4 = FUN_004138a0(param_1), sVar4 != 0)) &&
           ((sVar4 = *(short *)(param_1 + 0xc8c8), sVar4 != 2 && ((sVar4 != 3 && (sVar4 != 0xb))))))
        {
          *(undefined2 *)(param_1 + 0xc8c8) = 3;
        }
      }
      if ((*(short *)(param_1 + 0xc8c8) == 2) && (cVar3 = FUN_00415b80(param_1), cVar3 == '\0')) {
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
        uVar5 = FUN_0040c790(param_1,0,0);
        *(undefined2 *)(param_1 + 0x6c) = uVar5;
        if (*(short *)(param_1 + 0x6c) == -1) {
          cVar3 = FUN_00415b80(param_1);
          if (cVar3 == '\0') {
            *(undefined2 *)(param_1 + 0xc8c8) = 6;
          }
          else {
            FUN_00410670(param_1);
          }
        }
        else {
          *(undefined2 *)(param_1 + 0x6a) = 2;
          *(undefined2 *)(param_1 + 0xc8c8) = 1;
        }
      }
      if ((*(short *)(param_1 + 0xc8c8) == 4) && (sVar4 = FUN_004138a0(param_1), sVar4 == 2)) {
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
        *(undefined2 *)(param_1 + 0xc8ca) = 0;
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      }
      return;
    }
    return;
  }
  return;
}

