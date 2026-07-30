/* beam/direct hit resolver auto-export 0042f270 */
/* DO NOT paste into novengine */

/* WARNING: Removing unreachable block (ram,0x004311d7) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0042f270(char param_1)

{
  short *psVar1;
  float fVar2;
  float fVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  bool bVar9;
  bool bVar10;
  char cVar11;
  short sVar12;
  short sVar13;
  undefined4 uVar14;
  uint uVar15;
  int iVar16;
  uint uVar17;
  int iVar18;
  undefined2 *puVar19;
  int iVar20;
  int iVar21;
  float10 fVar22;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  int local_48;
  char local_42;
  uint local_40;
  uint local_3c;
  int local_38;
  float local_34;
  int local_30;
  int local_2c;
  float local_28;
  float local_24;
  int local_1c;
  double local_18;
  
  local_1c = 0;
  iVar18 = 0;
  do {
    uVar4 = *(ushort *)(DAT_005912c4 + 0x10 + iVar18);
    if ((uVar4 < 0x8000) && (*(short *)(DAT_005912c4 + 0x16 + iVar18) != -1)) {
      bVar9 = false;
      if (((uVar4 == 0) &&
          (0 < *(short *)(DAT_005912b4 + 0x1a + *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200))) &&
         (psVar1 = (short *)(DAT_005912c4 + 0x12 + iVar18), *psVar1 = *psVar1 + 1,
         (short)(*(short *)(DAT_005912c4 + 0x12 + iVar18) +
                *(short *)(DAT_005912b4 + 0x74 + *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200)) <
         0x10)) {
        bVar9 = true;
      }
      if (((!bVar9) && (DAT_00596d3b == '\0')) &&
         ((0 < *(short *)(DAT_005912c4 + 0x10 + iVar18) || (param_1 != '\0')))) {
        psVar1 = (short *)(DAT_005912c4 + 0x10 + iVar18);
        *psVar1 = *psVar1 + -1;
      }
      if (DAT_00596d29 != '\0') {
        *(undefined2 *)(DAT_005912c4 + 0x10 + iVar18) = 0xffff;
      }
      if (param_1 != '\0') {
        puVar19 = (undefined2 *)(DAT_005912c4 + iVar18);
        puVar19[4] = *puVar19;
        puVar19[5] = puVar19[1];
        iVar16 = DAT_005912c4 + iVar18;
        *(undefined2 *)(iVar16 + 0xc) = *(undefined2 *)(iVar16 + 4);
        *(undefined2 *)(iVar16 + 0xe) = *(undefined2 *)(iVar16 + 6);
        iVar16 = *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948;
        sVar12 = *(short *)(DAT_005912a4 + 0xa06 + *(short *)(DAT_005912a0 + 0x76 + iVar16) * 0xabc)
        ;
        local_30._0_2_ = (short)(*(int *)(*(int *)(DAT_005912a0 + iVar16) + 0x68) % (int)sVar12);
        local_28 = (float)(int)(short)local_30 * ((float)_DAT_00575300 / (float)(int)sVar12);
        local_18._0_4_ = (int)ROUND(local_28);
        local_24 = local_28 - (float)local_18._0_4_;
        if ((int)local_28 < 0) {
          uVar15 = (uint)(0 < (int)local_24);
        }
        else {
          uVar15 = -(uint)(0x80000000 < (uint)local_24);
        }
        local_30 = local_18._0_4_ + uVar15;
        sVar12 = (short)local_30;
        if ((*(short *)(DAT_005912c4 + 0x18 + iVar18) != -1) &&
           (*(short *)(DAT_005912b4 + 6 + *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200) != 0)) {
          local_54 = 0.0;
          local_58 = 0.0;
          sVar13 = *(short *)(DAT_005912c4 + 0x16 + iVar18);
          if ((sVar13 != -1) &&
             ((((sVar5 = *(short *)(DAT_005912c4 + 0x1a + iVar18), -1 < sVar5 && (sVar5 < 4)) &&
               (sVar6 = *(short *)(DAT_005912c4 + 0x1c + iVar18), -1 < sVar6)) && (sVar6 < 4)))) {
            iVar16 = *(short *)(DAT_005912a0 + 0x76 + sVar13 * 0xc948) * 0xabc;
            local_18._0_4_ =
                 (int)*(short *)(DAT_005912a4 + iVar16 + 0xa44 + (sVar6 * 4 + (int)sVar5) * 4);
            FUN_0043b4a0((int)(short)local_30,(float)local_18._0_4_,&local_58);
            local_18._0_4_ =
                 (int)*(short *)(DAT_005912a4 + iVar16 + 0xa42 +
                                (*(short *)(DAT_005912c4 + 0x1c + iVar18) * 4 +
                                (int)*(short *)(DAT_005912c4 + 0x1a + iVar18)) * 4);
            iVar20 = (short)local_30 + 0x5a;
            FUN_0043b4a0((int)(short)((short)iVar20 +
                                     ((short)((ulonglong)((longlong)iVar20 * 0xb60b60b7) >> 0x28) -
                                     (short)(iVar20 >> 0x1f)) * -0x168),(float)local_18._0_4_,
                         &local_58);
            if ((byte)(local_54 < (float)_DAT_005753b0 |
                      (byte)((ushort)((ushort)(NAN(local_54) || NAN((float)_DAT_005753b0)) << 10) >>
                            8)) == 1) {
              fVar2 = *(float *)(DAT_005912a4 + 0xaa4 + iVar16);
              fVar3 = *(float *)(DAT_005912a4 + 0xaa8 + iVar16);
            }
            else {
              fVar2 = *(float *)(DAT_005912a4 + 0xaac + iVar16);
              fVar3 = *(float *)(DAT_005912a4 + 0xab0 + iVar16);
            }
            local_58 = local_58 * fVar2;
            local_18._0_4_ =
                 (int)*(short *)(DAT_005912a4 + iVar16 + 0xa82 +
                                (*(short *)(DAT_005912c4 + 0x1c + iVar18) * 4 +
                                (int)*(short *)(DAT_005912c4 + 0x1a + iVar18)) * 2);
            local_54 = local_54 * fVar3 - (float)local_18._0_4_;
          }
          local_58 = local_58 +
                     *(float *)(DAT_005912a0 + 0x18 +
                               *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948);
          local_54 = local_54 +
                     *(float *)(DAT_005912a0 + 0x1c +
                               *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948);
          if ((*(short *)(DAT_005912b4 + 6 + *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200) == 10)
             && (*(short *)(DAT_005912c4 + 0x1e + iVar18) == 1)) {
            iVar16 = *(short *)(DAT_005912c4 + 0x18 + iVar18) * 0x48;
            if (_DAT_00575310 <= *(float *)(DAT_005914b0 + 0x14 + iVar16)) {
              iVar16 = DAT_005914b0 + iVar16 + 4;
LAB_0042f7b4:
              local_30 = FUN_0043b670(&local_58,iVar16);
            }
            else {
              *(undefined2 *)(DAT_005912c4 + 0x10 + iVar18) = 0xffff;
              *(undefined2 *)(DAT_005912c4 + 0x18 + iVar18) = 0xffff;
            }
          }
          else {
            iVar16 = *(short *)(DAT_005912c4 + 0x18 + iVar18) * 0xc948;
            if (*(char *)(DAT_005912a0 + 0xb8 + iVar16) != '\0') {
              iVar16 = DAT_005912a0 + iVar16 + 0x18;
              goto LAB_0042f7b4;
            }
            *(undefined2 *)(DAT_005912c4 + 0x10 + iVar18) = 0xffff;
          }
        }
        iVar16 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
        sVar13 = *(short *)(DAT_005912b4 + 0xc + iVar16);
        if ((0 < sVar13) && (*(short *)(DAT_005912b4 + 6 + iVar16) != 10)) {
          uVar14 = FUN_004683b0((int)(short)(sVar13 * 2));
          local_30 = local_30 +
                     CONCAT22((short)((uint)uVar14 >> 0x10),
                              (short)uVar14 -
                              *(short *)(DAT_005912b4 + 0xc +
                                        *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200));
        }
        local_60 = *(float *)(DAT_005912a0 + 0x18 +
                             *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948);
        local_5c = *(float *)(DAT_005912a0 + 0x1c +
                             *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948);
        if ((((*(short *)(DAT_005912c4 + 0x16 + iVar18) != -1) &&
             (sVar13 = *(short *)(DAT_005912c4 + 0x1a + iVar18), -1 < sVar13)) && (sVar13 < 4)) &&
           ((sVar13 = *(short *)(DAT_005912c4 + 0x1c + iVar18), -1 < sVar13 && (sVar13 < 4)))) {
          local_54 = 0.0;
          local_58 = 0.0;
          iVar16 = *(short *)(DAT_005912a0 + 0x76 +
                             *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948) * 0xabc;
          local_18._0_4_ =
               (int)*(short *)(DAT_005912a4 + iVar16 + 0xa44 +
                              (*(short *)(DAT_005912c4 + 0x1c + iVar18) * 4 +
                              (int)*(short *)(DAT_005912c4 + 0x1a + iVar18)) * 4);
          FUN_0043b4a0((int)sVar12,(float)local_18._0_4_,&local_58);
          local_18._0_4_ =
               (int)*(short *)(DAT_005912a4 + iVar16 + 0xa42 +
                              (*(short *)(DAT_005912c4 + 0x1c + iVar18) * 4 +
                              (int)*(short *)(DAT_005912c4 + 0x1a + iVar18)) * 4);
          iVar20 = sVar12 + 0x5a;
          FUN_0043b4a0((int)(short)((short)iVar20 +
                                   ((short)((ulonglong)((longlong)iVar20 * 0xb60b60b7) >> 0x28) -
                                   (short)(iVar20 >> 0x1f)) * -0x168),(float)local_18._0_4_,
                       &local_58);
          if ((byte)(local_54 < (float)_DAT_005753b0 |
                    (byte)((ushort)((ushort)(NAN(local_54) || NAN((float)_DAT_005753b0)) << 10) >> 8
                          )) == 1) {
            fVar2 = *(float *)(DAT_005912a4 + 0xaa4 + iVar16);
            fVar3 = *(float *)(DAT_005912a4 + 0xaa8 + iVar16);
          }
          else {
            fVar2 = *(float *)(DAT_005912a4 + 0xaac + iVar16);
            fVar3 = *(float *)(DAT_005912a4 + 0xab0 + iVar16);
          }
          local_58 = local_58 * fVar2;
          local_54 = local_54 * fVar3 -
                     (float)(int)*(short *)(DAT_005912a4 + iVar16 + 0xa82 +
                                           (*(short *)(DAT_005912c4 + 0x1c + iVar18) * 4 +
                                           (int)*(short *)(DAT_005912c4 + 0x1a + iVar18)) * 2);
          local_60 = local_60 + local_58;
          local_5c = local_5c + local_54;
        }
        local_50 = (float)(int)DAT_005997b8 + (local_60 - *(float *)(DAT_005912a0 + 0x18));
        local_4c = (float)(int)DAT_005997ba + (local_5c - *(float *)(DAT_005912a0 + 0x1c));
        fVar3 = local_50 - (float)(int)ROUND(local_50);
        if ((int)local_50 < 0) {
          uVar4 = (ushort)(0 < (int)fVar3);
        }
        else {
          uVar4 = -(ushort)(0x80000000 < (uint)fVar3);
        }
        *(ushort *)(DAT_005912c4 + iVar18) = (short)(int)ROUND(local_50) + uVar4;
        iVar16 = (int)ROUND(local_4c);
        local_18 = (double)CONCAT44(local_18._4_4_,iVar16);
        local_24 = local_4c - (float)iVar16;
        if ((int)local_4c < 0) {
          uVar4 = (ushort)(0 < (int)local_24);
        }
        else {
          uVar4 = -(ushort)(0x80000000 < (uint)local_24);
        }
        *(ushort *)(DAT_005912c4 + 2 + iVar18) = (short)iVar16 + uVar4;
        if (-1 < *(short *)(DAT_005912c4 + 0x10 + iVar18)) {
          iVar16 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
          if ((*(short *)(DAT_005912b4 + 6 + iVar16) == 10) &&
             (*(short *)(DAT_005912c4 + 0x1e + iVar18) == 1)) {
            sVar12 = *(short *)(DAT_005912c4 + 0x18 + iVar18);
            if (sVar12 != -1) {
              fVar3 = (float)(int)DAT_005997b8 +
                      (*(float *)(DAT_005914b0 + 4 + sVar12 * 0x48) -
                      *(float *)(DAT_005912a0 + 0x18));
              fVar2 = fVar3 - (float)(int)ROUND(fVar3);
              if ((int)fVar3 < 0) {
                uVar4 = (ushort)(0 < (int)fVar2);
              }
              else {
                uVar4 = -(ushort)(0x80000000 < (uint)fVar2);
              }
              *(ushort *)(DAT_005912c4 + 4 + iVar18) = (short)(int)ROUND(fVar3) + uVar4;
              local_28 = (float)(int)DAT_005997ba +
                         (*(float *)(DAT_005914b0 + 8 +
                                    *(short *)(DAT_005912c4 + 0x18 + iVar18) * 0x48) -
                         *(float *)(DAT_005912a0 + 0x1c));
              iVar16 = (int)ROUND(local_28);
              local_18 = (double)CONCAT44(local_18._4_4_,iVar16);
              local_24 = local_28 - (float)iVar16;
              if ((int)local_28 < 0) {
                uVar4 = (ushort)(0 < (int)local_24);
              }
              else {
                uVar4 = -(ushort)(0x80000000 < (uint)local_24);
              }
              *(ushort *)(DAT_005912c4 + 6 + iVar18) = (short)iVar16 + uVar4;
              iVar16 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
              uVar15 = (uint)*(short *)(DAT_005912b4 + 4 + iVar16);
              sVar13 = (short)((int)((uVar15 + 1) - (uint)(uVar15 < 0x80000000)) >> 1);
              sVar12 = *(short *)(DAT_005912b4 + 2 + iVar16);
              if (DAT_00596d34 != '\0') {
                sVar12 = sVar12 * 2;
                sVar13 = sVar13 * 2;
              }
              iVar16 = *(short *)(DAT_005912c4 + 0x18 + iVar18) * 0x48;
              if (*(short *)(DAT_005914b0 + 0x40 + iVar16) < 1) {
                *(undefined4 *)(DAT_005914b0 + 0x14 + iVar16) = 0;
                FUN_00475b80(*(undefined4 *)
                              (DAT_005914b0 + *(short *)(DAT_005912c4 + 0x18 + iVar18) * 0x48),0);
                iVar16 = (int)*(short *)(DAT_005912c4 + 0x18 + iVar18);
                FUN_00421500(*(undefined4 *)(DAT_005914b0 + 4 + iVar16 * 0x48),
                             *(undefined4 *)(DAT_005914b0 + 8 + iVar16 * 0x48),
                             (int)*(short *)(DAT_005912c4 + 0x16 + iVar18),0,0);
              }
              else {
                psVar1 = (short *)(DAT_005914b0 + 0x40 + iVar16);
                *psVar1 = *psVar1 - (sVar13 + sVar12);
              }
            }
          }
          else {
            if ((*(ushort *)(DAT_005912b4 + 0x22 + iVar16) & 0x200) != 0) {
              *(undefined4 *)
               (DAT_005912a0 + 0xc8e8 + *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948) =
                   0x42000000;
            }
            local_28 = local_4c;
            uVar14 = FUN_004d5e10();
            iVar16 = 0;
            *(undefined4 *)(DAT_005912a0 + 0xa8 + *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948)
                 = uVar14;
            local_38 = -1;
            local_2c = 0;
            local_34 = (float)(int)(short)local_30;
            do {
              local_42 = '\x01';
              sVar12 = *(short *)(DAT_005912a0 + 0x9a + iVar16);
              bVar9 = true;
              if (sVar12 != -1) {
                local_42 = sVar12 != *(short *)(iVar18 + 0x16 + DAT_005912c4);
                cVar11 = FUN_0046b8d0(DAT_005912a0 + iVar16);
                if ((cVar11 != '\0') &&
                   (cVar11 = FUN_0046b8d0(*(short *)(iVar18 + 0x16 + DAT_005912c4) * 0xc948 +
                                          DAT_005912a0), cVar11 != '\0')) {
                  local_42 = '\0';
                }
              }
              if ((ushort)local_2c == 0) {
                cVar11 = '\x01';
              }
              else {
                cVar11 = FUN_0046b8d0(DAT_005912a0 + iVar16);
              }
              bVar10 = false;
              uVar4 = *(ushort *)(iVar18 + 0x16 + DAT_005912c4);
              uVar15 = (uint)uVar4;
              local_18 = (double)CONCAT44(local_18._4_4_,uVar15);
              while (sVar12 = (short)uVar15, sVar12 != 0) {
                if ((sVar12 == -1) ||
                   (uVar7 = *(ushort *)(DAT_005912a0 + 0x9a + sVar12 * 0xc948), uVar15 = (uint)uVar7
                   , uVar7 == 0xffff)) goto LAB_0042fc54;
              }
              bVar10 = true;
LAB_0042fc54:
              if (((bVar10) && (sVar12 = *(short *)(DAT_005912a0 + 0x78 + iVar16), sVar12 != -1)) &&
                 ((*(ushort *)(DAT_005912cc + 0x44 + sVar12 * 0x4a) & 0x100) != 0)) {
                bVar9 = false;
              }
              if ((bVar9) && (cVar11 != '\0')) {
                sVar12 = *(short *)(DAT_005912a0 + 0x78 + (short)uVar4 * 0xc948);
                if (sVar12 == -1) {
                  sVar12 = *(short *)(DAT_005912a0 + 0x9a + (short)uVar4 * 0xc948);
                  if (((sVar12 != -1) &&
                      (sVar12 = *(short *)(DAT_005912a0 + 0x78 + sVar12 * 0xc948), sVar12 != -1)) &&
                     ((*(ushort *)(DAT_005912cc + 0x44 + sVar12 * 0x4a) & 0x100) != 0)) {
                    bVar9 = false;
                  }
                }
                else if ((*(ushort *)(DAT_005912cc + 0x44 + sVar12 * 0x4a) & 0x100) != 0) {
                  bVar9 = false;
                }
              }
              if ((ushort)local_2c == *(ushort *)(DAT_005912a0 + 0x9a + (short)uVar4 * 0xc948)) {
                local_42 = '\0';
              }
              uVar7 = *(ushort *)(DAT_005912a0 + 0x76 + iVar16);
              local_40 = (uint)uVar7;
              if ((*(ushort *)(DAT_005912b4 + 0x20 + *(short *)(iVar18 + 0x14 + DAT_005912c4) * 200)
                  & 0x400) != (*(ushort *)(DAT_005912a4 + 0x9e8 + (short)uVar7 * 0xabc) & 0x400)) {
                bVar9 = false;
              }
              if ((((((ushort)local_2c != uVar4) && (local_42 != '\0')) && (bVar9)) &&
                  ((*(char *)(DAT_005912a0 + 0xb8 + iVar16) != '\0' &&
                   (*(short *)(DAT_005912a0 + 0x74 + iVar16) ==
                    *(short *)(DAT_005912a0 + 0x74 + (short)uVar4 * 0xc948))))) && (uVar7 != 0x2ff))
              {
                sVar12 = FUN_004624c0((int)(short)uVar7);
                local_28 = (float)(int)sVar12 * (float)_DAT_005753d0;
                local_18._0_4_ = (int)ROUND(local_28);
                local_24 = local_28 - (float)local_18._0_4_;
                if ((int)local_28 < 0) {
                  uVar4 = (ushort)(0 < (int)local_24);
                }
                else {
                  uVar4 = -(ushort)(0x80000000 < (uint)local_24);
                }
                uVar15 = (uint)(short)((short)local_18._0_4_ + uVar4);
                iVar20 = ((int)((uVar15 + 1) - (uint)(uVar15 < 0x80000000)) >> 1) +
                         (int)*(short *)(DAT_005912b4 + 0x70 +
                                        *(short *)(iVar18 + 0x14 + DAT_005912c4) * 200);
                fVar22 = (float10)FUN_0043b710(DAT_005912a0 + iVar16 + 0x18,&local_60);
                iVar20 = iVar20 * iVar20;
                local_18 = (double)CONCAT44(local_18._4_4_,iVar20);
                if (fVar22 <= (float10)iVar20) {
                  local_58 = *(float *)(DAT_005912a0 + 0x18 +
                                       *(short *)(iVar18 + 0x16 + DAT_005912c4) * 0xc948);
                  local_54 = *(float *)(DAT_005912a0 + 0x1c +
                                       *(short *)(iVar18 + 0x16 + DAT_005912c4) * 0xc948);
                  sVar12 = FUN_0043b670(&local_60,iVar16 + 0x18 + DAT_005912a0);
                  uVar17 = (int)sVar12 - (int)local_34 >> 0x1f;
                  if ((int)(((int)sVar12 - (int)local_34 ^ uVar17) - uVar17) <=
                      (int)(short)((int)(uVar15 * 10 + ((int)(uVar15 * 10) >> 0x1f & 0x1fU)) >> 5))
                  {
                    fVar22 = (float10)FUN_0043b710(DAT_005912a0 + iVar16 + 0x18,&local_60);
                    iVar20 = (int)ROUND(fVar22);
                    local_18 = (double)CONCAT44(local_18._4_4_,iVar20);
                    local_28 = (float)fVar22;
                    local_24 = (float)(fVar22 - (float10)iVar20);
                    if ((int)local_28 < 0) {
                      uVar15 = (uint)(0 < (int)local_24);
                    }
                    else {
                      uVar15 = -(uint)(0x80000000 < (uint)local_24);
                    }
                    if (((int)(iVar20 + uVar15) < local_48) || ((short)local_38 == -1)) {
                      local_38 = local_2c;
                      local_48 = iVar20 + uVar15;
                    }
                  }
                }
              }
              iVar16 = iVar16 + 0xc948;
              local_2c = local_2c + 1;
            } while ((short)(ushort)local_2c < 0x40);
            sVar12 = *(short *)(DAT_005912c4 + 0x16 + iVar18);
            if (((0 < sVar12) && ((short)local_38 != -1)) &&
               (cVar11 = FUN_00415e60(sVar12 * 0xc948 + DAT_005912a0), cVar11 != '\0')) {
              local_38 = -1;
            }
            if ((short)local_38 == -1) {
              local_38 = -1;
              if ((*(ushort *)(DAT_005912b4 + 0x26 + *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200)
                  & 1) == 0) {
                iVar16 = 0;
                local_2c = 0;
                local_3c = 0;
                do {
                  if (*(char *)(DAT_005912d8 + 0x20 + iVar16) != '\0') {
                    sVar12 = FUN_004623d0((&DAT_00596c00)[*(short *)(DAT_005912d8 + 0x1e + iVar16)])
                    ;
                    uVar15 = (uint)sVar12;
                    iVar20 = ((int)((uVar15 + 1) - (uint)(uVar15 < 0x80000000)) >> 1) +
                             (int)*(short *)(DAT_005912b4 + 0x70 +
                                            *(short *)(iVar18 + 0x14 + DAT_005912c4) * 200);
                    fVar22 = (float10)FUN_0043b710(DAT_005912d8 + iVar16 + 4,&local_60);
                    iVar20 = iVar20 * iVar20;
                    local_18 = (double)CONCAT44(local_18._4_4_,iVar20);
                    if (fVar22 <= (float10)iVar20) {
                      local_58 = local_60;
                      local_54 = local_5c;
                      sVar12 = FUN_0043b670(&local_60,DAT_005912d8 + iVar16 + 4);
                      uVar17 = (int)sVar12 - (int)local_34 >> 0x1f;
                      if ((int)(((int)sVar12 - (int)local_34 ^ uVar17) - uVar17) <=
                          (int)(short)((int)(uVar15 * 10 + ((int)(uVar15 * 10) >> 0x1f & 0x1fU)) >>
                                      5)) {
                        fVar22 = (float10)FUN_0043b710(DAT_005912a0 + local_3c + 0x18,&local_60);
                        iVar20 = (int)ROUND(fVar22);
                        local_18 = (double)CONCAT44(local_18._4_4_,iVar20);
                        local_28 = (float)fVar22;
                        local_24 = (float)(fVar22 - (float10)iVar20);
                        if ((int)local_28 < 0) {
                          uVar15 = (uint)(0 < (int)local_24);
                        }
                        else {
                          uVar15 = -(uint)(0x80000000 < (uint)local_24);
                        }
                        if (((int)(iVar20 + uVar15) < local_48) || ((short)local_38 == -1)) {
                          local_38 = local_2c;
                          local_48 = iVar20 + uVar15;
                        }
                      }
                    }
                  }
                  iVar16 = iVar16 + 0x24;
                  local_3c = local_3c + 0xc948;
                  local_2c = local_2c + 1;
                } while ((short)(ushort)local_2c < 0x10);
              }
              if ((short)local_38 == -1) {
                local_2c = (int)*(short *)(DAT_005912b4 + 0x70 +
                                          *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200);
              }
              else {
                local_58 = local_60;
                local_54 = local_5c;
                iVar16 = (short)local_38 * 0x24;
                sVar12 = FUN_004623d0((&DAT_00596c00)[*(short *)(DAT_005912d8 + 0x1e + iVar16)]);
                local_18 = (double)(int)sVar12 * _DAT_005753d8;
                fVar22 = (float10)FUN_0043b710(&local_60,DAT_005912d8 + iVar16 + 4);
                local_34 = (float)fVar22;
                fVar22 = (float10)FUN_004eed20(local_34);
                fVar22 = fVar22 - (float10)local_18;
                local_28 = (float)fVar22;
                local_24 = (float)(fVar22 - (float10)(int)ROUND(fVar22));
                if ((int)local_28 < 0) {
                  uVar15 = (uint)(0 < (int)local_24);
                }
                else {
                  uVar15 = -(uint)(0x80000000 < (uint)local_24);
                }
                local_2c = (int)ROUND(fVar22) + uVar15;
                local_18 = (double)CONCAT44(local_18._4_4_,local_2c);
                FUN_0043b4a0((int)(short)local_30,(float)local_2c,&local_58);
                iVar20 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
                FUN_004211d0(local_58,local_54,(int)*(short *)(DAT_005912b4 + 0x14 + iVar20),
                             (int)*(short *)(DAT_005912b4 + 0x18 + iVar20),1);
                iVar20 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
                sVar12 = *(short *)(DAT_005912b4 + 0x66 + iVar20);
                if (0 < sVar12) {
                  sVar13 = *(short *)(DAT_005912b4 + 0x68 + iVar20);
                  fVar3 = (float)(int)sVar13 * (float)_DAT_005753e0;
                  fVar2 = fVar3 - (float)(int)ROUND(fVar3);
                  if ((int)fVar3 < 0) {
                    uVar4 = (ushort)(0 < (int)fVar2);
                  }
                  else {
                    uVar4 = -(ushort)(0x80000000 < (uint)fVar2);
                  }
                  fVar2 = local_54 - (float)(int)ROUND(local_54);
                  if ((int)local_54 < 0) {
                    uVar7 = (ushort)(0 < (int)fVar2);
                  }
                  else {
                    uVar7 = -(ushort)(0x80000000 < (uint)fVar2);
                  }
                  iVar21 = (int)ROUND(local_58);
                  local_18 = (double)CONCAT44(local_18._4_4_,iVar21);
                  local_28 = local_58;
                  local_24 = local_58 - (float)iVar21;
                  if ((int)local_58 < 0) {
                    uVar8 = (ushort)(0 < (int)local_24);
                  }
                  else {
                    uVar8 = -(ushort)(0x80000000 < (uint)local_24);
                  }
                  FUN_004274d0((int)(short)((short)iVar21 + uVar8),
                               (int)(short)((short)(int)ROUND(local_54) + uVar7),
                               *(undefined4 *)(DAT_005912b4 + 0x54 + iVar20),0x19,(int)sVar13,
                               (int)(short)((short)(int)ROUND(fVar3) + uVar4),
                               *(undefined4 *)(DAT_005912b4 + 0xac + iVar20),0x20,(int)sVar12,0);
                }
                iVar20 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
                sVar12 = *(short *)(DAT_005912b4 + 2 + iVar20);
                sVar13 = *(short *)(DAT_005912b4 + 0x10 + iVar20);
                if (DAT_00596d34 != '\0') {
                  sVar12 = sVar12 * 2;
                }
                if ((*(ushort *)(DAT_005912b4 + 0x22 + iVar20) & 0x8000) != 0) {
                  sVar12 = sVar12 * 10;
                }
                psVar1 = (short *)(DAT_005912d8 + 0x1c + iVar16);
                *psVar1 = *psVar1 - sVar12;
                if (*(short *)(DAT_005912d8 + 0x1c + iVar16) < 0) {
                  FUN_00462550(DAT_005912d8 + iVar16);
                }
                else if ((sVar13 != 0) &&
                        (sVar12 = (&DAT_005912ea)[*(short *)(DAT_005912d8 + 0x1e + iVar16) * 0xe],
                        0 < sVar12)) {
                  if ((sVar13 < 0) &&
                     (sVar5 = *(short *)(DAT_005912c4 + 0x16 + iVar18), sVar5 != -1)) {
                    iVar20 = *(short *)(DAT_005912a0 + 0x76 + sVar5 * 0xc948) * 0xabc;
                    sVar5 = *(short *)(DAT_005912a4 + 0x9ee + iVar20);
                    local_18 = (double)CONCAT44(local_18._4_4_,(int)sVar12);
                    if ((((double)(int)sVar5 < (double)(int)sVar12 * _DAT_005753f8) && (0 < sVar5))
                       && ((*(ushort *)(DAT_005912a4 + 0x9e8 + iVar20) & 0x400) == 0)) {
                      if (((_DAT_005753f0 <= ABS(local_60 - *(float *)(DAT_005912d8 + 4 + iVar16)))
                          || (_DAT_005753f0 <= ABS(local_5c - *(float *)(DAT_005912d8 + 8 + iVar16))
                             )) && (0 < sVar5)) {
                        sVar12 = FUN_0043b670(DAT_005912d8 + iVar16 + 4,&local_60);
                        iVar20 = *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948;
                        iVar16 = *(short *)(DAT_005912a0 + 0x76 + iVar20) * 0xabc;
                        local_18 = (double)CONCAT44(local_18._4_4_,(int)sVar13);
                        FUN_0043b4e0((int)sVar12,
                                     (float)(int)sVar13 /
                                     (float)(int)*(short *)(DAT_005912a4 + 0x9ee + iVar16),
                                     DAT_005912a0 + iVar20 + 0x20,
                                     *(undefined4 *)(DAT_005912a4 + 0x40 + iVar16));
                        fVar22 = (float10)GetMaxSpeed(*(short *)(DAT_005912c4 + 0x16 + iVar18) *
                                                      0xc948 + DAT_005912a0);
                        FUN_0043b6a0(*(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948 +
                                     DAT_005912a0 + 0x20,(float)fVar22);
                      }
                      sVar12 = *(short *)(DAT_005912c4 + 0x16 + iVar18);
                      iVar16 = sVar12 * 0xc948;
                      if (*(short *)(DAT_005912a0 + 0xc8dc + iVar16) == -1) {
                        *(short *)(DAT_005912a0 + 0xc8dc + iVar16) = sVar12;
                      }
                      uVar14 = FUN_004d5e10();
                      *(undefined4 *)
                       (DAT_005912a0 + 0xb4 + *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948) =
                           uVar14;
                      goto LAB_0043002f;
                    }
                  }
                  local_18 = (double)CONCAT44(local_18._4_4_,(int)sVar13);
                  FUN_0043b4e0((int)(short)local_30,(float)(int)sVar13 / (float)(int)sVar12,
                               DAT_005912d8 + iVar16 + 0xc,DAT_0057531c);
                  FUN_0043b6a0(DAT_005912d8 + iVar16 + 0xc,DAT_0057531c);
                }
              }
            }
            else {
              local_58 = local_60;
              iVar16 = (short)local_38 * 0xc948;
              local_54 = local_5c;
              sVar12 = FUN_004624c0((int)*(short *)(DAT_005912a0 + 0x76 + iVar16));
              local_18 = (double)(int)sVar12 * _DAT_005753d8;
              fVar22 = (float10)FUN_0043b710(&local_60,DAT_005912a0 + iVar16 + 0x18);
              local_34 = (float)fVar22;
              fVar22 = (float10)FUN_004eed20(local_34);
              fVar22 = fVar22 - (float10)local_18;
              local_28 = (float)fVar22;
              local_24 = (float)(fVar22 - (float10)(int)ROUND(fVar22));
              if ((int)local_28 < 0) {
                uVar15 = (uint)(0 < (int)local_24);
              }
              else {
                uVar15 = -(uint)(0x80000000 < (uint)local_24);
              }
              local_2c = (int)ROUND(fVar22) + uVar15;
              local_18 = (double)CONCAT44(local_18._4_4_,local_2c);
              FUN_0043b4a0((int)(short)local_30,(float)local_2c,&local_58);
              iVar20 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
              FUN_004211d0(local_58,local_54,(int)*(short *)(DAT_005912b4 + 0x14 + iVar20),
                           (int)*(short *)(DAT_005912b4 + 0x18 + iVar20),1);
              FUN_0046f3f0(DAT_005912a0 + iVar16,
                           *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200 + DAT_005912b4,0);
              iVar20 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
              sVar12 = *(short *)(DAT_005912b4 + 0x66 + iVar20);
              if (0 < sVar12) {
                sVar13 = *(short *)(DAT_005912b4 + 0x68 + iVar20);
                fVar3 = (float)(int)sVar13 * (float)_DAT_005753e0;
                fVar2 = fVar3 - (float)(int)ROUND(fVar3);
                if ((int)fVar3 < 0) {
                  uVar4 = (ushort)(0 < (int)fVar2);
                }
                else {
                  uVar4 = -(ushort)(0x80000000 < (uint)fVar2);
                }
                fVar2 = local_54 - (float)(int)ROUND(local_54);
                if ((int)local_54 < 0) {
                  uVar7 = (ushort)(0 < (int)fVar2);
                }
                else {
                  uVar7 = -(ushort)(0x80000000 < (uint)fVar2);
                }
                iVar21 = (int)ROUND(local_58);
                local_18 = (double)CONCAT44(local_18._4_4_,iVar21);
                local_28 = local_58;
                local_24 = local_58 - (float)iVar21;
                if ((int)local_58 < 0) {
                  uVar8 = (ushort)(0 < (int)local_24);
                }
                else {
                  uVar8 = -(ushort)(0x80000000 < (uint)local_24);
                }
                FUN_004274d0((int)(short)((short)iVar21 + uVar8),
                             (int)(short)((short)(int)ROUND(local_54) + uVar7),
                             *(undefined4 *)(DAT_005912b4 + 0x54 + iVar20),0x19,(int)sVar13,
                             (int)(short)((short)(int)ROUND(fVar3) + uVar4),
                             *(undefined4 *)(DAT_005912b4 + 0xac + iVar20),0x20,(int)sVar12,0);
              }
              iVar20 = *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200;
              local_34 = (float)(uint)*(ushort *)(DAT_005912b4 + 2 + iVar20);
              local_3c = (uint)*(ushort *)(DAT_005912b4 + 4 + iVar20);
              sVar12 = *(short *)(DAT_005912b4 + 0x10 + iVar20);
              if (DAT_00596d34 != '\0') {
                local_34 = (float)((int)local_34 << 1);
                local_3c = local_3c << 1;
              }
              if (*(short *)(DAT_005912a0 + 0xc8d0 + iVar16) != 0x3ff) {
                if ((sVar12 < 0) &&
                   (sVar13 = *(short *)(DAT_005912c4 + 0x16 + iVar18), sVar13 != -1)) {
                  iVar20 = *(short *)(DAT_005912a0 + 0x76 + iVar16) * 0xabc;
                  sVar5 = *(short *)(DAT_005912a4 + 0x9ee + iVar20);
                  if ((sVar5 < 1) || ((*(ushort *)(DAT_005912a4 + 0x9e8 + iVar20) & 0x400) != 0)) {
                    sVar12 = 0;
                  }
                  else {
                    iVar21 = sVar13 * 0xc948;
                    iVar20 = (int)*(short *)(DAT_005912a4 + 0x9ee +
                                            *(short *)(DAT_005912a0 + 0x76 + iVar21) * 0xabc);
                    local_18 = (double)CONCAT44(local_18._4_4_,iVar20);
                    if ((double)(int)sVar5 * _DAT_005753e8 <= (double)iVar20) {
                      *(short *)(DAT_005912a0 + 0xc8dc + iVar16) = sVar13;
                      uVar14 = FUN_004d5e10();
                      *(undefined4 *)(DAT_005912a0 + 0xb4 + iVar16) = uVar14;
                    }
                    else {
                      if (*(short *)(DAT_005912a0 + 0xc8dc + iVar21) == -1) {
                        *(short *)(DAT_005912a0 + 0xc8dc + iVar21) = sVar13;
                      }
                      uVar14 = FUN_004d5e10();
                      *(undefined4 *)
                       (DAT_005912a0 + 0xb4 + *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948) =
                           uVar14;
                      if (((_DAT_005753f0 <=
                            ABS(local_60 - *(float *)(DAT_005912a0 + 0x18 + iVar16))) ||
                          (_DAT_005753f0 <= ABS(local_5c - *(float *)(DAT_005912a0 + 0x1c + iVar16))
                          )) && ((iVar20 = *(short *)(DAT_005912a0 + 0x76 +
                                                     *(short *)(DAT_005912c4 + 0x16 + iVar18) *
                                                     0xc948) * 0xabc,
                                 0 < *(short *)(DAT_005912a4 + 0x9ee + iVar20) &&
                                 ((*(ushort *)(DAT_005912a4 + 0x9e8 + iVar20) & 0x400) == 0)))) {
                        sVar13 = FUN_0043b670(DAT_005912a0 + iVar16 + 0x18,&local_60);
                        iVar21 = *(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948;
                        iVar20 = *(short *)(DAT_005912a0 + 0x76 + iVar21) * 0xabc;
                        local_18 = (double)CONCAT44(local_18._4_4_,(int)sVar12);
                        FUN_0043b4e0((int)sVar13,
                                     (float)(int)sVar12 /
                                     (float)(int)*(short *)(DAT_005912a4 + 0x9ee + iVar20),
                                     DAT_005912a0 + iVar21 + 0x20,
                                     *(undefined4 *)(DAT_005912a4 + 0x40 + iVar20));
                        fVar22 = (float10)GetMaxSpeed(*(short *)(DAT_005912c4 + 0x16 + iVar18) *
                                                      0xc948 + DAT_005912a0);
                        FUN_0043b6a0(*(short *)(DAT_005912c4 + 0x16 + iVar18) * 0xc948 +
                                     DAT_005912a0 + 0x20,(float)fVar22);
                      }
                      sVar12 = 0;
                    }
                  }
                }
                sVar13 = *(short *)(DAT_005912c4 + 0x18 + iVar18);
                if (sVar13 == -1) {
                  uVar4 = *(ushort *)(DAT_005912c4 + 0x16 + iVar18);
                  local_40 = (uint)uVar4;
                  if ((short)local_38 == *(short *)(DAT_005912a0 + 0x70 + (short)uVar4 * 0xc948)) {
                    FUN_004192d0(DAT_005912a0 + iVar16,&local_60,(int)sVar12,(int)local_34._0_2_,
                                 (int)(short)local_3c,(int)(short)uVar4,1,1,
                                 *(undefined1 *)(DAT_005912c4 + 0x20 + iVar18),0,
                                 (byte)*(undefined2 *)
                                        (DAT_005912b4 + 0x20 +
                                        *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200) & 0x20,1);
                  }
                  else {
                    FUN_004192d0(DAT_005912a0 + iVar16,&local_60,(int)sVar12,(int)local_34._0_2_,
                                 (int)(short)local_3c,(int)(short)uVar4,1,0,
                                 *(undefined1 *)(DAT_005912c4 + 0x20 + iVar18),0,
                                 (byte)*(undefined2 *)
                                        (DAT_005912b4 + 0x20 +
                                        *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200) & 0x20,1);
                  }
                }
                else if ((short)local_38 == sVar13) {
                  FUN_004192d0(DAT_005912a0 + iVar16,&local_60,(int)sVar12,(int)local_34._0_2_,
                               (int)(short)local_3c,(int)*(short *)(DAT_005912c4 + 0x16 + iVar18),1,
                               1,*(undefined1 *)(DAT_005912c4 + 0x20 + iVar18),0,
                               (byte)*(undefined2 *)
                                      (DAT_005912b4 + 0x20 +
                                      *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200) & 0x20,1);
                }
                else {
                  FUN_004192d0(DAT_005912a0 + iVar16,&local_60,(int)sVar12,(int)local_34._0_2_,
                               (int)(short)local_3c,(int)*(short *)(DAT_005912c4 + 0x16 + iVar18),1,
                               0,*(undefined1 *)(DAT_005912c4 + 0x20 + iVar18),0,
                               (byte)*(undefined2 *)
                                      (DAT_005912b4 + 0x20 +
                                      *(short *)(DAT_005912c4 + 0x14 + iVar18) * 200) & 0x20,1);
                }
              }
              if ((short)local_38 == 0) {
                DAT_00596d21 = 1;
              }
            }
LAB_0043002f:
            local_58 = local_50;
            local_54 = local_4c;
            local_18._0_4_ = local_2c;
            FUN_0043b4a0((int)(short)local_30,(float)local_2c,&local_58);
            fVar3 = local_58 - (float)(int)ROUND(local_58);
            if ((int)local_58 < 0) {
              uVar4 = (ushort)(0 < (int)fVar3);
            }
            else {
              uVar4 = -(ushort)(0x80000000 < (uint)fVar3);
            }
            *(ushort *)(DAT_005912c4 + 4 + iVar18) = (short)(int)ROUND(local_58) + uVar4;
            iVar16 = (int)ROUND(local_54);
            local_18 = (double)CONCAT44(local_18._4_4_,iVar16);
            if ((int)local_54 < 0) {
              uVar4 = (ushort)(0 < (int)(local_54 - (float)iVar16));
            }
            else {
              uVar4 = -(ushort)(0x80000000 < (uint)(local_54 - (float)iVar16));
            }
            *(ushort *)(DAT_005912c4 + 6 + iVar18) = (short)iVar16 + uVar4;
          }
        }
      }
    }
    else if (uVar4 == 0xffff) {
      if (param_1 != '\0') {
        psVar1 = (short *)(DAT_005912c4 + 0x10 + iVar18);
        *psVar1 = *psVar1 + -1;
      }
    }
    else {
      *(undefined2 *)(DAT_005912c4 + 0x16 + iVar18) = 0xffff;
    }
    iVar18 = iVar18 + 0x22;
    local_1c = local_1c + 1;
    if (0x3f < (short)local_1c) {
      return;
    }
  } while( true );
}

