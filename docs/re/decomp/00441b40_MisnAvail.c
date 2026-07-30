/* pers mission availability auto-export 00441b40 */
/* DO NOT paste into novengine */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 FUN_00441b40(short param_1,char param_2)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  short sVar6;
  int iVar7;
  bool bVar8;
  char acStackY_8020 [32752];
  char local_20 [7];
  undefined1 local_19;
  undefined1 local_18;
  undefined1 local_17;
  int local_14;
  
  iVar5 = (int)param_1;
  sVar4 = (&DAT_0077f62c)[iVar5 * 0x96];
  if (sVar4 < -31999) {
    return 0;
  }
  if ((short)(&DAT_0077f634)[iVar5 * 0x96] < 1) {
    return 0;
  }
  sVar3 = (&DAT_0077f62e)[iVar5 * 0x96];
  if (sVar3 == -1) {
    return 0;
  }
  if (sVar3 == 2) {
    if (DAT_00773eea == '\0') {
      return 0;
    }
  }
  else {
    if (DAT_00773eea != '\0') {
      return 0;
    }
    if ((DAT_00774308 != 0) && (sVar3 == 0)) {
      return 0;
    }
    if ((DAT_00774308 == 0) && (sVar3 != 0)) {
      return 0;
    }
  }
  local_14 = iVar5;
  if ((sVar4 < 0x80) || (0x87f < sVar4)) {
    sVar4 = (&DAT_0077f63c)[iVar5 * 0x96];
    if ((0x7f < sVar4) && (sVar4 < 0x880)) {
      sVar3 = *(short *)(DAT_005912a8 + 0x14 + (sVar4 + -0x80) * 0x498);
      if ((sVar3 < 0) || (0x7ff < sVar3)) {
        sVar3 = FUN_0046e790((int)(short)(sVar4 + -0x80));
      }
      if ((-1 < sVar3) && (sVar3 < 0x800)) {
        sVar4 = FUN_0046b9b0((int)*(short *)(DAT_005912a0 + 0x74));
        sVar3 = FUN_0046b9b0((int)sVar3);
        if (sVar3 == sVar4) {
          return 0;
        }
      }
    }
    sVar4 = (&DAT_0077f63e)[iVar5 * 0x96];
    if ((0x7f < sVar4) && (sVar4 < 0x880)) {
      sVar3 = *(short *)(DAT_005912a8 + 0x14 + (sVar4 + -0x80) * 0x498);
      if ((sVar3 < 0) || (0x7ff < sVar3)) {
        sVar3 = FUN_0046e790((int)(short)(sVar4 + -0x80));
      }
      if ((-1 < sVar3) && (sVar3 < 0x800)) {
        sVar4 = FUN_0046b9b0((int)*(short *)(DAT_005912a0 + 0x74));
        sVar3 = FUN_0046b9b0((int)sVar3);
        if (sVar3 == sVar4) {
          return 0;
        }
      }
    }
  }
  if ((((&DAT_0077f644)[iVar5 * 0x96] & 8) != 0) &&
     ((byte)(*(float *)(DAT_005912a0 + 0x38) < _DAT_00575510 |
            (byte)((ushort)((ushort)(NAN(*(float *)(DAT_005912a0 + 0x38)) || NAN(_DAT_00575510)) <<
                           10) >> 8)) == 1)) {
    return 0;
  }
  sVar4 = 0;
  do {
    local_20[sVar4] = '\0';
    sVar6 = sVar4 + 3;
    sVar3 = sVar4 + 4;
    local_20[(short)(sVar4 + 1)] = '\0';
    local_20[(short)(sVar4 + 2)] = '\0';
    sVar4 = sVar4 + 5;
    local_20[sVar6] = '\0';
    local_20[sVar3] = '\0';
  } while (sVar4 < 10);
  sVar4 = (&DAT_0077f62c)[iVar5 * 0x96];
  if ((sVar4 == -1) || (DAT_00773eea != '\0')) {
LAB_00441e3c:
    local_20[0] = '\x01';
  }
  else if ((sVar4 < 0x80) || (4999 < sVar4)) {
    if ((sVar4 < 5000) || (0x270e < sVar4)) {
      if ((sVar4 < 9999) || (14999 < sVar4)) {
        if ((sVar4 < 15000) || (19999 < sVar4)) {
          if ((sVar4 < 20000) || (24999 < sVar4)) {
            if ((sVar4 < 25000) || (29999 < sVar4)) {
              if ((29999 < sVar4) && (sVar4 < 31000)) {
                cVar1 = FUN_0046bff0((int)(short)(sVar4 + -30000),(int)*(short *)(DAT_005912ac + 10)
                                    );
                goto joined_r0x00441dfe;
              }
              if ((((30999 < sVar4) && (sVar4 < 32000)) && (*(short *)(DAT_005912ac + 10) != -1)) &&
                 (cVar1 = FUN_0046bff0((int)(short)(sVar4 + -30000),
                                       (int)*(short *)(DAT_005912ac + 10)), cVar1 == '\0'))
              goto LAB_00441e3c;
            }
            else if (*(short *)(DAT_005912ac + 10) != -1) {
              cVar1 = FUN_0046bdf0((int)(short)(sVar4 + -25000),(int)*(short *)(DAT_005912ac + 10));
joined_r0x00441dfe:
              if (cVar1 != '\0') goto LAB_00441e3c;
            }
          }
          else if ((int)*(short *)(DAT_005912ac + 10) != sVar4 + -20000) goto LAB_00441e3c;
        }
        else if (*(short *)(DAT_005912ac + 10) != -1) {
          cVar1 = FUN_0046bc90((int)(short)(sVar4 + -15000),(int)*(short *)(DAT_005912ac + 10));
          goto joined_r0x00441dfe;
        }
      }
      else if ((int)*(short *)(DAT_005912ac + 10) == sVar4 + -10000) goto LAB_00441e3c;
    }
    else {
      sVar4 = 0;
      do {
        if ((short)(&DAT_0077f62c)[iVar5 * 0x96] + -5000 ==
            (int)*(short *)(DAT_005912b0 + *(short *)(DAT_005912a0 + 0x74) * 0x1fc + 10 + sVar4 * 2)
           ) goto LAB_00441e3c;
        sVar4 = sVar4 + 1;
      } while (sVar4 < 0x10);
    }
  }
  else if ((int)*(short *)(DAT_005912a0 + 0x6c) == sVar4 + -0x80) goto LAB_00441e3c;
  if (param_2 != '\0') {
    iVar7 = local_14 * 300;
    uVar2 = FUN_00447f20(&DAT_0077f648 + iVar7);
    (&DAT_0077f642)[iVar7] = uVar2;
  }
  iVar7 = local_14;
  if ((&DAT_0077f642)[iVar5 * 300] != '\0') {
    local_20[1] = 1;
  }
  local_20[6] = FUN_0046cd80((&DAT_0077f748)[local_14 * 0x4b],(&DAT_0077f74c)[local_14 * 0x4b]);
  sVar4 = (&DAT_0077f630)[iVar7 * 0x96];
  if (sVar4 == 0) {
    local_20[2] = 1;
  }
  else if ((sVar4 < -31999) && (DAT_00773eea == '\0')) {
    if ((sVar4 == -32000) &&
       (*(char *)(DAT_005912a8 + 0x46 + *(short *)(DAT_005912a0 + 0x6c) * 0x498) != '\0')) {
      local_20[2] = 1;
    }
    else if (sVar4 == -0x7d01) {
      sVar4 = 0;
      iVar7 = 0;
      do {
        if ((*(char *)(DAT_005912a8 + 0x44 + iVar7) != '\0') &&
           (*(char *)(DAT_005912a8 + 0x46 + iVar7) != '\0')) {
          local_20[2] = 1;
          break;
        }
        sVar4 = sVar4 + 1;
        iVar7 = iVar7 + 0x498;
      } while (sVar4 < 0x800);
    }
  }
  else if (sVar4 < 1) {
    if ((short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)] <= sVar4) {
      local_20[2] = 1;
    }
  }
  else if (sVar4 <= (short)(&DAT_00733bc8)[*(short *)(DAT_005912a0 + 0x74)]) {
    local_20[2] = 1;
  }
  if ((short)(&DAT_0077f632)[iVar5 * 0x96] < 1) {
    local_20[3] = 1;
  }
  else if ((short)(&DAT_0077f632)[iVar5 * 0x96] <= DAT_00735444) {
    local_20[3] = 1;
  }
  if ((short)(&DAT_0077f634)[iVar5 * 0x96] < 100) {
    if ((short)(&DAT_00734c20)[local_14] <= (short)(&DAT_0077f634)[iVar5 * 0x96]) {
      local_20[4] = 1;
    }
  }
  else {
    local_20[4] = 1;
  }
  if (DAT_00773eea == '\0') {
    if (((&DAT_0077f646)[iVar5 * 0x96] & 1) == 0) {
      local_20[5] = 1;
    }
    else {
      sVar4 = FUN_0046a7c0();
      if (sVar4 < (short)(&DAT_0077f636)[iVar5 * 0x96]) {
        local_20[5] = 0;
      }
      else {
        local_20[5] = 1;
      }
    }
  }
  else if ((short)(&DAT_0077f636)[iVar5 * 0x96] < 1) {
    local_20[5] = 1;
  }
  else {
    sVar4 = FUN_0046a7c0();
    if (sVar4 < (short)(&DAT_0077f636)[iVar5 * 0x96]) {
      local_20[5] = 0;
    }
    else {
      local_20[5] = 1;
    }
  }
  if (DAT_00773ee8 != '\0') {
    local_20[4] = 1;
  }
  sVar4 = (&DAT_0077f63a)[iVar5 * 0x96];
  if ((0x7f < sVar4) && (sVar4 < 0x381)) {
    if ((int)*(short *)(DAT_005912a0 + 0x76) == sVar4 + -0x80) {
      local_19 = 1;
    }
    goto LAB_0044204a;
  }
  if ((sVar4 < 0x468) || (0x768 < sVar4)) {
    if ((0x84f < sVar4) && (sVar4 < 0x951)) {
      iVar7 = *(short *)(DAT_005912a0 + 0x76) * 0xabc;
      if (((int)*(short *)(iVar7 + 0x9f4 + DAT_005912a4) == sVar4 + -0x850) ||
         ((int)*(short *)(iVar7 + 0x9f6 + DAT_005912a4) == sVar4 + -0x850)) {
        local_19 = 1;
      }
      goto LAB_0044204a;
    }
    if ((sVar4 < 0xc38) || (0xd38 < sVar4)) {
      local_19 = 1;
      goto LAB_0044204a;
    }
    iVar7 = *(short *)(DAT_005912a0 + 0x76) * 0xabc;
    if ((int)*(short *)(iVar7 + 0x9f4 + DAT_005912a4) == sVar4 + -0xc38) goto LAB_0044204a;
    bVar8 = (int)*(short *)(iVar7 + 0x9f6 + DAT_005912a4) == sVar4 + -0xc38;
  }
  else {
    bVar8 = (int)*(short *)(DAT_005912a0 + 0x76) == sVar4 + -0x468;
  }
  if (!bVar8) {
    local_19 = 1;
  }
