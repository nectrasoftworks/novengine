/* Auto-exported reference decomp of FUN_00401000 @ 00401000
 * Do NOT paste into novengine.
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00401000(int param_1,char param_2)

{
  float fVar1;
  short sVar2;
  ushort uVar3;
  float fVar4;
  bool bVar5;
  bool bVar6;
  char cVar7;
  short sVar8;
  uint uVar9;
  int iVar10;
  float10 fVar11;
  
  if (*(short *)(param_1 + 0x76) == 0x2ff) {
    fVar11 = (float10)FUN_004640a0(param_1);
    *(float *)(param_1 + 0x30) = (float)fVar11;
    fVar11 = (float10)FUN_004642e0(param_1);
    *(float *)(param_1 + 0x34) = (float)fVar11;
    fVar1 = *(float *)(param_1 + 0x44);
    fVar4 = fVar1 - (float)(int)ROUND(fVar1);
    if ((int)fVar1 < 0) {
      uVar3 = (ushort)(0 < (int)fVar4);
    }
    else {
      uVar3 = -(ushort)(0x80000000 < (uint)fVar4);
    }
    *(ushort *)(param_1 + 0x68) = (short)(int)ROUND(fVar1) + uVar3;
    *(float *)(param_1 + 0x4c) = *(float *)(param_1 + 0x4c) - (float)_DAT_00735448;
    if ((byte)(*(float *)(param_1 + 0x4c) < _DAT_00575000 |
              (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x4c)) || NAN(_DAT_00575000)) << 10)
                    >> 8)) == 1) {
      *(undefined1 *)(param_1 + 0xb8) = 0;
    }
    return;
  }
  if (DAT_00596d3b != '\0') {
    return;
  }
  bVar6 = false;
  sVar8 = *(short *)(param_1 + 0xc8d2);
  bVar5 = false;
  if (sVar8 != -1) {
    if (*(char *)(DAT_005914b8 + sVar8 * 0x14) == '\0') {
      *(undefined2 *)(param_1 + 0xc8d2) = 0xffff;
      if (*(short *)(param_1 + 0x9a) != -1) {
        *(undefined2 *)(param_1 + 0x88) =
             *(undefined2 *)(DAT_005912a4 + 0x12 + *(short *)(param_1 + 0x76) * 0xabc);
        *(undefined2 *)(param_1 + 0x9a) = 0xffff;
        FUN_00410670(param_1);
      }
    }
    else {
      sVar8 = *(short *)(DAT_005914b4 + 0xc + sVar8 * 0x8e6);
      if (sVar8 == 1) {
        cVar7 = FUN_004687b0(param_1);
        if (cVar7 == '\0') {
          *(undefined2 *)(param_1 + 0x88) = 6;
          *(undefined2 *)(param_1 + 0x9a) = 0;
        }
      }
      else if (sVar8 == 2) {
        bVar6 = true;
      }
    }
  }
  if (*(float *)(param_1 + 0x4c) <= _DAT_00575000) {
    FUN_00411d00(param_1);
  }
  if (*(char *)(param_1 + 0xc2) != '\0') {
    FUN_00413990(param_1,0);
  }
  cVar7 = FUN_004687b0(param_1);
  if ((cVar7 != '\0') && (_DAT_00575000 < *(float *)(param_1 + 0x50))) {
    *(undefined4 *)(param_1 + 0x50) = 0xbf800000;
  }
  if ((byte)(*(float *)(param_1 + 0x50) < _DAT_00575004 |
            (byte)((ushort)((ushort)(NAN(*(float *)(param_1 + 0x50)) || NAN(_DAT_00575004)) << 10)
                  >> 8)) == 1) {
    *(undefined2 *)(param_1 + 0xc8c8) = 8;
    *(undefined2 *)(param_1 + 0xc8ca) = 10;
    iVar10 = *(short *)(param_1 + 0x76) * 0xabc;
    if ((((int)*(short *)(param_1 + 0xc8fc) < *(short *)(iVar10 + 0xa00 + DAT_005912a4) + -1) &&
        (uVar3 = *(ushort *)(iVar10 + 0xa24 + DAT_005912a4), (uVar3 & 2) != 0)) &&
       (*(short *)(param_1 + 0xc8fa) == 0)) {
      if ((uVar3 & 0x80) == 0) {
        *(undefined2 *)(param_1 + 0xc8fa) = 1;
      }
      else {
        uVar9 = FUN_004d5e10();
        if (*(int *)(param_1 + 0xa8) + 0x2dU <= uVar9) {
          *(undefined2 *)(param_1 + 0xc8fa) = 1;
        }
      }
    }
  }
  else if ((*(short *)(param_1 + 0xc8ca) == 4) || (*(short *)(param_1 + 0xc8ca) == 0xd)) {
    if ((*(short *)(param_1 + 0xc8c8) == 0xb) &&
       ((*(short *)(param_1 + 0x9a) == 0 && (cVar7 = FUN_004687b0(DAT_005912a0), cVar7 != '\0')))) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      *(undefined4 *)(param_1 + 0x50) = 0xbf800000;
    }
    if ((((*(short *)(param_1 + 0xc8c8) == 0xb) && (0 < *(short *)(param_1 + 0x9a))) &&
        (*(float *)(param_1 + 0x50) <= _DAT_00575018)) &&
       ((cVar7 = FUN_004687b0(*(short *)(param_1 + 0x9a) * 0xc948 + DAT_005912a0), cVar7 == '\0' &&
        (*(short *)(DAT_005912a0 + 0xc8c8 + *(short *)(param_1 + 0x9a) * 0xc948) == 4)))) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
      *(undefined2 *)(param_1 + 0xc8ca) = 0;
      *(undefined2 *)(param_1 + 0x70) = 0xffff;
      *(undefined2 *)(param_1 + 0x6c) = 0xffff;
      *(undefined4 *)(param_1 + 0x50) = 0xbf800000;
    }
    if (((0 < *(short *)(param_1 + 0xc8fc)) && (*(short *)(param_1 + 0xc8fa) == 0)) &&
       ((uVar3 = *(ushort *)(DAT_005912a4 + 0xa24 + *(short *)(param_1 + 0x76) * 0xabc),
        (uVar3 & 2) != 0 && ((uVar3 & 0x80) == 0)))) {
      *(undefined2 *)(param_1 + 0xc8fa) = 0xffff;
    }
  }
  else {
    if (*(short *)(param_1 + 0xc8c8) == 8) {
      *(undefined2 *)(param_1 + 0xc8c8) = 0;
    }
    if ((*(char *)(param_1 + 0xc0) != '\0') &&
       (uVar9 = (int)DAT_00597992 >> 0x1f & 7,
       ((int)DAT_00597992 + uVar9 & 7) - uVar9 == (int)*(short *)(param_1 + 0x86) >> 3)) {
      FUN_004152e0(param_1);
    }
    if ((((((param_2 == '\0') && (sVar8 = *(short *)(param_1 + 0xc8ca), sVar8 != 0xf)) &&
          (sVar8 != 0x11)) &&
         (((sVar2 = *(short *)(param_1 + 0xc8c8), sVar2 != 8 && (sVar2 != 9)) &&
          ((sVar2 != 0xf && ((sVar2 != 0 && (sVar8 != 0)))))))) && (sVar8 != 0x14)) &&
       (((sVar2 != 0x12 && (DAT_00591184 != 0)) &&
        ((int)DAT_00597992 % (int)DAT_00591184 !=
         (int)*(short *)(param_1 + 0x86) % (int)DAT_00591184)))) {
      bVar5 = true;
    }
    if (*(short *)(param_1 + 0xc8c8) == 0x13) {
      if (_DAT_00735448 <= _DAT_00575008) {
        sVar8 = FUN_004683b0(100);
        if (sVar8 == 0) {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
        }
        else {
          bVar5 = true;
        }
      }
      else {
        fVar11 = (float10)_DAT_00575010 / (float10)_DAT_00735448;
        fVar1 = (float)(fVar11 - (float10)(int)ROUND(fVar11));
        if ((int)(float)fVar11 < 0) {
          uVar3 = (ushort)(0 < (int)fVar1);
        }
        else {
          uVar3 = -(ushort)(0x80000000 < (uint)fVar1);
        }
        sVar8 = FUN_004683b0((int)(short)((short)(int)ROUND(fVar11) + uVar3));
        if (sVar8 == 0) {
          *(undefined2 *)(param_1 + 0xc8c8) = 0;
        }
        else {
          bVar5 = true;
        }
      }
    }
    if (!bVar5) {
      cVar7 = FUN_004687b0(param_1);
      if (cVar7 == '\0') {
        cVar7 = FUN_004159c0(param_1);
        if (cVar7 == '\0') {
          cVar7 = FUN_00411b40(param_1);
          if (cVar7 == '\0') {
            FUN_00411c20(param_1);
          }
          if (bVar6) {
            FUN_004053c0(param_1);
          }
          else if (*(short *)(param_1 + 0x8c) == -1) {
            if (((*(ushort *)(DAT_005912a4 + 0x9ec + *(short *)(param_1 + 0x76) * 0xabc) & 3) == 0)
               || (*(short *)(param_1 + 0x9a) != -1)) {
              sVar8 = *(short *)(param_1 + 0x88);
              if (sVar8 == 1) {
                FUN_00402860(param_1);
              }
              else if (sVar8 == 2) {
                FUN_00402bd0(param_1);
              }
              else if (sVar8 == 3) {
                if (*(short *)(param_1 + 0x98) == -1) {
                  FUN_00402e50(param_1);
                }
                else if ((*(ushort *)(DAT_005912d0 + 0x20 + *(short *)(param_1 + 0x98) * 0x88) &
                         0x1000) == 0) {
                  FUN_00402e50(param_1);
                }
                else {
                  FUN_004038b0(param_1);
                }
              }
              else if (sVar8 == 4) {
                FUN_00403de0(param_1);
              }
              else if (4 < sVar8) {
                FUN_004048a0(param_1);
              }
            }
            else {
              FUN_00402980(param_1);
            }
          }
          else {
            FUN_00405120(param_1);
          }
        }
      }
      else {
        *(undefined2 *)(param_1 + 0x9a) = 0xffff;
        *(undefined2 *)(param_1 + 0x70) = 0xffff;
        *(undefined2 *)(param_1 + 0x6c) = 0xffff;
        *(undefined2 *)(param_1 + 0x96) = 0;
        *(undefined2 *)(param_1 + 0x8c) = 0xffff;
        *(undefined2 *)(param_1 + 0xc8c8) = 0;
        *(undefined2 *)(param_1 + 0xc8ca) = 0;
      }
    }
    if (((*(ushort *)(DAT_005912a4 + 0x9ec + *(short *)(param_1 + 0x76) * 0xabc) & 3) != 0) &&
       (*(short *)(param_1 + 0x9a) == -1)) {
      DAT_0073548a = 1;
    }
    if ((((*(float *)(param_1 + 0x4c) <= _DAT_00575000) && (*(short *)(param_1 + 0xc8c8) != 1)) &&
        (*(short *)(param_1 + 0xc8fa) == 0)) &&
       ((iVar10 = *(short *)(param_1 + 0x76) * 0xabc,
        (int)*(short *)(param_1 + 0xc8fc) < *(short *)(iVar10 + 0xa00 + DAT_005912a4) + -1 &&
        (uVar3 = *(ushort *)(iVar10 + 0xa24 + DAT_005912a4), (uVar3 & 2) != 0)))) {
      if ((uVar3 & 0x80) == 0) {
        *(undefined2 *)(param_1 + 0xc8fa) = 1;
      }
      else {
        uVar9 = FUN_004d5e10();
        if (*(int *)(param_1 + 0xa8) + 0x2dU <= uVar9) {
          *(undefined2 *)(param_1 + 0xc8fa) = 1;
        }
      }
    }
  }
  if (!bVar5) {
    FUN_00405590(param_1);
  }
  FUN_00408150(param_1);
  return;
}