LAB_0044204a:
  local_18 = 1;
  if ((((&DAT_0077f644)[iVar5 * 0x96] & 0x2000) != 0) &&
     (*(short *)(DAT_005912a4 + 0x12 + *(short *)(DAT_005912a0 + 0x76) * 0xabc) < 3)) {
    local_18 = 0;
  }
  if ((((&DAT_0077f644)[iVar5 * 0x96] & 0x4000) != 0) &&
     (2 < *(short *)(DAT_005912a4 + 0x12 + *(short *)(DAT_005912a0 + 0x76) * 0xabc))) {
    local_18 = 0;
  }
  if ((int)(&DAT_0077f750)[iVar5 * 0x4b] < -50000) {
    if (*(int *)(DAT_005912a0 + 0xa0) < -50000 - (&DAT_0077f750)[iVar5 * 0x4b]) {
      local_17 = 0;
    }
    else {
      local_17 = 1;
    }
  }
  else {
    local_17 = 1;
  }
  sVar4 = 0;
  do {
    if (local_20[sVar4] == '\0') {
      return 0;
    }
    sVar4 = sVar4 + 1;
  } while (sVar4 < 10);
  sVar4 = (&DAT_0077f63c)[iVar5 * 0x96];
  if ((((sVar4 == -2) || (sVar4 == -3)) || (0 < sVar4)) &&
     (sVar4 = FUN_0043d510((int)sVar4,0xffffffff,0xffffffff,(int)param_1), sVar4 == -1)) {
    return 0;
  }
  sVar4 = (&DAT_0077f63e)[iVar5 * 0x96];
  if ((((sVar4 == -2) || (sVar4 == -3)) || (0 < sVar4)) &&
     (sVar4 = FUN_0043d510((int)sVar4,0xffffffff,0xffffffff,(int)param_1), sVar4 == -1)) {
    return 0;
  }
  sVar4 = 0;
  iVar7 = 0;
  iVar5 = 0;
  while ((*(char *)(DAT_005914b8 + iVar7) == '\0' ||
         (param_1 != *(short *)(DAT_005914b4 + 0x4d + iVar5)))) {
    sVar4 = sVar4 + 1;
    iVar7 = iVar7 + 0x14;
    iVar5 = iVar5 + 0x8e6;
    if (0xf < sVar4) {
      return 1;
    }
  }
  return 0;
}

